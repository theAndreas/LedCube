// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*
 * Checks the library on the board, or in simavr through tools/self_check.sh,
 * where the board differs from the host: the tables read from flash, the port
 * registers of the ATmega328P and the ATmega2560, and the cube's arithmetic in
 * an int of 16 bits.
 * It prints one line per check and the number of checks that failed;
 * SelfCheck.expected is what a correct run prints.
 */

#include <Arduino.h>
#include <LedCube.h>
#include <Utl.h>
// After LedCube.h, which takes AtmegaTimer in, as arduino-cli finds a library
// only by a header it has seen.
#include <AtmegaTimer.h>
#include <avr/interrupt.h>
#include <avr/io.h>
#include <avr/pgmspace.h>
#include <avr/sleep.h>
#include <stdint.h>
#include <utl/array.h>
#include <utl/bit.h>
#include <utl/flash_span.h>
#include <utl/status.h>

#include "ledcube/animation/Transition.h"
// For LEDCUBE_USE_SPI, which only #if reads.
#include "ledcube/config.h"  // IWYU pragma: keep
#include "ledcube/font/FontPc8x8.h"
#include "ledcube/font/FontSprite5x8.h"
#include "ledcube/text/ScrollingText.h"
#if !LEDCUBE_USE_SPI
#include <avr/sfr_defs.h>
#include <util/atomic.h>
#include <utl/attributes.h>
#include <utl/min_max.h>
#endif

namespace {

// The pins of the chain, as the Demo's: those of the hardware SPI.
constexpr uint8_t kDataPin{MOSI};
constexpr uint8_t kClockPin{SCK};
constexpr uint8_t kStoragePin{SS};
#ifdef __AVR_ATmega2560__
// MOSI, SCK and SS of the ATmega2560, D51, D52 and D53, are bits 2, 1 and 0 of
// port B.
constexpr uint8_t kChainPins{0x07u};
constexpr uint8_t kClockPins{0x03u};
#else
// MOSI, SCK and SS of the ATmega328P, D11, D13 and D10, are bits 3, 5 and 2 of
// port B.
constexpr uint8_t kChainPins{0x2Cu};
constexpr uint8_t kClockPins{0x24u};
#endif

#if !LEDCUBE_USE_SPI
// Timer1 without a prescaler counts each cycle of the CPU, as AtmegaTimer
// runs it for the cube.
constexpr uint8_t kCountEachCycle{_BV(CS10)};
// At 800 Hz per layer, as roadmap.md D-1 plans, the timer's interrupt comes
// every 20000 cycles; Update() takes an eighth of them at most.
constexpr uint16_t kUpdateBudget{2500u};
#endif

// With Timer1, so that it dims, as SetBrightness() asks.
using Timer = ledcube::Timer<1>;
using Cube = ledcube::LedCube<kDataPin, kClockPin, kStoragePin, Timer>;

Cube cube;

// The same chain with OE at a pin of port B, which a pulse dims by: D12, bit 6,
// on the ATmega2560, whose D9 lies in port H; D9, bit 1, on the ATmega328P.
#ifdef __AVR_ATmega2560__
constexpr uint8_t kOutputEnablePin{12};
constexpr uint8_t kOutputEnableBit{PB6};
#else
constexpr uint8_t kOutputEnablePin{9};
constexpr uint8_t kOutputEnableBit{PB1};
#endif
using OeTimer = ledcube::OeTimer<1, kOutputEnablePin>;
ledcube::LedCube<kDataPin, kClockPin, kStoragePin, OeTimer> oe_cube;

// The same chain showing pictures by BAM, a local of its check: two cubes of
// pictures, 519 B each, would leave too little RAM for the stack.
using BamTimer = ledcube::BamTimer<1>;
using BamCube = ledcube::LedCube<kDataPin, kClockPin, kStoragePin, BamTimer>;
// The least level it takes above 0: the zeros after plane 0 take longer
// bit-banged than by the SPI.
#if LEDCUBE_USE_SPI
constexpr uint8_t kLeastBamLevel{10u};
#else
constexpr uint8_t kLeastBamLevel{13u};
#endif

// The same chain with OE at D9 showing pictures by BAM, a local of its check
// as well.
using OeBamTimer = ledcube::OeBamTimer<1, kOutputEnablePin>;
using OeBamCube =
    ledcube::LedCube<kDataPin, kClockPin, kStoragePin, OeBamTimer>;

// The interrupts of Timer1 at the top since the check that counts them set it
// to 0.
uint8_t volatile interrupts_counted{0};
#if !LEDCUBE_USE_SPI
// The interrupts of compare match B since the check that counts them set it
// to 0.
uint8_t volatile lights_counted{0};
// The count of Timer1 when compare match B lit the layer last.
uint16_t volatile lit_at{0};
#endif
// The count of Timer1 when the top darkened the layer lit last; read, as
// lit_at, in a critical section (AVR-2).
uint16_t volatile dark_at{0};
// What Timer1 called at the top before CountedUpdate() took its place: the
// cube's Update(), as Begin() gave it.
atmega_timer::Callback update{nullptr};
uint8_t failed{0};

// Prints "pass" or "FAIL" and what was checked, and counts a failure.
void Check(bool passed, __FlashStringHelper const* what) {
  if (!passed) {
    ++failed;
  }
  Serial.print(passed ? F("pass ") : F("FAIL "));
  Serial.println(what);
}

// Shows the frame drawn since the last: marks it ready, and runs the tasks of
// the eight layers and the one that swaps the frames.
void ShowNextFrame() {
  // Cannot fail: the cube runs since setup() started it.
  utl::Discard(cube.SetNextFrameReady());
  for (uint8_t i{0}; i < 9; i++) {
    cube.Update();
  }
}

// The interrupt at the top, counted and timed, as the cube's Update() is
// called from it.
void CountedUpdate() {
  dark_at = TCNT1;
  interrupts_counted = static_cast<uint8_t>(interrupts_counted + 1u);
  update();
}

#if !LEDCUBE_USE_SPI
// The interrupt of compare match B, counted and timed, as the cube's Light()
// is called from it.
void CountedLight() {
  lit_at = TCNT1;
  lights_counted = static_cast<uint8_t>(lights_counted + 1u);
  cube.Light();
}

// Sets the cube to `level`, below the full, and its compare match B to call
// CountedLight() where it called the cube's Light().
void SetCountedBrightness(uint8_t level) {
  // Cannot fail: the levels below the full are levels.
  utl::Discard(cube.SetBrightness(level));
  // Cannot fail: the timer is begun, the callback set, and OCR1B the point
  // SetBrightness() set, at most the top.
  utl::Discard(
      atmega_timer::timer1_ctc.EnableCompareAt<atmega_timer::Channel::kB>(
          OCR1B, CountedLight));
}

// Runs the tasks up to the one that shows the next frame.
void RunToTheNextFrame() {
  while (cube.current_layer() < ledcube::kLayers) {
    cube.Update();
  }
}
#endif

// Animations a Playlist makes by their default constructors: `Voxels` as the
// row at y 0 and z 6, which no other check draws on.
template <uint8_t Voxels>
struct RowAtZ6 {
  void Step() {}
  void Draw(ledcube::Frame& frame) const { frame.SetVoxelsX(0, 6, Voxels); }
  static bool IsDone() { return false; }
  static uint16_t GetMillisecondsPerStep() { return 10u; }
};

using LowHalf = RowAtZ6<0x0Fu>;
using HighHalf = RowAtZ6<0xF0u>;

/*
 * The low half for 70 s, then the high half: entries of 6 bytes, which flash
 * gives by memcpy_P(), and seconds that an int of 16 bits would wrap at
 * 65.536 s if they were not widened before they are multiplied.
 */
constexpr utl::array<ledcube::PlaylistEntry, 2> kHalves PROGMEM{
    {{0u, 70u, 0u}, {1u, 1u, 0u}}};

// The low half after a wipe along x of 0.8 s, a plane each 0.1 s: the
// transition and its time, the last two bytes of an entry, from flash.
constexpr utl::array<ledcube::PlaylistEntry, 1> kWipeIntoLow PROGMEM{
    {{0u, 0u, 0u, ledcube::Transition::kWipeAlongX, 8u}}};

// An animation that lights the low half of the row at y 0 and z 7, which no
// other check draws on.
class HalfRow {
 public:
  explicit HalfRow(uint8_t voxels) : voxels_{voxels} {}
  void Step() {}
  void Draw(ledcube::Frame& frame) const { frame.SetVoxelsX(0, 7, voxels_); }
  static bool IsDone() { return false; }
  static uint16_t GetMillisecondsPerStep() { return 10u; }

 private:
  uint8_t voxels_;
};

// The row at y 0 and z 6 of the next frame, which starts as a copy of the
// one shown. Cannot fail: no frame waits to be shown after ShowNextFrame().
uint8_t NextRowAtZ6() {
  uint8_t row{0u};
  utl::Discard(cube.Draw(
      [&row](ledcube::Frame& frame) { row = frame.GetVoxelsX(0, 6); }));
  return row;
}

#if !LEDCUBE_USE_SPI
/*
 * The counts of Timer1 a layer is lit, from the interrupt of compare match B
 * that lights it to that at the top that darkens it. Timer0's interrupt of
 * millis() is off meanwhile, as it would hold an edge back by its own time,
 * where it fell on one. Pre: compare match B calls CountedLight().
 */
uint16_t LitTicks() {
  constexpr uint16_t kCountsPerLayer{20000u};
  constexpr uint8_t kMillisInterrupt{utl::Bit<uint8_t>::ToMask(TOIE0)};
  utl::Bit<uint8_t>::ClearBits(TIMSK0, kMillisInterrupt);
  lights_counted = 0u;
  while (lights_counted < 2u) {
    // The first light and the top after it are measured with Timer0 off, and
    // so is the second light, which takes the place of the first.
  }
  uint16_t lit{0};
  uint16_t dark{0};
  ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {
    lit = lit_at;
    dark = dark_at;
  }
  utl::Bit<uint8_t>::SetBits(TIMSK0, kMillisInterrupt);
  return kCountsPerLayer - lit + dark;
}

/*
 * The cycles of `call`, counted by Timer1, stopped before and after, with the
 * interrupts off: its clock alone is switched, so that the mode AtmegaTimer set
 * stays. The interrupts of Timer1 are off after it, which a cube turns on and
 * which the check calls itself.
 */
template <typename Call>
uint16_t CyclesOf(Call const& call) {
  uint16_t cycles{0};
  ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {
    utl::Bit<uint8_t>::SetBits(TCCR1B, kCountEachCycle);
    TCNT1 = 0u;
    call();
    cycles = TCNT1;
    utl::Bit<uint8_t>::ClearBits(TCCR1B, kCountEachCycle);
    TIMSK1 = 0u;
  }
  return cycles;
}

// The cycles of the Update() of `oe_cube` that shows layer 1 at `level`.
uint16_t CyclesOfUpdateByOe(uint8_t level) {
  // Cannot fail: each of the 256 is a level.
  utl::Discard(oe_cube.SetBrightness(level));
  while (oe_cube.current_layer() != 1u) {
    oe_cube.Update();
  }
  return CyclesOf([] { oe_cube.Update(); });
}

// Runs a layer of the cube of pictures, as its two interrupts would.
void RunBamLayer(BamCube& bam_cube) {
  ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {
    bam_cube.Update();
    while (BamTimer::LayerWaiting()) {
      bam_cube.Light();
    }
    TIMSK1 = 0u;
  }
}

// Runs a layer of the cube of pictures with OE, as its two interrupts would.
void RunOeBamLayer(OeBamCube& oe_bam_cube) {
  ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {
    oe_bam_cube.Update();
    while (OeBamTimer::LayerWaiting()) {
      oe_bam_cube.Light();
    }
    TIMSK1 = 0u;
  }
}

// Lights the row at y `z` of each layer `z` at the levels z to z + 7, along x.
void DrawLevels(ledcube::Picture& picture) {
  for (uint8_t z{0}; z < ledcube::kLayers; z++) {
    for (uint8_t column{0}; column < ledcube::kLedsPerSide; column++) {
      uint8_t const level{static_cast<uint8_t>(column + z)};
      picture.SetVoxel(column, z, z, ledcube::Pen{level});
    }
  }
}

// The most cycles the interrupts of the cube of pictures take: of Update(), of
// a Light() that shifts a plane and of one that shifts the zeros.
struct BamCycles {
  uint16_t update;
  uint16_t plane;
  uint16_t zeros;
};

// The most cycles of the layers left up to the end of the refresh.
BamCycles MostCyclesUpToTheEndOfTheRefresh(BamCube& bam_cube) {
  BamCycles most{0u, 0u, 0u};
  while (bam_cube.current_layer() < ledcube::kLayers) {
    most.update =
        utl::Max(most.update, CyclesOf([&bam_cube] { bam_cube.Update(); }));
    // Planes 3 to 1, then plane 0, which shifts the zeros.
    for (uint8_t plane{1u}; plane < ledcube::kBitPlanes; plane++) {
      most.plane =
          utl::Max(most.plane, CyclesOf([&bam_cube] { bam_cube.Light(); }));
    }
    most.zeros =
        utl::Max(most.zeros, CyclesOf([&bam_cube] { bam_cube.Light(); }));
  }
  return most;
}

/*
 * Checks that the interrupts of the cube of pictures take no more cycles than
 * BamTimer makes its slices for, at a picture of 11 levels, and the Light()
 * that copies the next.
 */
void CheckBamCycles(BamCube& bam_cube) {
  // Cannot fail: the cube is ready after Begin(), and shows nothing yet. Its
  // timer stopped, as the check calls the interrupts' functions itself.
  utl::Discard(bam_cube.Start());
  BamTimer::Stop();
  utl::Discard(
      bam_cube.Draw([](ledcube::Picture& picture) { DrawLevels(picture); }));
  utl::Discard(bam_cube.SetNextFrameReady());
  while (bam_cube.next_frame_ready()) {
    RunBamLayer(bam_cube);
  }
  // The same once more, so that the Update() at the end of the refresh swaps
  // and the first Light() after it copies.
  utl::Discard(bam_cube.SetNextFrameReady());
  while (bam_cube.current_layer() < ledcube::kLayers) {
    RunBamLayer(bam_cube);
  }
  uint16_t const swapping{CyclesOf([&bam_cube] { bam_cube.Update(); })};
  uint16_t const copying{CyclesOf([&bam_cube] { bam_cube.Light(); })};
  uint16_t const plane_2{CyclesOf([&bam_cube] { bam_cube.Light(); })};
  uint16_t const plane_1{CyclesOf([&bam_cube] { bam_cube.Light(); })};
  uint16_t const zeros{CyclesOf([&bam_cube] { bam_cube.Light(); })};
  BamCycles const most{MostCyclesUpToTheEndOfTheRefresh(bam_cube)};
  uint16_t const longest_plane{
      utl::Max(utl::Max(plane_2, plane_1), most.plane)};
  Check(utl::Max(swapping, most.update) <= BamTimer::kUpdateCycles,
        F("Update shifts plane 3 within the cycles of BamTimer"));
  Check(longest_plane <= BamTimer::kPlaneCycles,
        F("Light shifts a plane within the cycles of BamTimer"));
  Check(copying <= (BamTimer::kPlaneCycles + BamTimer::kCopyCycles),
        F("Light of plane 3 copies within the cycles of BamTimer"));
  Check(utl::Max(zeros, most.zeros) <= BamTimer::kZerosCycles,
        F("Light shifts the zeros within the cycles of BamTimer"));
}

// The most cycles of the cube of pictures with OE over the layers left up to
// the end of the refresh, at level 1: of Update() and of a pulse.
BamCycles MostPulseCyclesUpToTheEndOfTheRefresh(OeBamCube& oe_bam_cube) {
  BamCycles most{0u, 0u, 0u};
  while (oe_bam_cube.current_layer() < ledcube::kLayers) {
    most.update = utl::Max(most.update,
                           CyclesOf([&oe_bam_cube] { oe_bam_cube.Update(); }));
    while (OeBamTimer::LayerWaiting()) {
      most.plane = utl::Max(most.plane,
                            CyclesOf([&oe_bam_cube] { oe_bam_cube.Light(); }));
    }
  }
  return most;
}

/*
 * Checks that the interrupts of the cube of pictures with OE take no more
 * cycles than OeBamTimer makes its slices for: at level 1, where
 * each plane is a pulse of a loop, 4 cycles, and the last copies the next
 * picture; and at a level where planes 0 and 1 are pulses, and planes 3 and 2
 * are lit from one interrupt to the next.
 */
void CheckOeBamCycles(OeBamCube& oe_bam_cube) {
  /*
   * None can fail: the cube is ready after Begin(), shows nothing yet, and 1
   * is a level. Its timer stopped, as the check calls the interrupts'
   * functions itself.
   */
  utl::Discard(oe_bam_cube.Start());
  OeBamTimer::Stop();
  utl::Discard(oe_bam_cube.SetBrightness(1u));
  utl::Discard(
      oe_bam_cube.Draw([](ledcube::Picture& picture) { DrawLevels(picture); }));
  utl::Discard(oe_bam_cube.SetNextFrameReady());
  while (oe_bam_cube.next_frame_ready()) {
    RunOeBamLayer(oe_bam_cube);
  }
  // The same once more, so that the Update() at the end of the refresh swaps
  // and the last pulse after it copies.
  utl::Discard(oe_bam_cube.SetNextFrameReady());
  while (oe_bam_cube.current_layer() < ledcube::kLayers) {
    RunOeBamLayer(oe_bam_cube);
  }
  uint16_t const swapping{CyclesOf([&oe_bam_cube] { oe_bam_cube.Update(); })};
  uint16_t const plane_0{CyclesOf([&oe_bam_cube] { oe_bam_cube.Light(); })};
  uint16_t const plane_1{CyclesOf([&oe_bam_cube] { oe_bam_cube.Light(); })};
  uint16_t const plane_2{CyclesOf([&oe_bam_cube] { oe_bam_cube.Light(); })};
  uint16_t const copying{CyclesOf([&oe_bam_cube] { oe_bam_cube.Light(); })};
  BamCycles const most{MostPulseCyclesUpToTheEndOfTheRefresh(oe_bam_cube)};
  uint16_t const longest{
      utl::Max(utl::Max(utl::Max(plane_0, plane_1), plane_2), most.plane)};
  constexpr uint16_t kLoop{4u};
  Check(utl::Max(swapping, most.update) <= BamTimer::kUpdateCycles,
        F("Update shifts plane 0 within the cycles of OeBamTimer"));
  Check(longest <= (OeBamTimer::kPulseCycles + kLoop),
        F("Light pulses a plane within the cycles of OeBamTimer"));
  Check(copying <= (OeBamTimer::kPulseCycles + kLoop + BamTimer::kCopyCycles),
        F("Light of the last pulse copies within those cycles"));

  // Bit-banged, planes 0 and 1 are pulses at level 140, from the next
  // Update() on, as the tests of OeBamTimer show on the host.
  uint8_t const volatile two_pulses{140u};
  // Cannot fail: every level is one.
  utl::Discard(oe_bam_cube.SetBrightness(two_pulses));
  uint16_t most_plane{0u};
  uint16_t most_zeros{0u};
  for (uint8_t layer{0u}; layer < ledcube::kLayers; layer++) {
    ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {
      oe_bam_cube.Update();
      oe_bam_cube.Light();
      oe_bam_cube.Light();
      TIMSK1 = 0u;
    }
    // Plane 3, then plane 2 with the zeros.
    most_plane =
        utl::Max(most_plane, CyclesOf([&oe_bam_cube] { oe_bam_cube.Light(); }));
    most_zeros =
        utl::Max(most_zeros, CyclesOf([&oe_bam_cube] { oe_bam_cube.Light(); }));
  }
  Check(most_plane <= BamTimer::kPlaneCycles,
        F("Light shows a long plane within the cycles of OeBamTimer"));
  Check(most_zeros <= BamTimer::kZerosCycles,
        F("Light of the last long plane shifts the zeros within those cycles"));
}

#endif

// Checks the cube of pictures, in a function of its own for its RAM.
void CheckBam() {
  // The level of the timers before, which share it, is none of its own:
  // the full, which Begin() sets the timer to.
  BamTimer::SetBrightness(BamTimer::kMaxBrightness);
  // The cube of pictures takes the chain and Timer1 over, stopped. Its bound
  // in an int of 16 bits, from the table in flash.
  BamCube bam_cube;
  bam_cube.Begin();
  uint8_t const volatile least{kLeastBamLevel};
  bool const takes_least{BamTimer::TakesLevel(least)};
  bool const refuses_below{
      !BamTimer::TakesLevel(static_cast<uint8_t>(least - 1u))};
  Check(takes_least && refuses_below,
        F("BamTimer takes the levels down to its bound"));
#if !LEDCUBE_USE_SPI
  CheckBamCycles(bam_cube);
#endif
}

#if !LEDCUBE_USE_SPI
// Checks the cube of pictures with OE, in a function of its own for its RAM.
void CheckOeBam() {
  // It takes the chain and Timer1 over, stopped.
  OeBamCube oe_bam_cube;
  oe_bam_cube.Begin();
  CheckOeBamCycles(oe_bam_cube);
}
#endif

#if defined(__AVR_ATmega2560__) && !LEDCUBE_USE_SPI
/*
 * Checks that a cube on Timer`Number` of the ATmega2560, `ctc_timer` of
 * AtmegaTimer, shows a layer 800 times a second: 80 interrupts at the top in
 * 100 ms, one more or less, as for Timer1. A timer other than the cube's would
 * count none. The timer is stopped after it.
 */
template <uint8_t Number, typename CtcTimer>
void CheckLayersOn(CtcTimer& ctc_timer, __FlashStringHelper const* what) {
  using MegaTimer = ledcube::Timer<Number>;
  ledcube::LedCube<kDataPin, kClockPin, kStoragePin, MegaTimer> mega_cube;
  mega_cube.Begin();
  update = ctc_timer.GetCallback();
  // Cannot fail: Begin() has begun the timer, and the callback is set.
  utl::Discard(ctc_timer.AttachInterrupt(CountedUpdate));
  // Cannot fail: the cube is ready after Begin(), and its timer stopped.
  utl::Discard(mega_cube.Start());
  interrupts_counted = 0u;
  delay(100);
  uint8_t const counted{interrupts_counted};
  MegaTimer::Stop();
  Check((counted >= 79u) && (counted <= 81u), what);
}
#endif

}  // namespace

void setup() {
  Serial.begin(115200);

  // volatile, so that the board reads the tables, not the compiler.
  uint8_t const volatile letter{0x41};
  Check(pgm_read_byte(&ledcube::kFontPc8x8[letter][1]) == 0x1E,
        F("kFontPc8x8 reads a row of 'A' from flash"));
  uint8_t const volatile last{0xFE};
  Check(pgm_read_byte(&ledcube::kFontPc8x8[last][2]) == 0x3C,
        F("kFontPc8x8 reads a row of its last glyph but one from flash"));
  // The degree sign, found in the table of code points beyond ASCII, so that
  // both tables are read from flash.
  uint32_t const volatile degree{0xB0};
  ledcube::SpriteGlyph glyph{};
  bool const found{ledcube::ReadGlyph(degree, &glyph).IsOk()};
  Check(found && (glyph.columns[1] == 0x05),
        F("ReadGlyph reads the degree sign from flash"));
  // The degree sign in UTF-8, two bytes of a text in flash, three steps in:
  // its middle column, 0x05 with its top pixel at bit 0, turned over.
  ledcube::ScrollingText text{F("\xC2\xB0"), 1u};
  uint8_t const volatile three_steps{3u};
  for (uint8_t step{0u}; step < three_steps; step++) {
    text.Step();
  }
  ledcube::Frame face{};
  text.Draw(face);
  Check(face.GetVoxelsZ(0u, 6u) == 0xA0u,
        F("ScrollingText reads its text from flash"));
  uint8_t const volatile seven_eighths{224};
  Check(ledcube::Sine(seven_eighths) == -90,
        F("Sine reads its table from flash"));
  uint8_t const volatile pen_level{7u};
  Check(ledcube::Pen{pen_level}.code() == 9u,
        F("Pen reads the code of its level from flash"));

  cube.Begin();
  Check(utl::Bit<uint8_t>::ReadBitGroup(DDRB, kChainPins) == kChainPins,
        F("Begin makes the pins of the chain outputs of port B"));
  // What a sketch cannot get wrong: that AtmegaTimer runs Timer1 at each cycle
  // for 800 layers a second, 20000 cycles each, as the library counts on.
  Check(atmega_timer::timer1_ctc.GetTop() == 19999u,
        F("Timer1 counts 20000 cycles a layer"));
  // Its interrupt at the top counted, around the cube's Update().
  update = atmega_timer::timer1_ctc.GetCallback();
  // Cannot fail: Begin() has begun the timer, and the callback is set.
  utl::Discard(atmega_timer::timer1_ctc.AttachInterrupt(CountedUpdate));
#if LEDCUBE_USE_SPI
  // What the host's mock cannot show: that avr-libc's bits of SPCR are those
  // the library sets.
  Check(utl::Bit<uint8_t>::ReadBit(SPCR, MSTR) &&
            utl::Bit<uint8_t>::ReadBit(SPCR, SPE),
        F("Begin makes the SPI the master of its bus"));
#endif

  // Cannot fail: the cube is ready after Begin(), and Timer1 not yet running.
  utl::Discard(cube.Start());
  // Stopped again, so that the checks below call Update() themselves, up to
  // the check of the timer.
  Timer::Stop();
  cube.Update();
  Check(utl::Bit<uint8_t>::ReadBitGroup(PORTB, kClockPins) == 0u,
        F("Update leaves both clocks low"));

  // None of these can fail: no frame waits to be shown until ShowNextFrame()
  // marks one ready, and shows it, and the voxels lie within the cube.
  uint8_t const volatile x{3};
  utl::Discard(
      cube.Draw([&x](ledcube::Frame& frame) { frame.SetVoxelAt(x, 1, 0); }));
  ShowNextFrame();
  bool lit{false};
  utl::Discard(cube.Draw([&x, &lit](ledcube::Frame& frame) {
    lit = frame.GetVoxelAt(x, 1, 0).ValueOr(false);
  }));
  Check(lit, F("LedCube shows the voxel it is given"));

  // Cannot fail: no frame waits to be shown.
  utl::Discard(
      cube.Draw([](ledcube::Frame& frame) { frame.SetVoxel(0, 0, 3); }));
  ShowNextFrame();
  // Neither can fail: ShowNextFrame() above showed the frame it marked ready,
  // and the axis, the direction and the circle are named.
  utl::Discard(cube.Draw([](ledcube::Frame& frame) {
    ledcube::ShiftCircle(frame, ledcube::Axis::kX,
                         ledcube::RotationDirection::kClockwise, 1);
  }));
  ShowNextFrame();
  bool moved{false};
  // Cannot fail: ShowNextFrame() above showed the frame it marked ready.
  utl::Discard(cube.Draw([&moved](ledcube::Frame& frame) {
    moved = (frame.GetVoxel(0, 0, 2) == 1u) && (frame.GetVoxel(0, 0, 3) == 0u);
  }));
  Check(moved, F("ShiftCircle turns a circle about X"));

  // Cannot fail: no frame waits to be shown, and ShowNextFrame() shows the
  // one the Player marked ready.
  ledcube::Player<HalfRow> player;
  uint8_t const volatile half{0x0Fu};
  player.Start<HalfRow>(uint8_t{half});
  utl::Discard(player.Update(cube, millis()));
  ShowNextFrame();
  bool played{false};
  utl::Discard(cube.Draw([&played](ledcube::Frame& frame) {
    played = frame.GetVoxelsX(0, 7) == 0x0Fu;
  }));
  Check(played, F("Player draws the animation it started"));

  // 100 steps, 400 ms, after its start, the column (3, 3) is at the top and
  // (5, 1) at the bottom, by two entries of the table of distances in flash.
  uint8_t const volatile steps{100u};
  ledcube::SineWave wave;
  for (uint8_t step{0u}; step < steps; step++) {
    wave.Step();
  }
  ledcube::Frame waved;
  wave.Draw(waved);
  bool const crest{waved.GetVoxelsZ(3, 3) == 0x80u};
  bool const trough{waved.GetVoxelsZ(5, 1) == 0x01u};
  Check(crest && trough, F("SineWave reads its distances from flash"));

  // Two pictures on, the strong beat: a radius of 7 half voxels, which the
  // row at y 2 and z 2 shows as 0x66.
  uint8_t const volatile to_the_beat{2u};
  ledcube::Heartbeat heart;
  for (uint8_t i{0u}; i < to_the_beat; i++) {
    heart.Step();
  }
  ledcube::Frame beating;
  heart.Draw(beating);
  Check(beating.GetVoxelsX(2, 2) == 0x66u,
        F("Heartbeat reads its radii from flash"));

  // None can fail: the entries name the two animations, and ShowNextFrame()
  // shows each frame the Playlist marked ready.
  ledcube::Playlist<LowHalf, HighHalf> playlist{
      utl::flash_span<ledcube::PlaylistEntry>{kHalves}};
  uint32_t const volatile start{0u};
  utl::Discard(playlist.Update(cube, uint32_t{start}));
  ShowNextFrame();
  bool const first{NextRowAtZ6() == 0x0Fu};
  uint32_t const volatile last_of_first{69999u};
  utl::Discard(playlist.Update(cube, uint32_t{last_of_first}));
  ShowNextFrame();
  bool const kept{NextRowAtZ6() == 0x0Fu};
  uint32_t const volatile first_of_second{70000u};
  utl::Discard(playlist.Update(cube, uint32_t{first_of_second}));
  ShowNextFrame();
  bool const second{NextRowAtZ6() == 0xF0u};
  Check(first && second, F("Playlist reads its entries from flash"));
  Check(kept, F("Playlist counts an entry of 70 s in 32 bits"));

  // None can fail, as above. The row shows the high half; 0.1 s into the
  // wipe, the plane at x 0 has turned into the low half's.
  ledcube::Playlist<LowHalf, HighHalf> wiping{
      utl::flash_span<ledcube::PlaylistEntry>{kWipeIntoLow}};
  wiping.UseTransitions();
  utl::Discard(wiping.Update(cube, uint32_t{start}));
  ShowNextFrame();
  uint32_t const volatile a_plane_in{100u};
  utl::Discard(wiping.Update(cube, uint32_t{a_plane_in}));
  ShowNextFrame();
  Check(NextRowAtZ6() == 0xF1u,
        F("Playlist reads an entry's transition from flash"));

#if !LEDCUBE_USE_SPI
  /*
   * Not with the hardware SPI: simavr ends a byte on it after 100 us, 1600
   * cycles, where the chip takes 16, so that an Update() takes 29000 cycles
   * there, more than the 20000 between two interrupts. Its time is still to be
   * measured on the board (roadmap.md D-2).
   */

  /*
   * The dearest task: a full frame, which it swaps in and copies. None of
   * these can fail: the cube runs since setup() started it, and
   * ShowNextFrame() above showed the frame it marked ready.
   */
  utl::Discard(cube.Draw([](ledcube::Frame& frame) { frame.SetVoxels(); }));
  utl::Discard(cube.SetNextFrameReady());
  RunToTheNextFrame();
  Check(CyclesOf([] { cube.Update(); }) <= kUpdateBudget,
        F("Update shows a layer and swaps the frames in 2500 cycles"));

  /*
   * From here on Timer1's interrupt calls Update(), as for a sketch: 80 times
   * in 100 ms, one more or less as the count starts in between two. Cannot
   * fail: the timer is stopped.
   */
  utl::Discard(Timer::Start());
  interrupts_counted = 0u;
  delay(100);
  uint8_t const counted{interrupts_counted};
  bool const at_800_hz{(counted >= 79u) && (counted <= 81u)};
  Check(at_800_hz, F("Timer1 interrupts 800 times a second"));

  // Cannot fail: the cube runs since setup() started it. A frame takes 8
  // interrupts, 10 ms; after 20 the interrupt has shown it.
  utl::Discard(cube.SetNextFrameReady());
  delay(20);
  Check(!cube.next_frame_ready(), F("Timer1's interrupt shows the next frame"));

  // Compare match B then lights each layer, 80 times in 100 ms, one more or
  // less, as for the top.
  SetCountedBrightness(8u);
  lights_counted = 0u;
  delay(100);
  uint8_t const lights{lights_counted};
  bool const each_layer{(lights >= 79u) && (lights <= 81u)};
  Check(each_layer, F("Timer1's second interrupt comes once a layer, dimmed"));
  // Level 8 lights a layer 4270 counts of the 20000, 267 us.
  uint16_t const lit_at_eight{LitTicks()};
  bool const as_lit{(lit_at_eight >= 4190u) && (lit_at_eight <= 4350u)};
  Check(as_lit, F("Level 8 lights a layer 4270 counts of Timer1"));
  /*
   * Level 1 would light it 147 counts, but the 72 zeros Light() shifts after
   * the layer, at 7 cycles a bit, hold the darkening interrupt back: some 640
   * counts, 40 us, are the least a layer is lit, bit-banged (roadmap.md D-8).
   */
  SetCountedBrightness(1u);
  delay(20);
  uint16_t const lit_at_one{LitTicks()};
  bool const at_the_bound{(lit_at_one >= 560u) && (lit_at_one <= 720u)};
  Check(at_the_bound, F("Level 1 lights a layer 560 to 720 counts"));
#endif

  // The other cube takes the chain and Timer1 over, stopped.
  oe_cube.Begin();
  bool const is_output{utl::Bit<uint8_t>::ReadBit(DDRB, kOutputEnableBit)};
  bool const is_high{utl::Bit<uint8_t>::ReadBit(PORTB, kOutputEnableBit)};
  Check(is_output && !is_high, F("OE is an output at low after Begin"));
#if !LEDCUBE_USE_SPI
  // Cannot fail: the cube is ready after Begin(), and Timer1 stopped. The
  // timer stopped again, as the check calls Update() itself.
  utl::Discard(oe_cube.Start());
  OeTimer::Stop();
  // 253 loops of 3 cycles at level 58, 2 at level 1; nothing else differs.
  uint16_t const longest{CyclesOfUpdateByOe(58u)};
  uint16_t const shortest{CyclesOfUpdateByOe(1u)};
  Check((longest - shortest) == 753u,
        F("A pulse at OE takes 753 cycles more at level 58 than at 1"));
#endif

  CheckBam();
#if !LEDCUBE_USE_SPI
  CheckOeBam();
#endif
#if defined(__AVR_ATmega2560__) && !LEDCUBE_USE_SPI
  CheckLayersOn<3u>(atmega_timer::timer3_ctc,
                    F("Timer3 interrupts 800 times a second"));
  CheckLayersOn<4u>(atmega_timer::timer4_ctc,
                    F("Timer4 interrupts 800 times a second"));
  CheckLayersOn<5u>(atmega_timer::timer5_ctc,
                    F("Timer5 interrupts 800 times a second"));
#endif

  Serial.print(F("failed: "));
  Serial.println(failed);
  Serial.flush();

  // Sleeping with interrupts off ends simavr; on a board it just stops.
  cli();
  sleep_cpu();
}

void loop() {}

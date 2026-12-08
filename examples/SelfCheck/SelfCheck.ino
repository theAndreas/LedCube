// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// Checks the library on the board, or in simavr through tools/self_check.sh,
// where the board differs from the host: the tables read from flash, the port
// registers of the ATmega328P, and the cube's arithmetic in an int of 16 bits.
// It prints one line per check and the number of checks that failed;
// SelfCheck.expected is what a correct run prints.

#include <Arduino.h>
#include <LedCube.h>
#include <avr/interrupt.h>
#include <avr/io.h>
#include <avr/pgmspace.h>
#include <avr/sleep.h>
#include <stdint.h>
#include <utl/array.h>
#include <utl/bit.h>
#include <utl/flash_span.h>
#include <utl/status.h>

#include "ledcube/attributes.h"
// For LEDCUBE_USE_SPI, which only #if reads.
#include "ledcube/config.h"  // IWYU pragma: keep
#include "ledcube/font/FontPc8x8.h"
#include "ledcube/font/FontSprite5x8.h"
#include "ledcube/text/ScrollingText.h"
#if !LEDCUBE_USE_SPI
#include <avr/sfr_defs.h>
#include <util/atomic.h>
#endif

namespace {

// The pins of the chain, as the Demo's: bits 3, 5 and 2 of port B of an
// ATmega328P, where its hardware SPI has MOSI, SCK and SS.
constexpr uint8_t kDataPin{11};
constexpr uint8_t kClockPin{13};
constexpr uint8_t kStoragePin{10};
constexpr uint8_t kChainPins{0x2Cu};
constexpr uint8_t kClockPins{0x24u};

#if !LEDCUBE_USE_SPI
// Timer1 without a prescaler counts each cycle of the CPU.
constexpr uint8_t kCountEachCycle{_BV(CS10)};
// At 800 Hz per layer, as ROADMAP D-1 plans, the timer's interrupt comes every
// 20000 cycles; Update() takes an eighth of them at most.
constexpr uint16_t kUpdateBudget{2500u};
#endif

using Cube = ledcube::LedCube<kDataPin, kClockPin, kStoragePin>;

Cube cube;
// The interrupts of Timer1 since the check that counts them set it to 0.
uint8_t volatile interrupts_counted{0};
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
  ledcube::Discard(cube.SetNextFrameReady());
  for (uint8_t i{0}; i < 9; i++) {
    cube.Update();
  }
}

#if !LEDCUBE_USE_SPI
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
  void Draw(ledcube::Frame& frame) const { frame.SetVoxelsXFast(0, 6, Voxels); }
  static bool IsDone() { return false; }
  static uint16_t GetMillisecondsPerStep() { return 10u; }
};

using LowHalf = RowAtZ6<0x0Fu>;
using HighHalf = RowAtZ6<0xF0u>;

// The low half for 70 s, then the high half: entries of 4 bytes, which flash
// gives by memcpy_P(), and seconds that an int of 16 bits would wrap at
// 65.536 s if they were not widened before they are multiplied.
constexpr utl::array<ledcube::PlaylistEntry, 2> kHalves PROGMEM{
    {{0u, 70u, 0u}, {1u, 1u, 0u}}};

// An animation that lights the low half of the row at y 0 and z 7, which no
// other check draws on.
class HalfRow {
 public:
  explicit HalfRow(uint8_t voxels) : voxels_{voxels} {}
  void Step() {}
  void Draw(ledcube::Frame& frame) const {
    frame.SetVoxelsXFast(0, 7, voxels_);
  }
  static bool IsDone() { return false; }
  static uint16_t GetMillisecondsPerStep() { return 10u; }

 private:
  uint8_t voxels_;
};

// The row at y 0 and z 6 of the next frame, which starts as a copy of the
// one shown. Cannot fail: no frame waits to be shown after ShowNextFrame().
uint8_t NextRowAtZ6() {
  uint8_t row{0u};
  ledcube::Discard(cube.Draw(
      [&row](ledcube::Frame& frame) { row = frame.GetVoxelsXFast(0, 6); }));
  return row;
}

#if !LEDCUBE_USE_SPI
// The cycles of one Update(), counted by Timer1 with the interrupts off.
uint16_t CyclesOfUpdate() {
  uint16_t cycles{0};
  ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {
    TCNT1 = 0u;
    cube.Update();
    cycles = TCNT1;
  }
  return cycles;
}
#endif

}  // namespace

// Timer1's interrupt, once Atmega328pTimer1::Begin() started it, as a sketch's.
ISR(TIMER1_COMPA_vect) {
  interrupts_counted = static_cast<uint8_t>(interrupts_counted + 1u);
  cube.Update();
}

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
  Check(face.GetVoxelsZFast(0u, 6u) == 0xA0u,
        F("ScrollingText reads its text from flash"));
  uint8_t const volatile seven_eighths{224};
  Check(ledcube::Sine(seven_eighths) == -90,
        F("Sine reads its table from flash"));

  cube.Begin();
  Check(utl::Bit<uint8_t>::ReadBitGroup(DDRB, kChainPins) == kChainPins,
        F("Begin makes the pins of the chain outputs of port B"));
#if LEDCUBE_USE_SPI
  // What the host's mock cannot show: that avr-libc's bits of SPCR are those
  // the library sets.
  Check(utl::Bit<uint8_t>::ReadBit(SPCR, MSTR) &&
            utl::Bit<uint8_t>::ReadBit(SPCR, SPE),
        F("Begin makes the SPI the master of its bus"));
#endif

  // Cannot fail: the cube is ready after Begin().
  ledcube::Discard(cube.Start());
  cube.Update();
  Check(utl::Bit<uint8_t>::ReadBitGroup(PORTB, kClockPins) == 0u,
        F("Update leaves both clocks low"));

  // None of these can fail: no frame waits to be shown until ShowNextFrame()
  // marks one ready, and shows it, and the voxels lie within the cube.
  uint8_t const volatile x{3};
  ledcube::Discard(
      cube.Draw([&x](ledcube::Frame& frame) { frame.SetVoxel(x, 1, 0); }));
  ShowNextFrame();
  bool lit{false};
  ledcube::Discard(cube.Draw([&x, &lit](ledcube::Frame& frame) {
    lit = frame.GetVoxel(x, 1, 0).ValueOr(false);
  }));
  Check(lit, F("LedCube shows the voxel it is given"));

  // Cannot fail: no frame waits to be shown.
  ledcube::Discard(
      cube.Draw([](ledcube::Frame& frame) { frame.SetVoxelFast(0, 0, 3); }));
  ShowNextFrame();
  // Neither can fail: ShowNextFrame() above showed the frame it marked ready,
  // and the axis, the direction and the circle are named.
  ledcube::Discard(cube.Draw([](ledcube::Frame& frame) {
    ledcube::ShiftCircle(frame, ledcube::Axis::kX,
                         ledcube::RotationDirection::kClockwise, 1);
  }));
  ShowNextFrame();
  bool moved{false};
  // Cannot fail: ShowNextFrame() above showed the frame it marked ready.
  ledcube::Discard(cube.Draw([&moved](ledcube::Frame& frame) {
    moved = (frame.GetVoxelFast(0, 0, 2) == 1u) &&
            (frame.GetVoxelFast(0, 0, 3) == 0u);
  }));
  Check(moved, F("ShiftCircle turns a circle about X"));

  // Cannot fail: no frame waits to be shown, and ShowNextFrame() shows the
  // one the Player marked ready.
  ledcube::Player<HalfRow> player;
  uint8_t const volatile half{0x0Fu};
  player.Start<HalfRow>(uint8_t{half});
  ledcube::Discard(player.Update(cube, millis()));
  ShowNextFrame();
  bool played{false};
  ledcube::Discard(cube.Draw([&played](ledcube::Frame& frame) {
    played = frame.GetVoxelsXFast(0, 7) == 0x0Fu;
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
  bool const crest{waved.GetVoxelsZFast(3, 3) == 0x80u};
  bool const trough{waved.GetVoxelsZFast(5, 1) == 0x01u};
  Check(crest && trough, F("SineWave reads its distances from flash"));

  // None can fail: the entries name the two animations, and ShowNextFrame()
  // shows each frame the Playlist marked ready.
  ledcube::Playlist<LowHalf, HighHalf> playlist{
      utl::flash_span<ledcube::PlaylistEntry>{kHalves}};
  uint32_t const volatile start{0u};
  ledcube::Discard(playlist.Update(cube, uint32_t{start}));
  ShowNextFrame();
  bool const first{NextRowAtZ6() == 0x0Fu};
  uint32_t const volatile last_of_first{69999u};
  ledcube::Discard(playlist.Update(cube, uint32_t{last_of_first}));
  ShowNextFrame();
  bool const kept{NextRowAtZ6() == 0x0Fu};
  uint32_t const volatile first_of_second{70000u};
  ledcube::Discard(playlist.Update(cube, uint32_t{first_of_second}));
  ShowNextFrame();
  bool const second{NextRowAtZ6() == 0xF0u};
  Check(first && second, F("Playlist reads its entries from flash"));
  Check(kept, F("Playlist counts an entry of 70 s in 32 bits"));

#if !LEDCUBE_USE_SPI
  // Not with the hardware SPI: simavr ends a byte on it after 100 us, 1600
  // cycles, where the chip takes 16, so that an Update() takes 29000 cycles
  // there, more than the 20000 between two interrupts. Its time is still to be
  // measured on the board (ROADMAP D-2).

  // The core sets Timer1 to a PWM of 8 bits; a count of each cycle is normal
  // mode, with no prescaler.
  TCCR1A = 0u;
  TCCR1B = kCountEachCycle;
  // The dearest task: a full frame, which it swaps in and copies. None of
  // these can fail: the cube runs since setup() started it, and
  // ShowNextFrame() above showed the frame it marked ready.
  ledcube::Discard(cube.Draw([](ledcube::Frame& frame) { frame.SetVoxels(); }));
  ledcube::Discard(cube.SetNextFrameReady());
  RunToTheNextFrame();
  Check(CyclesOfUpdate() <= kUpdateBudget,
        F("Update shows a layer and swaps the frames in 2500 cycles"));

  // From here on Timer1's interrupt calls Update(), as a sketch's does: 80
  // times in 100 ms, one more or less as the count starts in between two.
  ledcube::Atmega328pTimer1::Begin();
  interrupts_counted = 0u;
  delay(100);
  uint8_t const counted{interrupts_counted};
  bool const at_800_hz{(counted >= 79u) && (counted <= 81u)};
  Check(at_800_hz, F("Timer1 interrupts 800 times a second"));

  // Cannot fail: the cube runs since setup() started it. A frame takes 8
  // interrupts, 10 ms; after 20 the interrupt has shown it.
  ledcube::Discard(cube.SetNextFrameReady());
  delay(20);
  Check(!cube.next_frame_ready(), F("Timer1's interrupt shows the next frame"));
#endif

  Serial.print(F("failed: "));
  Serial.println(failed);
  Serial.flush();

  // Sleeping with interrupts off ends simavr; on a board it just stops.
  cli();
  sleep_cpu();
}

void loop() {}

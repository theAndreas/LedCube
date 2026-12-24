// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief A timer of AtmegaTimer in CTC as the clock of the layers, for the
 *        timers a LedCube dims through.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_PLATFORM_AVR_LAYER_CLOCK_H_
#define LEDCUBE_SRC_LEDCUBE_PLATFORM_AVR_LAYER_CLOCK_H_

// Nothing on a board without an AVR; the tests on the host define no ARDUINO.
#if defined(__AVR__) || !defined(ARDUINO)

#include <AtmegaTimer.h>
#include <Utl.h>
#include <stdint.h>
#include <util/atomic.h>
#include <utl/status.h>

#include "ledcube/Error.h"
#include "ledcube/hardware/layer_callbacks.h"

#ifndef F_CPU
#error "layer_clock.h: F_CPU, the clock in Hz, as the board's build passes it"
#endif

namespace ledcube {
namespace internal {

constexpr uint16_t kLayersPerSecond{800u};
// ToLitFraction() is in 65536ths.
constexpr uint32_t kFractionsPerLayer{65536uL};
constexpr uint32_t kMicrosecondsPerSecond{1000000uL};
// The period of a layer, 1250 us.
constexpr uint32_t kLayerPeriod{kMicrosecondsPerSecond / kLayersPerSecond};
static_assert((kLayerPeriod * kLayersPerSecond) == kMicrosecondsPerSecond,
              "layer_clock.h: a layer's period in whole microseconds");

/*
 * The counts of a layer's time, 20000 on the Uno: from 0 to kTop, and over
 * again, an interrupt each time. AtmegaTimer takes the smallest prescaler whose
 * count holds a period, which for this one is 1 up to 52 MHz: a count is a
 * cycle of the CPU. examples/SelfCheck checks that the timer's top is kTop.
 */
constexpr uint32_t kCountsPerLayer{F_CPU / kLayersPerSecond};
// The timers count in 16 bits.
constexpr uint32_t kMaxTop{0xFFFFu};
static_assert((kCountsPerLayer - 1u) <= kMaxTop,
              "layer_clock.h: a layer's cycles exceed a count of 16 bits");
constexpr uint16_t kTop{static_cast<uint16_t>(kCountsPerLayer - 1u)};

/*
 * The timer of AtmegaTimer in CTC that `Number` names, which LedCube takes for
 * the clock of the layers: a timer of 16 bits, as a layer's count needs.
 */
template <uint8_t Number>
struct CtcTimer {
  static_assert(Number == 1u,
                "LedCube: the timer is one of 16 bits, Timer1, or Timer3 to "
                "Timer5 on the ATmega2560");
};

template <>
struct CtcTimer<1u> {
  using Type = atmega_timer::Timer1Ctc;
  static Type& Get() { return atmega_timer::timer1_ctc; }
};

// AtmegaTimer declares these on the ATmega2560 alone.
#ifdef __AVR_ATmega2560__
template <>
struct CtcTimer<3u> {
  using Type = atmega_timer::Timer3Ctc;
  static Type& Get() { return atmega_timer::timer3_ctc; }
};

template <>
struct CtcTimer<4u> {
  using Type = atmega_timer::Timer4Ctc;
  static Type& Get() { return atmega_timer::timer4_ctc; }
};

// The 5 names Timer5, as the 1 above Timer1, and a sketch writes Timer<5>:
// a constant kTimer5 would say no more (T-11).
template <>
struct CtcTimer<5u> {  // NOLINT(readability-magic-numbers)
  using Type = atmega_timer::Timer5Ctc;
  static Type& Get() { return atmega_timer::timer5_ctc; }
};
#endif

/*
 * The clock of the layers on the timer `Number` of AtmegaTimer: its interrupt
 * at the top of the count shows a layer, kLayersPerSecond times a second, and
 * that of compare match B lights it late, for the timers that dim.
 *
 * The functions keep their bodies here, against F-2: the Arduino builders
 * compile every source of the library for every AVR, and a source that drives
 * the timer would break the build of one without it, whether its sketch dims or
 * not.
 */
template <uint8_t Number>
class LayerClock {
 public:
  /*
   * Sets the timer up for the layers, stopped, with the callbacks of its two
   * interrupts. A timer begun before, as by the cube this one takes it from,
   * keeps its period, the layers', and its compare match B, which then calls
   * the new light: it is stopped and given these.
   */
  static void Begin(LayerCallbacks callbacks) {
    Timer& timer{CtcTimer<Number>::Get()};
    /*
     * All three, without a branch: Begin() fails where the timer is begun
     * already, and Stop() where it does not run; AttachInterrupt() then sets
     * what Begin() did not, and else repeats it.
     */
    atmega_timer::Discard(timer.Begin(kLayerPeriod, callbacks.update));
    atmega_timer::Discard(timer.Stop());
    atmega_timer::Discard(timer.AttachInterrupt(callbacks.update));
    // Two bytes, which the interrupt of compare match B reads.
    ATOMIC_BLOCK(ATOMIC_RESTORESTATE) { LightCallback() = callbacks.light; }
  }

  /*
   * Starts the timer at the bottom of its count. Returns Error::kWrongState
   * where it runs already, started by another than the cube.
   */
  static utl::Status Start() {
    if (!CtcTimer<Number>::Get().Start().IsOk()) {
      return Error::kWrongState;
    }
    return utl::Status::Ok();
  }

  // Stops the timer, and its interrupts with it.
  static void Stop() {
    // Fails where the timer is stopped already, as it then should be.
    atmega_timer::Discard(CtcTimer<Number>::Get().Stop());
  }

  /*
   * Turns the interrupt of compare match B on, at the count `point`, as
   * ToLightAt() returns it. Pre: no interrupt of compare match B comes
   * meanwhile, as it is off or the caller is an interrupt itself.
   */
  static void LightLate(uint16_t point) {
    /*
     * A point beyond kTop is refused: the compare stays at the point passed
     * last, which comes no more within this layer, as a point beyond the top
     * would not, and Update() sets the next.
     */
    bool const set{CtcTimer<Number>::Get()
                       .template EnableCompareAt<kLight>(point, &LightLayer)
                       .IsOk()};
    if (set) {
      LightPoint() = point;
    }
  }

  // The count LightLate() set last.
  static uint16_t LastLightPoint() { return LightPoint(); }

  // Turns the interrupt of compare match B off, which lights a layer late.
  static void StopLightingLate() {
    CtcTimer<Number>::Get().template DisableCompare<kLight>();
  }

  // The count of the timer now.
  static uint16_t Count() { return CtcTimer<Number>::Get().GetCount(); }

 private:
  using Timer = typename CtcTimer<Number>::Type;
  static constexpr atmega_timer::Channel kLight{atmega_timer::Channel::kB};

  // What compare match B calls: the light Begin() was given last, so that the
  // compare stays as it is when another cube takes the timer.
  static void LightLayer() { LightCallback()(); }

  // The light Begin() was given last.
  static atmega_timer::Callback& LightCallback() {
    static atmega_timer::Callback light{nullptr};
    return light;
  }

  // The count LightLate() set last, which a slice of BAM counts on from, so
  // that a late interrupt shortens no slice after it.
  static uint16_t volatile& LightPoint() {
    static uint16_t volatile point{0u};
    return point;
  }
};

/*
 * Returns the count at which a layer is lit, so that it is lit for
 * `lit_fraction` of its time, in kFractionsPerLayer, until the top of the count
 * darkens it.
 */
inline uint16_t ToLightAt(uint16_t lit_fraction) {
  uint_fast32_t const lit_counts{(lit_fraction * kCountsPerLayer) /
                                 kFractionsPerLayer};
  return static_cast<uint16_t>(kTop - lit_counts);
}

/*
 * The levels the brightness lies below the full: 0 for the full, so that it
 * starts as the full in .bss, with no value to copy from flash. A static of a
 * function in the header, not a variable defined in a .cpp, which every sketch
 * would link, a byte of RAM, whether it dims or not; this one only a sketch
 * that dims takes. Initialized when compiling, so with no guard.
 */
inline uint8_t volatile& LevelsBelowFull() {
  static uint8_t volatile levels{0u};
  return levels;
}

/*
 * Whether a layer waits in the shift registers for the interrupt of compare
 * match B. Read and written by the two interrupts only, which do not interrupt
 * each other. A static as that of LevelsBelowFull().
 */
inline bool volatile& LayerWaitingFlag() {
  static bool volatile waiting{false};
  return waiting;
}

}  // namespace internal
}  // namespace ledcube

#endif  // defined(__AVR__) || !defined(ARDUINO)

#endif  // LEDCUBE_SRC_LEDCUBE_PLATFORM_AVR_LAYER_CLOCK_H_

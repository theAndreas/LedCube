// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief A timer of an STM32, by the HardwareTimer of its core, as the clock of
 *        the layers, for the timer a LedCube dims through.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_PLATFORM_STM32_STM32LAYERCLOCK_H_
#define LEDCUBE_SRC_LEDCUBE_PLATFORM_STM32_STM32LAYERCLOCK_H_

// Nothing on another board; the tests on the host define no ARDUINO.
#if defined(ARDUINO_ARCH_STM32) || !defined(ARDUINO)

#include <HardwareTimer.h>
#include <Utl.h>
#include <stdint.h>
#include <utl/status.h>

#include "ledcube/Error.h"
#include "ledcube/hardware/layer_callbacks.h"
#include "ledcube/hardware/layer_state.h"
#include "ledcube/math/divide_up.h"

namespace ledcube {
namespace internal {

/*
 * The timer of the chip that `Number` names, TIM1 to TIM5, each with
 * four compares, of which not every chip has each. Which ones the core takes
 * for its tone() and Servo, the board's variant says: TIM10 and TIM11 on the
 * Black Pill, but TIM2 and TIM3 on the Blue Pill.
 */
template <uint8_t Number>
struct Stm32TimerOf {
  static constexpr bool kExists{false};
};

#ifdef TIM1
template <>
struct Stm32TimerOf<1u> {
  static constexpr bool kExists{true};
  static void SetUp(HardwareTimer& timer) { timer.setup(TIM1); }
};
#endif

#ifdef TIM2
template <>
struct Stm32TimerOf<2u> {
  static constexpr bool kExists{true};
  static void SetUp(HardwareTimer& timer) { timer.setup(TIM2); }
};
#endif

#ifdef TIM3
template <>
struct Stm32TimerOf<3u> {
  static constexpr bool kExists{true};
  static void SetUp(HardwareTimer& timer) { timer.setup(TIM3); }
};
#endif

#ifdef TIM4
template <>
struct Stm32TimerOf<4u> {
  static constexpr bool kExists{true};
  static void SetUp(HardwareTimer& timer) { timer.setup(TIM4); }
};
#endif

#ifdef TIM5
// The 5 names TIM5, as the 1 above TIM1, and a sketch writes Timer<5>: a
// constant kTimer5 would say no more (T-11).
template <>
struct Stm32TimerOf<5u> {  // NOLINT(readability-magic-numbers)
  static constexpr bool kExists{true};
  static void SetUp(HardwareTimer& timer) { timer.setup(TIM5); }
};
#endif

/*
 * The clock of the layers on the timer `Number`, with the functions of the
 * AVR's LayerClock that Timer and BamTimer call: its interrupt at the overflow
 * shows a layer, kLayersPerSecond times a second, and that of compare 1 lights
 * it late. The core gives both the same priority, so that neither interrupts
 * the other, as on the AVR. Where interrupts are held off until both wait, the
 * core calls the light first, and that layer stays dark until the next.
 *
 * The functions keep their bodies here, against F-2, as those of LayerClock: a
 * source would take a timer of the chip for every sketch.
 */
template <uint8_t Number>
class Stm32LayerClock {
  static_assert(Stm32TimerOf<Number>::kExists,
                "LedCube: the timer is one of TIM1 to TIM5 that the chip has");

 public:
  /*
   * Sets the timer up for the layers, stopped, with what its two interrupts
   * call. One begun before, as by the cube this one takes it from, keeps the
   * count it lights at.
   */
  static void Begin(LayerCallbacks callbacks) {
    HardwareTimer& timer{CoreTimer()};
    // Once: the core ends the program at a second setup().
    if (!IsSetUp()) {
      Stm32TimerOf<Number>::SetUp(timer);
      IsSetUp() = true;
    }
    timer.pause();
    timer.setOverflow(kLayersPerSecond, HERTZ_FORMAT);
    Callbacks() = callbacks;
    // The first light turns its interrupt on with the flag as it stands, raised
    // since the count and the compare met at 0.
    timer.manageIT(kLight, CLEAR_IT);
    // A function is kept within the std::function: no heap (M-1).
    timer.attachInterrupt(kLight, callbacks.light);
    // On from the first light on, though nothing may dim; Start() turns it on
    // where a layer is lit late.
    timer.manageIT(kLight, DISABLE_IT);
  }

  /*
   * Starts the timer at the bottom of its count. Returns Error::kWrongState
   * where it runs already. Pre: Begin() was called.
   */
  static utl::Status Start() {
    HardwareTimer& timer{CoreTimer()};
    if (timer.isRunning()) {
      return Error::kWrongState;
    }
    timer.setCount(0u);
    // Attached anew, which clears the flag that a compare or an overflow set
    // while the timer stood has raised: the first layer would come at once.
    timer.detachInterrupt();
    timer.attachInterrupt(Callbacks().update);
    timer.resume();
    // Turned off by pause(), and not on again by resume().
    if (LightsLate()) {
      EnableLight();
    }
    return utl::Status::Ok();
  }

  // Stops the timer, and its interrupts with it. Pre: Begin() was called.
  static void Stop() { CoreTimer().pause(); }

  // The counts of a layer's time, at most 65536. Pre: Begin() was called.
  static uint32_t CountsPerLayer() { return CoreTimer().getOverflow(); }

  /*
   * The counts that `cycles` of the CPU take, rounded up. The timer counts
   * slower than the CPU: its prescaler makes a layer fit 16 bits. Pre: Begin()
   * was called, and `cycles` is at most 32768, so that DivideUp() stays within
   * 32 bits.
   */
  static uint32_t ToCounts(uint32_t cycles) {
    // F-5: the check asks for the header of the one chip compiled for;
    // HardwareTimer.h brings that of any, and without it nothing compiles.
    // NOLINTNEXTLINE(misc-include-cleaner)
    uint32_t const cycles_per_layer{SystemCoreClock / kLayersPerSecond};
    return DivideUp(cycles * CountsPerLayer(), cycles_per_layer);
  }

  // Calls `action` with the interrupts off, and leaves them as they were.
  template <typename Action>
  static void WithoutInterrupts(Action const& action) {
    // F-5: the check asks for CMSIS' header of the one compiler, which is not
    // to be included by itself; HardwareTimer.h brings it, or nothing compiles.
    // NOLINTNEXTLINE(misc-include-cleaner)
    uint32_t const mask{__get_PRIMASK()};
    // NOLINTNEXTLINE(misc-include-cleaner): F-5, as said above
    __disable_irq();
    action();
    // NOLINTNEXTLINE(misc-include-cleaner): F-5, as said above
    __set_PRIMASK(mask);
  }

  /*
   * Returns the count at which a layer is lit, so that it is lit for
   * `lit_fraction` of its time, in kFractionsPerLayer, until the overflow
   * darkens it. Pre: Begin() was called, as the counts of a layer depend on
   * the clock of the timer, which the core sets at the start.
   */
  static uint16_t ToLightAt(uint16_t lit_fraction) {
    // At most 65536, so that the product stays within 32 bits.
    uint32_t const counts{CountsPerLayer()};
    uint32_t const lit_counts{(lit_fraction * counts) / kFractionsPerLayer};
    return static_cast<uint16_t>((counts - 1u) - lit_counts);
  }

  // Turns the interrupt of the compare on, at the count `point`, as
  // ToLightAt() returns it.
  static void LightLate(uint16_t point) {
    CoreTimer().setCaptureCompare(kLight, point);
    LightsLate() = true;
    EnableLight();
  }

  // The count LightLate() set last.
  static uint16_t LastLightPoint() {
    return static_cast<uint16_t>(CoreTimer().getCaptureCompare(kLight));
  }

  // Turns the interrupt of the compare off, which lights a layer late.
  static void StopLightingLate() {
    LightsLate() = false;
    CoreTimer().manageIT(kLight, DISABLE_IT);
  }

 private:
  // The compare that lights a layer late.
  static constexpr uint32_t kLight{1u};

  // Its flag cleared first: a match raises it also while the interrupt is off.
  static void EnableLight() {
    CoreTimer().manageIT(kLight, CLEAR_IT);
    CoreTimer().manageIT(kLight, ENABLE_IT);
  }

  /*
   * The core's object of the timer, made at the first Begin(), not before
   * main(), as its order among the globals would be open; its destructor, the
   * core's, against M-5, runs at an end the device never reaches. No interrupt
   * finds it half made, as Begin() makes it before it turns any on.
   */
  static HardwareTimer& CoreTimer() {
    // NOLINTNEXTLINE(bugprone-dynamic-static-initializers): M-5, as said above
    static HardwareTimer timer;
    return timer;
  }

  // What the interrupts call, kept for Start().
  static LayerCallbacks& Callbacks() {
    static LayerCallbacks callbacks{nullptr, nullptr};
    return callbacks;
  }

  static bool& IsSetUp() {
    static bool is_set_up{false};
    return is_set_up;
  }

  // Whether the interrupt of the compare is to be on while the timer runs.
  static bool& LightsLate() {
    static bool lights_late{false};
    return lights_late;
  }
};

}  // namespace internal
}  // namespace ledcube

#endif  // defined(ARDUINO_ARCH_STM32) || !defined(ARDUINO)

#endif  // LEDCUBE_SRC_LEDCUBE_PLATFORM_STM32_STM32LAYERCLOCK_H_

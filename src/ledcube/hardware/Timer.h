// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief A timer of the board as the clock of LedCube::Update().
 */

#ifndef LEDCUBE_SRC_LEDCUBE_HARDWARE_TIMER_H_
#define LEDCUBE_SRC_LEDCUBE_HARDWARE_TIMER_H_

// Nothing on a board of another controller; the tests on the host define no
// ARDUINO.
#if defined(__AVR__) || defined(ARDUINO_ARCH_STM32) || !defined(ARDUINO)

#include <Utl.h>
#include <stdint.h>
#include <utl/status.h>

#include "ledcube/Frame.h"
#include "ledcube/hardware/brightness.h"
#include "ledcube/hardware/layer_callbacks.h"
#include "ledcube/hardware/layer_state.h"
#ifdef ARDUINO_ARCH_STM32
#include "ledcube/platform/stm32/Stm32LayerClock.h"
#else
#include "ledcube/platform/avr/layer_clock.h"
#endif

namespace ledcube {

namespace internal {

// The clock of the layers of the board's controller; in the tests on the host
// the AVR's.
#ifdef ARDUINO_ARCH_STM32
template <uint8_t Number>
using BoardLayerClock = Stm32LayerClock<Number>;
#else
template <uint8_t Number>
using BoardLayerClock = LayerClock<Number>;
#endif

}  // namespace internal

/*!
 * \brief A timer of the board as the clock of LedCube::Update(): Timer1 on the
 *        Uno and the Nano, Timer1 or Timer3 to Timer5 on the Mega, TIM1 to TIM5
 *        on an STM32.
 *
 * It is the same on each of them, so that a sketch with `Timer<1>` runs on all.
 *
 * Given to a LedCube as its timer, `LedCube<11, 13, 10, Timer<1>>`, it calls
 * Update() 800 times a second, so that the cube shows 100 frames a second, 8
 * layers each, from LedCube::Start() on:
 *
 * \code{.cpp}
 * ledcube::LedCube<11, 13, 10, ledcube::Timer<1>> cube;
 *
 * void setup() {
 *   cube.Begin();
 *   ledcube::Discard(cube.Start());  // cannot fail after Begin()
 * }
 * \endcode
 *
 * The timer is then the cube's, its interrupts AtmegaTimer's or, on an STM32,
 * those of the core's HardwareTimer: on an AVR `analogWrite()` on its pins
 * no longer works, 9 and 10 for Timer1 on the Uno, and on the Mega
 * 11 and 12 for Timer1, 5, 2 and 3 for Timer3, 6, 7 and 8 for Timer4, 46, 45
 * and 44 for Timer5, nor does the Servo library where it takes the timer:
 * Timer1 on the Uno, and on the Mega Timer5, then Timer1, Timer3 and Timer4,
 * twelve servos each.
 *
 * On an STM32 the pins of the timer are in its datasheet, and `analogWrite()`
 * on one of them changes the pace and the brightness of the cube: it sets the
 * timer to a frequency of its own. The Servo library and `tone()` take the
 * timers that the board's variant names TIMER_SERVO and TIMER_TONE, TIM11 and
 * TIM10 on the Black Pill; a cube takes another.
 * `noTone(pin, true)` turns off the interrupt that TIM10 shares with TIM1, and
 * stops a cube on `Timer<1>` there: call `noTone(pin)`, or take another timer
 * for the cube.
 *
 * It dims the cube as well: its interrupt of a compare match lights each layer
 * late, for the time the brightness asks, and calls Light(), see
 * LedCube::SetBrightness().
 *
 * \tparam Number The number of the timer: 1, or 3 to 5 on the ATmega2560, or 1
 *                to 5 on an STM32, where the chip has it.
 * \tparam Clock The clock of the controller, which a sketch leaves out.
 */
template <uint8_t Number, typename Clock = internal::BoardLayerClock<Number>>
class Timer {
 public:
  /*! \brief It lights a layer late, so that a LedCube can dim through it. */
  static constexpr bool kDims{true};
  /*! \brief The full brightness, the greatest level it takes. */
  static constexpr uint8_t kMaxBrightness{ledcube::kMaxBrightness};
  /*! \brief What the cube shows through it: a frame of one bit per voxel. */
  using Image = Frame;

  /*!
   * \brief Sets the timer up, stopped, to call the callbacks of LedCube.
   *
   * LedCube::Begin() calls it. A timer that another cube began before is the
   * new cube's from then on, at the brightness it had.
   *
   * \param[in] callbacks What its interrupts call.
   */
  static void Begin(internal::LayerCallbacks callbacks) {
    Clock::Begin(callbacks);
  }

  /*!
   * \brief Starts the timer. LedCube::Start() calls it.
   *
   * \return Ok, or Error::kWrongState where the timer runs already, started by
   *         another than the cube.
   * \pre Begin() was called.
   */
  static utl::Status Start() { return Clock::Start(); }

  /*!
   * \brief Stops the timer. LedCube::Stop() calls it.
   *
   * \pre Begin() was called.
   */
  static void Stop() { Clock::Stop(); }

  /*!
   * \brief Lights each layer for the time of `level`, by the interrupt of its
   *        compare match, which comes that long before the next layer's.
   *
   * At the full level and at 0 the interrupt is off: Update() shows the layer
   * at once, or shows none. LedCube::SetBrightness() calls it.
   *
   * \param[in] level The brightness.
   * \pre `level` is at most kMaxBrightness.
   * \pre Begin() was called: the timer takes a compare only once it is begun.
   */
  static void SetBrightness(uint8_t level) {
    // The interrupt off first: one that came between the level and the count
    // would light a layer of the new level at the old time.
    Clock::StopLightingLate();
    internal::LevelsBelowFull() = static_cast<uint8_t>(kMaxBrightness - level);
    bool const dims{(level != 0u) && (level < kMaxBrightness)};
    if (dims) {
      uint16_t const lit_fraction{internal::ToLitFraction(level)};
      Clock::LightLate(Clock::ToLightAt(lit_fraction));
    }
  }

  /*!
   * \brief Shows the layer LedCube::Update() shifted out: at once at the full
   *        level, else it leaves the layer waiting for LedCube::Light().
   *
   * \tparam Chain The chain of 74HC595 that holds the layer.
   * \param[in] level The brightness, as Brightness() returned it; not 0.
   */
  template <typename Chain>
  static void Show(uint8_t level) {
    if (level == kMaxBrightness) {
      Chain::Show();
    } else {
      SetLayerWaiting(true);
    }
  }

  /*!
   * \brief Returns whether a layer waits in the shift registers for the
   *        interrupt of its compare match to light it.
   */
  static bool LayerWaiting() { return internal::LayerWaitingFlag(); }

  /*!
   * \brief Sets whether a layer waits for the interrupt of its compare match.
   *
   * \param[in] waiting True once a layer is shifted for it, false once lit.
   */
  static void SetLayerWaiting(bool waiting) {
    internal::LayerWaitingFlag() = waiting;
  }

  /*!
   * \brief Returns the brightness SetBrightness() set last, the full before.
   *
   * Read by LedCube::Update(), in the interrupt: a byte.
   */
  static uint8_t Brightness() {
    return static_cast<uint8_t>(kMaxBrightness - internal::LevelsBelowFull());
  }
};

}  // namespace ledcube

#endif  // An AVR, an STM32 or the host

#endif  // LEDCUBE_SRC_LEDCUBE_HARDWARE_TIMER_H_

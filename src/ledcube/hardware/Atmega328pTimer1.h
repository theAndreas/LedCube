// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Timer1 of an ATmega328P as the clock of LedCube::Update().
 */

#ifndef LEDCUBE_SRC_LEDCUBE_HARDWARE_ATMEGA328PTIMER1_H_
#define LEDCUBE_SRC_LEDCUBE_HARDWARE_ATMEGA328PTIMER1_H_

#include <stdint.h>

#include "ledcube/hardware/brightness.h"
#include "ledcube/hardware/layer_clock.h"

namespace ledcube {

/*!
 * \brief Timer1 of an ATmega328P, as on the Uno and the Nano, as the clock of
 *        LedCube::Update().
 *
 * It interrupts 800 times a second, so that the cube shows 100 frames a
 * second, 8 layers each; the sketch calls Update() from the interrupt:
 *
 * \code{.cpp}
 * ISR(TIMER1_COMPA_vect) { cube.Update(); }
 *
 * void setup() {
 *   cube.Begin();
 *   ledcube::Discard(cube.Start());  // cannot fail after Begin()
 *   ledcube::Atmega328pTimer1::Begin();
 * }
 * \endcode
 *
 * Timer1 is then taken: the Servo library, and `analogWrite()` on pins 9 and
 * 10, which use it as well, no longer work.
 *
 * Given to a LedCube as its timer, `LedCube<11, 13, 10, Atmega328pTimer1>`, it
 * dims the cube as well: its interrupt of compare match B lights each layer
 * late, for the time the brightness asks, and the sketch calls Light() from
 * it, see LedCube::SetBrightness().
 */
class Atmega328pTimer1 {
 public:
  /*! \brief It lights a layer late, so that a LedCube can dim through it. */
  static constexpr bool kDims{true};
  /*! \brief The full brightness, the greatest level it takes. */
  static constexpr uint8_t kMaxBrightness{ledcube::kMaxBrightness};

  /*!
   * \brief Starts the timer, its interrupt of compare match A 800 times a
   *        second.
   *
   * Called once, in `setup()`, before the interrupts the sketch enables: a
   * register of 16 bits is written in two steps.
   */
  static void Begin() { internal::BeginLayerClock(); }

  /*!
   * \brief Lights each layer for the time of `level`, by the interrupt of
   *        compare match B, which comes that long before the next layer's.
   *
   * At the full level and at 0 the interrupt is off: Update() shows the layer
   * at once, or shows none. LedCube::SetBrightness() calls it.
   *
   * \param[in] level The brightness, 0 to kMaxBrightness.
   * \pre `level` is at most kMaxBrightness.
   * \pre Begin() was called: the core leaves Timer1 a PWM, where OCR1B takes a
   *      value only at the top of the count, so the next Begin() would find it
   *      unwritten.
   */
  static void SetBrightness(uint8_t level) {
    // The interrupt off first: one that came between the level and the count
    // would light a layer of the new level at the old time.
    internal::StopLightingLayersLate();
    LevelsBelowFull() = static_cast<uint8_t>(kMaxBrightness - level);
    bool const dims{(level != 0u) && (level < kMaxBrightness)};
    if (dims) {
      internal::LightLayersLate(internal::ToLitFraction(level));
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
   *        interrupt of compare match B to light it.
   *
   * Set by LedCube::Update() below the full brightness, cleared by
   * LedCube::Light(): where the level changed in between, so that no Light()
   * came, the next Update() shifts zeros before it darkens the cube.
   */
  static bool LayerWaiting() { return internal::LayerWaitingFlag(); }

  /*!
   * \brief Sets whether a layer waits for the interrupt of compare match B.
   *
   * \param[in] waiting True once a layer is shifted for it, false once lit.
   */
  static void SetLayerWaiting(bool waiting) {
    internal::LayerWaitingFlag() = waiting;
  }

  /*!
   * \brief Returns the brightness SetBrightness() set last, the full before.
   *
   * Read by LedCube::Update() and Light(), in the interrupts: a byte.
   */
  static uint8_t Brightness() {
    return static_cast<uint8_t>(kMaxBrightness - LevelsBelowFull());
  }

 private:
  // The levels the brightness lies below the full: 0 for the full, so that it
  // starts as the full in .bss, with no value to copy from flash. A static of
  // a function in the header, not a member defined in a .cpp, which every
  // sketch would link, a byte of RAM, whether it dims or not; this one only a
  // sketch that dims takes. Initialized when compiling, so with no guard.
  static uint8_t volatile& LevelsBelowFull() {
    static uint8_t volatile levels{0u};
    return levels;
  }
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_HARDWARE_ATMEGA328PTIMER1_H_

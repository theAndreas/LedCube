// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Timer1 of an ATmega328P as the clock of LedCube::Update().
 */

#ifndef LEDCUBE_SRC_LEDCUBE_HARDWARE_ATMEGA328PTIMER1_H_
#define LEDCUBE_SRC_LEDCUBE_HARDWARE_ATMEGA328PTIMER1_H_

#include <Utl.h>
#include <avr/io.h>
#include <stdint.h>
#include <util/atomic.h>
#include <utl/bit.h>

#include "ledcube/hardware/brightness.h"

#ifndef F_CPU
#error \
    "Atmega328pTimer1: F_CPU, the clock in Hz, as the board's build passes it"
#endif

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

  /*!
   * \brief Starts the timer, its interrupt of compare match A 800 times a
   *        second.
   *
   * Called once, in `setup()`, before the interrupts the sketch enables: a
   * register of 16 bits is written in two steps.
   */
  static void Begin() {
    // The core starts the timer as a PWM for analogWrite(); no pin is driven
    // by it from here on.
    TCCR1A = 0u;
    TCCR1B = kClearOnMatchByEight;
    OCR1A = kTop;
    TCNT1 = 0u;
    utl::Bit<uint8_t>::SetBits(TIMSK1, utl::Bit<uint8_t>::ToMask(OCIE1A));
  }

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
    utl::Bit<uint8_t>::ClearBits(TIMSK1, kCompareMatchB);
    LevelsBelowFull() = static_cast<uint8_t>(kMaxBrightness - level);
    bool const dims{(level != 0u) && (level < kMaxBrightness)};
    if (dims) {
      uint16_t const light_at{LightAt(level)};
      // Its two bytes go through one place for the high byte, which every
      // register of 16 bits of Timer1 shares: an interrupt that read TCNT1
      // in between would write its own high byte into OCR1B (AVR-2).
      ATOMIC_BLOCK(ATOMIC_RESTORESTATE) { OCR1B = light_at; }
      // A flag of TIFR1 is cleared by writing a 1 to it: a match flagged
      // before would light the next layer at once.
      TIFR1 = kCompareMatchB;
      utl::Bit<uint8_t>::SetBits(TIMSK1, kCompareMatchB);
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
  static bool LayerWaiting() { return LayerWaitingFlag(); }

  /*!
   * \brief Sets whether a layer waits for the interrupt of compare match B.
   *
   * \param[in] waiting True once a layer is shifted for it, false once lit.
   */
  static void SetLayerWaiting(bool waiting) { LayerWaitingFlag() = waiting; }

  /*!
   * \brief Returns the brightness SetBrightness() set last, the full before.
   *
   * Read by LedCube::Update() and Light(), in the interrupts: a byte.
   */
  static uint8_t Brightness() {
    return static_cast<uint8_t>(kMaxBrightness - LevelsBelowFull());
  }

 private:
  static constexpr uint16_t kInterruptsPerSecond{800u};
  static constexpr uint8_t kPrescaler{8u};
  static constexpr uint32_t kCountsPerSecond{F_CPU / kPrescaler};
  // The count runs from 0 to kTop and starts over, an interrupt each time.
  static constexpr uint32_t kLastCount{
      (kCountsPerSecond / kInterruptsPerSecond) - 1u};
  // Timer1 counts in 16 bits.
  static constexpr uint32_t kMaxTop{0xFFFFu};
  static_assert(kLastCount <= kMaxTop,
                "Atmega328pTimer1: the count exceeds Timer1's 16 bits");
  static constexpr uint16_t kTop{static_cast<uint16_t>(kLastCount)};
  // The counts of a layer's time, 2500 on the Uno.
  static constexpr uint32_t kCountsPerLayer{kLastCount + 1u};
  // ToLitFraction() is in 65536ths.
  static constexpr uint32_t kFractionsPerLayer{65536uL};
  // The bit of compare match B, in TIMSK1 and TIFR1 alike.
  static constexpr uint8_t kCompareMatchB{utl::Bit<uint8_t>::ToMask(OCIE1B)};
  static_assert(OCIE1B == OCF1B,
                "Atmega328pTimer1: compare match B at one bit in both");

  // The levels the brightness lies below the full: 0 for the full, so that it
  // starts as the full in .bss, with no value to copy from flash. A static of
  // a function in the header, not a member defined in a .cpp, which every
  // sketch would link, a byte of RAM, whether it dims or not; this one only a
  // sketch that dims takes. Initialized when compiling, so with no guard.
  static uint8_t volatile& LevelsBelowFull() {
    static uint8_t volatile levels{0u};
    return levels;
  }

  // As LevelsBelowFull(); read and written by the two interrupts only, which
  // do not interrupt each other.
  static bool volatile& LayerWaitingFlag() {
    static bool volatile waiting{false};
    return waiting;
  }

  // The count at which a layer is lit, so that it is lit for the time of
  // `level` until compare match A at kTop darkens it.
  static uint16_t LightAt(uint8_t level) {
    uint_fast32_t const lit_counts{
        (internal::ToLitFraction(level) * kCountsPerLayer) /
        kFractionsPerLayer};
    return static_cast<uint16_t>(kTop - lit_counts);
  }
  // Clear timer on compare match with OCR1A (WGM12), the clock divided by 8
  // (CS11).
  static constexpr uint8_t kClearOnMatchByEight{
      utl::Bit<uint8_t>::SetBit(utl::Bit<uint8_t>::ToMask(WGM12), CS11)};
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_HARDWARE_ATMEGA328PTIMER1_H_

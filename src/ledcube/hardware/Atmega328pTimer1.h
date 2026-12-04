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
#include <utl/bit.h>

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
 */
class Atmega328pTimer1 {
 public:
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
  // Clear timer on compare match with OCR1A (WGM12), the clock divided by 8
  // (CS11).
  static constexpr uint8_t kClearOnMatchByEight{
      utl::Bit<uint8_t>::SetBit(utl::Bit<uint8_t>::ToMask(WGM12), CS11)};
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_HARDWARE_ATMEGA328PTIMER1_H_

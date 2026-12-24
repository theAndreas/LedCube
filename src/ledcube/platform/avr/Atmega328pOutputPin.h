// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief A pin of a board with an ATmega328P as an output, written through its
 *        port register.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_PLATFORM_AVR_ATMEGA328POUTPUTPIN_H_
#define LEDCUBE_SRC_LEDCUBE_PLATFORM_AVR_ATMEGA328POUTPUTPIN_H_

// Nothing on a board without an AVR; the tests on the host define no ARDUINO.
#if defined(__AVR__) || !defined(ARDUINO)

#include <Arduino.h>
#include <Utl.h>
#include <avr/io.h>
#include <stdint.h>
#include <utl/bit.h>

namespace ledcube {
namespace internal {

/*!
 * \brief A pin of a board with an ATmega328P as an output, written through its
 *        port register.
 *
 * The pins as the Arduino core numbers them on the Uno, the Nano and the Pro
 * Mini: 0 to 7 are the bits of port D, 8 to 13 bits 0 to 5 of port B, and 14
 * to 19, A0 to A5, bits 0 to 5 of port C. The core's `digitalWrite()` looks
 * the port and the bit up in its tables in flash on every call; here they are
 * known when compiling, and avr-gcc makes each of Begin() and Write() one
 * `sbi` or `cbi`, 2 bytes of flash and 2 cycles. No RAM.
 *
 * \tparam Pin The number of the pin, 0 to 19.
 */
template <uint8_t Pin>
class Atmega328pOutputPin {
 public:
  /*!
   * \brief Makes the pin an output, the other pins of its port left as they
   *        were.
   */
  static void Begin() {
    utl::Bit<uint8_t>::SetBits(DirectionRegister(), kMask);
  }

  /*!
   * \brief Sets the pin to `level`, the other pins of its port left as they
   *        were.
   *
   * \param[in] level `LOW` clears the pin; any other level sets it, as the
   *                  core's `digitalWrite()` does.
   */
  static void Write(uint8_t level) {
    if (level == LOW) {
      utl::Bit<uint8_t>::ClearBits(OutputRegister(), kMask);
    } else {
      utl::Bit<uint8_t>::SetBits(OutputRegister(), kMask);
    }
  }

 private:
  static constexpr uint8_t kFirstPinOfPortB{8u};
  static constexpr uint8_t kFirstPinOfPortC{14u};
  static constexpr uint8_t kPinCount{20u};
  static_assert(Pin < kPinCount,
                "Atmega328pOutputPin: the pins of an ATmega328P board are 0 to "
                "19");

  static constexpr bool kOnPortD{(Pin < kFirstPinOfPortB)};
  static constexpr bool kOnPortB{!kOnPortD && (Pin < kFirstPinOfPortC)};
  static constexpr uint8_t kFirstPinBeyondPortD{kOnPortB ? kFirstPinOfPortB
                                                         : kFirstPinOfPortC};
  static constexpr uint8_t kFirstPinOfPort{kOnPortD ? uint8_t{0u}
                                                    : kFirstPinBeyondPortD};
  static constexpr uint8_t kMask{
      utl::Bit<uint8_t>::ToMask(static_cast<uint8_t>(Pin - kFirstPinOfPort))};

  static uint8_t volatile& DirectionRegister() {
    if (kOnPortD) {
      return DDRD;
    }
    if (kOnPortB) {
      return DDRB;
    }
    return DDRC;
  }

  static uint8_t volatile& OutputRegister() {
    if (kOnPortD) {
      return PORTD;
    }
    if (kOnPortB) {
      return PORTB;
    }
    return PORTC;
  }
};

}  // namespace internal
}  // namespace ledcube

#endif  // defined(__AVR__) || !defined(ARDUINO)

#endif  // LEDCUBE_SRC_LEDCUBE_PLATFORM_AVR_ATMEGA328POUTPUTPIN_H_

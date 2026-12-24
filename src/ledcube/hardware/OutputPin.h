// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief A pin of the board as an output, its number known when compiling.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_HARDWARE_OUTPUTPIN_H_
#define LEDCUBE_SRC_LEDCUBE_HARDWARE_OUTPUTPIN_H_

#include <stdint.h>

#ifdef __AVR_ATmega328P__
#include "ledcube/platform/avr/Atmega328pOutputPin.h"
#elif defined(__AVR_ATmega2560__)
#include "ledcube/platform/avr/Atmega2560OutputPin.h"
#else
#include <Arduino.h>
#endif

namespace ledcube {
namespace internal {

/*!
 * \brief A pin of the board as an output, its number known when compiling.
 *
 * On a board with an ATmega328P, as the Uno and the Nano, it writes the pin's
 * port register through Atmega328pOutputPin, and on the Mega 2560 through
 * Atmega2560OutputPin; on any other board, and in the tests on the host, it
 * calls the core.
 *
 * \tparam Pin The number of the pin, as the core numbers it.
 */
template <uint8_t Pin>
class OutputPin {
 public:
  /*! \brief Makes the pin an output. */
  static void Begin() {
#ifdef __AVR_ATmega328P__
    Atmega328pOutputPin<Pin>::Begin();
#elif defined(__AVR_ATmega2560__)
    Atmega2560OutputPin<Pin>::Begin();
#else
    pinMode(Pin, OUTPUT);
#endif
  }

  /*!
   * \brief Sets the pin to `level`.
   *
   * \param[in] level `HIGH` or `LOW`.
   */
  static void Write(uint8_t level) {
#ifdef __AVR_ATmega328P__
    Atmega328pOutputPin<Pin>::Write(level);
#elif defined(__AVR_ATmega2560__)
    Atmega2560OutputPin<Pin>::Write(level);
#else
    digitalWrite(Pin, level);
#endif
  }
};

}  // namespace internal
}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_HARDWARE_OUTPUTPIN_H_

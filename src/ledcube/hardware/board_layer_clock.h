// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief The clock of the layers of the board's controller, for the timers that
 *        are the same on every board.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_HARDWARE_BOARD_LAYER_CLOCK_H_
#define LEDCUBE_SRC_LEDCUBE_HARDWARE_BOARD_LAYER_CLOCK_H_

// Nothing on a board of another controller; the tests on the host define no
// ARDUINO.
#if defined(__AVR__) || defined(ARDUINO_ARCH_STM32) || !defined(ARDUINO)

#include <stdint.h>

#ifdef ARDUINO_ARCH_STM32
#include "ledcube/platform/stm32/Stm32LayerClock.h"
#else
#include "ledcube/platform/avr/layer_clock.h"
#endif

namespace ledcube {
namespace internal {

// In the tests on the host the AVR's.
#ifdef ARDUINO_ARCH_STM32
template <uint8_t Number>
using BoardLayerClock = Stm32LayerClock<Number>;
#else
template <uint8_t Number>
using BoardLayerClock = LayerClock<Number>;
#endif

}  // namespace internal
}  // namespace ledcube

#endif  // An AVR, an STM32 or the host

#endif  // LEDCUBE_SRC_LEDCUBE_HARDWARE_BOARD_LAYER_CLOCK_H_

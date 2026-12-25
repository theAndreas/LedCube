// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief The hardware SPI of an STM32, by the SPI library of its core, as the
 *        master of its bus.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_PLATFORM_STM32_STM32SPI_H_
#define LEDCUBE_SRC_LEDCUBE_PLATFORM_STM32_STM32SPI_H_

// For LEDCUBE_USE_SPI, which only #if reads.
#include "ledcube/config.h"  // IWYU pragma: keep

// Nothing on another board, nor without the SPI, as the Arduino builders then
// do not find the core's SPI library; the tests on the host define no ARDUINO.
#if (defined(ARDUINO_ARCH_STM32) && LEDCUBE_USE_SPI) || !defined(ARDUINO)

#include <SPI.h>
#include <stdint.h>

namespace ledcube {
namespace internal {

/*!
 * \brief The hardware SPI of an STM32, as the master of its bus: mode 0, the
 *        most significant bit first, at 12 MHz at most.
 *
 * Through the core's object `SPI`, at its pins MOSI, MISO and SCK, with the
 * functions of AvrSpi. It takes the bus for itself: no other device may share
 * it.
 */
class Stm32Spi {
 public:
  /*! \brief Gives the SPI its pins and makes it the master of its bus. */
  static void Begin() {
    SPI.begin();
    // Never ended: the bus is the cube's, and Send() need not set it up anew.
    SPI.beginTransaction(SPISettings(kMaxClock, MSBFIRST, SPI_MODE0));
  }

  /*!
   * \brief Sends `data` and returns once it is out.
   *
   * It waits for the 8 bits, less than a microsecond at 12 MHz, too short to
   * hand over to an interrupt.
   *
   * \param[in] data The byte to send.
   * \pre Begin() was called; else the core writes through a null pointer.
   */
  static void Send(uint8_t data) { SPI.transfer(data, SPI_TRANSMITONLY); }

 private:
  /*
   * In Hz; the core takes the next lower clock its divider gives, 12 MHz of the
   * 96 MHz of the Black Pill. The next higher, 24 MHz, is too near the 25 MHz a
   * 74HC595 shifts at, at 4.5 V, with a buffer before it.
   */
  static constexpr uint32_t kMaxClock{12000000u};
};

}  // namespace internal
}  // namespace ledcube

#endif  // An STM32 with the SPI, or the host

#endif  // LEDCUBE_SRC_LEDCUBE_PLATFORM_STM32_STM32SPI_H_

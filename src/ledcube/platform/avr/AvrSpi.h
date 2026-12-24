// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief The hardware SPI of an AVR, as the master of its bus.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_PLATFORM_AVR_AVRSPI_H_
#define LEDCUBE_SRC_LEDCUBE_PLATFORM_AVR_AVRSPI_H_

// Nothing on a board without an AVR; the tests on the host define no ARDUINO.
#if defined(__AVR__) || !defined(ARDUINO)

#include <Arduino.h>
#include <Utl.h>
#include <avr/io.h>
#include <stdint.h>
#include <utl/bit.h>

#include "ledcube/hardware/OutputPin.h"

namespace ledcube {
namespace internal {

/*!
 * \brief The hardware SPI of an AVR, as the master of its bus: mode 0, the most
 *        significant bit first, at half the CPU's clock.
 *
 * Through its registers SPCR, SPSR and SPDR, which every classic AVR has,
 * rather than the core's SPI library: its `begin()` brings the core's
 * `pinMode()` and `digitalWrite()` and their tables, 374 bytes of flash on the
 * Uno (roadmap.md D-2), where this takes the pins through OutputPin. It takes
 * the bus for itself, at 8 MHz on the Uno: no other device may share it.
 */
class AvrSpi {
 public:
  /*!
   * \brief Makes MOSI, SCK and SS outputs and the SPI the master of its bus.
   *
   * SS stays an output: as an input at low, it would make the SPI a slave.
   */
  static void Begin() {
    OutputPin<SS>::Begin();
    OutputPin<MOSI>::Begin();
    OutputPin<SCK>::Begin();
    SPCR = kMasterInModeZero;
    SPSR = kDoubleSpeed;
  }

  /*!
   * \brief Sends `data` and returns once it is out.
   *
   * It waits the 16 cycles of the CPU a byte takes at half its clock, too few
   * to hand over to an interrupt.
   *
   * \param[in] data The byte to send.
   * \pre Begin() was called, and SS has stayed an output since; else the SPI is
   *      off, or no longer the master of its bus, the byte never goes and
   *      Send() never returns.
   */
  static void Send(uint8_t data) {
    SPDR = data;
    while (!utl::Bit<uint8_t>::ReadBit(SPSR, SPIF)) {
    }
  }

 private:
  /*
   * Enabled (SPE) and the master (MSTR); DORD, CPOL and CPHA at 0 make it
   * the most significant bit first and mode 0, SPR1 and SPR0 at 0 a quarter of
   * the CPU's clock, which kDoubleSpeed doubles.
   */
  static constexpr uint8_t kMasterInModeZero{
      utl::Bit<uint8_t>::SetBit(utl::Bit<uint8_t>::ToMask(SPE), MSTR)};
  static constexpr uint8_t kDoubleSpeed{utl::Bit<uint8_t>::ToMask(SPI2X)};
};

}  // namespace internal
}  // namespace ledcube

#endif  // defined(__AVR__) || !defined(ARDUINO)

#endif  // LEDCUBE_SRC_LEDCUBE_PLATFORM_AVR_AVRSPI_H_

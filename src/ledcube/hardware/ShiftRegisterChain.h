// Copyright 2017 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief The chain of 74HC595 that shows the cube's layers.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_HARDWARE_SHIFTREGISTERCHAIN_H_
#define LEDCUBE_SRC_LEDCUBE_HARDWARE_SHIFTREGISTERCHAIN_H_

#include <Utl.h>
#include <stdint.h>
#include <utl/bit.h>

#include "Arduino.h"
#include "ledcube/Frame.h"
// For LEDCUBE_USE_SPI, which only #if reads.
#include "ledcube/config.h"  // IWYU pragma: keep
#include "ledcube/hardware/OutputPin.h"
#if LEDCUBE_USE_SPI
#ifdef ARDUINO_ARCH_STM32
#include "ledcube/platform/stm32/Stm32Spi.h"
#else
#include "ledcube/platform/avr/AvrSpi.h"
#endif
#endif

namespace ledcube {

/*! \brief The 74HC595 in the chain: one for the layers, one per row. */
constexpr uint8_t kShiftRegisters{9};
/*! \brief The outputs of a 74HC595. */
constexpr uint8_t kShiftRegisterWidth{8};

namespace internal {

#if LEDCUBE_USE_SPI
// The hardware SPI of the board's controller; in the tests on the host the
// AVR's.
#ifdef ARDUINO_ARCH_STM32
using BoardSpi = Stm32Spi;
#else
using BoardSpi = AvrSpi;
#endif
#endif

/*
 * The chain of nine 74HC595 on three pins: SER of the first, SRCLK and RCLK of
 * every one. A layer is nine bytes, the most significant bit first: the byte
 * of the layers, bit z for the layer z, then the rows y = 0 to 7 of the layer,
 * bit x for the voxel at x; one pulse on RCLK latches them, so that the byte
 * of the layers ends in the 74HC595 farthest from SER. With LEDCUBE_USE_SPI
 * the hardware SPI shifts the bytes out, at SER on MOSI and SRCLK on SCK.
 */
template <uint8_t DataPin, uint8_t ClockPin, uint8_t StoragePin>
class ShiftRegisterChain {
#if LEDCUBE_USE_SPI
  static_assert((DataPin == MOSI) && (ClockPin == SCK),
                "ShiftRegisterChain: with LEDCUBE_USE_SPI, SER is at MOSI and "
                "SRCLK at SCK");
  // The SPI makes MISO an input while it is the master, whatever its
  // direction register says: a write to it would only switch its pull-up.
  static_assert(
      StoragePin != MISO,
      "ShiftRegisterChain: with LEDCUBE_USE_SPI, RCLK is not at MISO");
#endif

 public:
  // Whether `pin` is one of the chain's, which nothing else may take; MISO as
  // well with the SPI.
  static constexpr bool TakesPin(uint8_t pin) {
    return (pin == DataPin) || (pin == ClockPin) || (pin == StoragePin) ||
           (LEDCUBE_USE_SPI && (pin == MISO));
  }

  // Makes the pins outputs, then clears the chain: a write to a pin that is
  // still an input only switches its pull-up.
  static void Begin() {
    StorageOutput::Begin();
#if LEDCUBE_USE_SPI
    BoardSpi::Begin();
#else
    DataOutput::Begin();
    ClockOutput::Begin();
#endif
    Clear();
  }

  // Shifts a 0 into every output and latches it: the cube is dark.
  static void Clear() {
    ShiftZeros();
    Latch();
  }

  /*
   * Darkens the cube at once, by a latch of the zeros that Clear() and Show()
   * leave in the shift registers. Pre: neither ShiftLayer() since.
   *
   * The byte of the layers and the rows latch on the same edge, but the
   * transistor of the layer shown before switches off later: for that while,
   * it would light the rows of the next layer, a faint ghost one layer off.
   * Dark first, so that it switches off before the rows change; the time to
   * shift the layer, about 1000 cycles, or about 200 through the SPI, 12 us,
   * is time enough. At the 12 MHz of an STM32 the bytes alone take 6 us; that
   * this is enough too is still to be seen on the board (roadmap.md U-5). Only
   * a latch of zeros darkens the cube: the board ties OE to ground (roadmap.md
   * D-6), and where a board brings it out, OE high lets go of the gates of the
   * layers rather than switching them off (D-10). One prepared before takes a
   * pulse on RCLK, so that the edge of a brightness below the full lies where
   * its interrupt comes.
   */
  static void Darken() { Latch(); }

  // Shifts the layer `layer` of `frame` into the shift registers, which go on
  // showing what they latched before. Pre: `layer` < kLedsPerSide.
  static void ShiftLayer(Frame const& frame, uint8_t layer) {
    Send(utl::Bit<uint8_t>::ToMask(layer));
    for (uint8_t y{0u}; y < kLedsPerSide; y++) {
      Send(frame.GetVoxelsX(y, layer));
    }
  }

  // Latches what ShiftLayer() shifted in, then shifts in the zeros for
  // Darken().
  static void Show() {
    Latch();
    ShiftZeros();
  }

  // Latches what ShiftLayer() shifted in, and leaves it in the shift
  // registers, for a ShiftLayer() of what comes next.
  static void Latch() {
    StorageOutput::Write(HIGH);
    StorageOutput::Write(LOW);
  }

 private:
  using StorageOutput = OutputPin<StoragePin>;

  // Shifts a 0 into every output, without a latch.
  static void ShiftZeros() {
#if LEDCUBE_USE_SPI
    for (uint8_t i{0u}; i < kShiftRegisters; i++) {
      Send(0u);
    }
#else
    DataOutput::Write(LOW);
    for (uint8_t i{0u}; i < (kShiftRegisters * kShiftRegisterWidth); i++) {
      Clock();
    }
#endif
  }

#if LEDCUBE_USE_SPI
  // At 8 MHz on the Uno, 12 MHz on the Black Pill: a 74HC595 shifts at 25 MHz
  // at 4.5 V.
  static void Send(uint8_t data) { BoardSpi::Send(data); }
#else
  using DataOutput = OutputPin<DataPin>;
  using ClockOutput = OutputPin<ClockPin>;

  static void Send(uint8_t data) {
    // The most significant bit first. Always that bit, the rest moved up after
    // it: a bit by a number that changes takes the AVR a loop of shifts.
    constexpr uint8_t kFirstBit{kShiftRegisterWidth - 1u};
    uint8_t rest{data};
    for (uint8_t sent{0u}; sent < kShiftRegisterWidth; sent++) {
      DataOutput::Write(utl::Bit<uint8_t>::ReadBit(rest, kFirstBit) ? HIGH
                                                                    : LOW);
      Clock();
      rest = utl::Bit<uint8_t>::ShiftUp(rest, 1u);
    }
  }

  static void Clock() {
    ClockOutput::Write(HIGH);
    ClockOutput::Write(LOW);
  }
#endif
};

}  // namespace internal
}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_HARDWARE_SHIFTREGISTERCHAIN_H_

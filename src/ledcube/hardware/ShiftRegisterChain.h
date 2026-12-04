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
#include "ledcube/hardware/OutputPin.h"

namespace ledcube {

/*! \brief The 74HC595 in the chain: one for the layers, one per row. */
constexpr uint8_t kShiftRegisters{9};
/*! \brief The outputs of a 74HC595. */
constexpr uint8_t kShiftRegisterWidth{8};

namespace internal {

// The chain of nine 74HC595 on three pins: SER of the first, SRCLK and RCLK of
// every one. A layer is nine bytes, the most significant bit first: the byte
// of the layers, bit z for the layer z, then the rows y = 0 to 7 of the layer,
// bit x for the voxel at x; one pulse on RCLK latches them, so that the byte
// of the layers ends in the 74HC595 farthest from SER.
template <uint8_t DataPin, uint8_t ClockPin, uint8_t StoragePin>
class ShiftRegisterChain {
 public:
  // Makes the pins outputs, then clears the chain: a write to a pin that is
  // still an input only switches its pull-up.
  static void Begin() {
    DataOutput::Begin();
    ClockOutput::Begin();
    StorageOutput::Begin();
    Clear();
  }

  // Shifts a 0 into every output and latches it: the cube is dark.
  static void Clear() {
    DataOutput::Write(LOW);
    for (uint8_t i{0u}; i < (kShiftRegisters * kShiftRegisterWidth); i++) {
      Clock();
    }
    Latch();
  }

  // Darkens the cube, then shifts out the layer `layer` of `frame` and
  // latches it. Pre: `layer` < kLedsPerSide.
  static void ShowLayer(Frame const& frame, uint8_t layer) {
    /*
     * The byte of the layers and the rows latch on the same edge, but the
     * transistor of the layer shown before switches off later: for that
     * while, it would light the rows of this layer, a faint ghost one layer
     * off. Dark first, so that it switches off before the rows change; the
     * time to shift the layer, about 1000 cycles, is time enough. The board
     * ties OE to ground (ROADMAP D-6), so only a latch of zeros darkens the
     * cube.
     */
    Clear();
    Send(utl::Bit<uint8_t>::ToMask(layer));
    for (uint8_t y{0u}; y < kLedsPerSide; y++) {
      Send(frame.GetVoxelsXFast(y, layer));
    }
    Latch();
  }

 private:
  using DataOutput = OutputPin<DataPin>;
  using ClockOutput = OutputPin<ClockPin>;
  using StorageOutput = OutputPin<StoragePin>;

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

  static void Latch() {
    StorageOutput::Write(HIGH);
    StorageOutput::Write(LOW);
  }
};

}  // namespace internal
}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_HARDWARE_SHIFTREGISTERCHAIN_H_

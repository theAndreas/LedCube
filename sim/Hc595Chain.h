// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*
 * A model of a chain of 74HC595 on the host, fed the writes the mock of the
 * core recorded: for the tests, and for the simulator, which reads what the
 * cube shows from it.
 */

#ifndef LEDCUBE_SIM_HC595CHAIN_H_
#define LEDCUBE_SIM_HC595CHAIN_H_

#include <stddef.h>
#include <stdint.h>
#include <utl/bit.h>

#include <array>
#include <bitset>
#include <utility>
#include <vector>

#include "Arduino.h"
#include "ledcube/hardware/ShiftRegisterChain.h"

namespace ledcube::sim {

using Bytes = std::vector<uint8_t>;

/*
 * A chain of kShiftRegisters 74HC595 on the pins given: on each rising edge of
 * the clock it shifts in the level of the data pin, each register handing its
 * top bit on to the next and the farthest dropping it, and on each rising edge
 * of the storage pin it takes over what its shift registers hold, which they
 * go on holding, as the chip's do. The bytes are in the order of the chain
 * from its far end: the first byte of nine shifted in is the first, its most
 * significant bit the first shifted. The shift registers start at 0, as Begin()
 * leaves them.
 */
template <uint8_t DataPin, uint8_t ClockPin, uint8_t StoragePin>
class Hc595Chain {
 public:
  Hc595Chain() = default;

  // A chain fed `writes`, as a test reads it at once.
  explicit Hc595Chain(std::vector<PinWrite> const& writes) {
    for (PinWrite const& write : writes) {
      Apply(write);
    }
  }

  // What the chain took over, each latch in order.
  [[nodiscard]] std::vector<Bytes> const& latched() const { return latched_; }

  // Hands over what the chain took over, and forgets it, as the simulator
  // reads it while the cube runs.
  [[nodiscard]] std::vector<Bytes> TakeLatched() {
    return std::exchange(latched_, std::vector<Bytes>{});
  }

  /*
   * Takes the writes in the order the mock recorded them. A write to a pin
   * that is not an output switches its pull-up on the AVR and drives no edge,
   * so the chain ignores it.
   */
  void Apply(PinWrite write) {
    if (write.mode != OUTPUT) {
      return;
    }
    bool const rising{(write.level == HIGH) && (levels_[write.pin] == LOW)};
    levels_[write.pin] = write.level;
    if (rising && (write.pin == ClockPin)) {
      shifted_ <<= 1u;
      shifted_[0] = levels_[DataPin] == HIGH;
    }
    if (rising && (write.pin == StoragePin)) {
      latched_.push_back(Shifted());
    }
  }

 private:
  static constexpr uint8_t kTopBit{kShiftRegisterWidth - 1u};
  static constexpr size_t kOutputs{size_t{kShiftRegisters} *
                                   kShiftRegisterWidth};
  // One for each number a pin can have.
  static constexpr size_t kPins{256u};

  // What the shift registers hold, a byte each, the farthest first.
  [[nodiscard]] Bytes Shifted() const {
    // Parentheses: braces would make a vector of the two values (T-3).
    Bytes bytes(kShiftRegisters, 0u);
    for (size_t i{0u}; i < kOutputs; i++) {
      uint8_t& byte{bytes[i / kShiftRegisterWidth]};
      auto const bit{static_cast<uint8_t>(kTopBit - (i % kShiftRegisterWidth))};
      byte =
          utl::Bit<uint8_t>::WriteBit(byte, bit, shifted_[(kOutputs - 1u) - i]);
    }
    return bytes;
  }

  // The level written last to each pin. Read at every write of a refresh, so
  // an array rather than a map.
  std::array<uint8_t, kPins> levels_{};
  // The outputs of the shift registers, the one next to SER first.
  std::bitset<kOutputs> shifted_;
  std::vector<Bytes> latched_;
};

}  // namespace ledcube::sim

#endif  // LEDCUBE_SIM_HC595CHAIN_H_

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

#include <map>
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
      ShiftIn(levels_[DataPin]);
    }
    if (rising && (write.pin == StoragePin)) {
      latched_.push_back(shifted_);
    }
  }

 private:
  static constexpr uint8_t kTopBit{kShiftRegisterWidth - 1u};

  // Each register takes the top bit of the one nearer SER, the nearest the
  // level of SER.
  void ShiftIn(uint8_t level) {
    for (size_t i{0}; i < shifted_.size(); ++i) {
      bool const last{(i + 1u) == shifted_.size()};
      bool const carried{
          last ? (level == HIGH)
               : utl::Bit<uint8_t>::ReadBit(shifted_[i + 1u], kTopBit)};
      uint8_t const moved{utl::Bit<uint8_t>::ShiftUp(shifted_[i], 1u)};
      shifted_[i] = utl::Bit<uint8_t>::WriteBit(moved, 0u, carried);
    }
  }

  std::map<uint8_t, uint8_t> levels_;
  // The parentheses inside, as braces would make a vector of the two values.
  Bytes shifted_{Bytes(kShiftRegisters, 0u)};
  std::vector<Bytes> latched_;
};

}  // namespace ledcube::sim

#endif  // LEDCUBE_SIM_HC595CHAIN_H_

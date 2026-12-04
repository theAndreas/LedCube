// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// A model of a chain of 74HC595 on the host, fed the writes the mock of the
// core recorded: for the tests, and for the simulator, which reads what the
// cube shows from it.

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

// A chain of 74HC595 on the pins given: on each rising edge of the clock it
// shifts in the level of the data pin, and on each rising edge of the storage
// pin it takes over the bytes shifted in since the edge before. Each byte is
// assembled from its most significant bit, in the order the bytes were shifted
// in. A write to a pin that is not an output switches its pull-up on the AVR
// and drives no edge, so the chain ignores it.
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

  // Applies one write to a pin, in the order the mock recorded it.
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
      shifted_.clear();
      bit_count_ = 0;
    }
  }

 private:
  void ShiftIn(uint8_t level) {
    if ((bit_count_ % kShiftRegisterWidth) == 0) {
      shifted_.push_back(0);
    }
    uint8_t const moved{utl::Bit<uint8_t>::ShiftUp(shifted_.back(), 1u)};
    shifted_.back() = utl::Bit<uint8_t>::WriteBit(moved, 0u, level == HIGH);
    ++bit_count_;
  }

  std::map<uint8_t, uint8_t> levels_;
  Bytes shifted_;
  size_t bit_count_{0};
  std::vector<Bytes> latched_;
};

}  // namespace ledcube::sim

#endif  // LEDCUBE_SIM_HC595CHAIN_H_

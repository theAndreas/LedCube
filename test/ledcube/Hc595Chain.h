// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// A model of a chain of 74HC595 for the tests on the host, fed the writes the
// mock of the core recorded.

#ifndef LEDCUBE_TEST_LEDCUBE_HC595CHAIN_H_
#define LEDCUBE_TEST_LEDCUBE_HC595CHAIN_H_

#include <stddef.h>
#include <stdint.h>
#include <utl/bit.h>

#include <map>
#include <vector>

#include "Arduino.h"

namespace ledcube {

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
  explicit Hc595Chain(std::vector<PinWrite> const& writes) {
    for (PinWrite const& write : writes) {
      Apply(write);
    }
  }

  [[nodiscard]] std::vector<Bytes> const& latched() const { return latched_; }

 private:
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

  void ShiftIn(uint8_t level) {
    if ((bit_count_ % 8) == 0) {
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

}  // namespace ledcube

#endif  // LEDCUBE_TEST_LEDCUBE_HC595CHAIN_H_

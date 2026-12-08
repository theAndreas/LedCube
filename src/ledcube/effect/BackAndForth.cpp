// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/BackAndForth.h"

#include <stdint.h>

namespace ledcube {
namespace internal {

bool BackAndForth::Step() {
  bool round_over{false};
  if (rising_) {
    position_ = static_cast<uint8_t>(position_ + 1u);
    rising_ = position_ != last_;
  } else {
    position_ = static_cast<uint8_t>(position_ - 1u);
    round_over = position_ == 0u;
    rising_ = round_over;
  }
  return round_over;
}

}  // namespace internal
}  // namespace ledcube

// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief BackAndForth, a position that goes from 0 up to a last and back.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_BACKANDFORTH_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_BACKANDFORTH_H_

#include <stdint.h>

namespace ledcube {
namespace internal {

// A position that goes from 0 up to `last` and back to 0, a step at a time,
// and on again: what the effects that bounce or pulse share. 3 bytes.
class BackAndForth {
 public:
  // Starts at 0, going up. Pre: `last` is 1 or more.
  explicit constexpr BackAndForth(uint8_t last) : last_{last} {}

  uint8_t position() const { return position_; }

  // Moves a step on, turning back at `last`; returns true at the step that
  // brings it back to 0, which ends a round.
  bool Step();

 private:
  uint8_t last_;
  uint8_t position_{0u};
  bool rising_{true};
};

}  // namespace internal
}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_BACKANDFORTH_H_

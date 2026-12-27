// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/math/square_root.h"

#include <stdint.h>

namespace ledcube {
namespace internal {

uint8_t SquareRoot(uint_fast16_t value) {
  // The squares lie the odd numbers apart: 1, 3, 5 and so on.
  uint_fast16_t left{value};
  uint_fast16_t odd{1u};
  uint8_t root{0u};
  while (left >= odd) {
    left -= odd;
    odd += 2u;
    root++;
  }
  return root;
}

}  // namespace internal
}  // namespace ledcube

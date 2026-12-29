// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/math/turn.h"

#include <stdint.h>

#include "ledcube/math/sine.h"

namespace ledcube {
namespace internal {

PlanePoint Turned(PlanePoint point, uint8_t angle) {
  int8_t const sine{Sine(angle)};
  int8_t const cosine{Cosine(angle)};
  auto const u{static_cast<int16_t>(((point.u * cosine) - (point.v * sine)) /
                                    kWavePeak)};
  auto const v{static_cast<int16_t>(((point.u * sine) + (point.v * cosine)) /
                                    kWavePeak)};
  return PlanePoint{u, v};
}

}  // namespace internal
}  // namespace ledcube

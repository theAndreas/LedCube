// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/text/ring.h"

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/text/glyph.h"

namespace ledcube {
namespace internal {
namespace {

constexpr uint8_t kFront{0u};
constexpr uint8_t kBack{kLastCoordinate};
constexpr uint8_t kLeft{0u};
constexpr uint8_t kRight{kLastCoordinate};

/*
 * Where each side of the ring starts on the track. The front takes its 8
 * columns; each side after it starts past the corner it shares with the
 * side before, so takes 7, and the right 6, as both its corners are taken.
 */
constexpr uint8_t kLeftStart{kLedsPerSide};
constexpr uint8_t kBackStart{kLeftStart + kLastCoordinate};
constexpr uint8_t kRightStart{kBackStart + kLastCoordinate};
static_assert((kRightStart + (kLastCoordinate - 1u)) == kRingLength,
              "the sides of the ring take its columns");

}  // namespace

ColumnAt ColumnOnRing(uint8_t index) {
  ColumnAt at{};
  if (index < kLeftStart) {
    at = {kFront, static_cast<uint8_t>(kLastCoordinate - index)};
  } else if (index < kBackStart) {
    at = {static_cast<uint8_t>(index - kLastCoordinate), kLeft};
  } else if (index < kRightStart) {
    at = {kBack, static_cast<uint8_t>((index + 1u) - kBackStart)};
  } else {
    at = {static_cast<uint8_t>(kRingLength - index), kRight};
  }
  return at;
}

}  // namespace internal
}  // namespace ledcube

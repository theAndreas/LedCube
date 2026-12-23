// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Bubbles.h"

#include <Utl.h>
#include <stdint.h>
#include <utl/limits.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/random.h"

namespace ledcube {
namespace {

using Settings = internal::BubblesSettings;

// The places of a bubble's corner along x and y, 0 to 6, as the bubble is 2
// voxels wide.
constexpr uint8_t kPlaces{kLedsPerSide - 1u};
constexpr uint8_t kLastPlace{kPlaces - 1u};
constexpr uint32_t kCorners{uint32_t{kPlaces} * kPlaces};

/*
 * The layer a bubble waits at once anew, below the one where its upper half
 * shows; it waits up to kWaits - 1 steps more, at most so many that its layer
 * stays within an int8_t.
 */
constexpr int8_t kHidden{-2};
constexpr uint32_t kMostWaits{kHidden - utl::numeric_limits<int8_t>::Min() + 1};
static_assert(Settings::kWaits <= kMostWaits,
              "the layer a bubble waits at within an int8_t");

// A bubble is out once its lower half has risen past the top layer.
constexpr int8_t kOut{kLedsPerSide};

// The four ways a bubble wobbles.
constexpr uint32_t kWays{4u};

uint8_t XOf(uint8_t corner) {
  return static_cast<uint8_t>(corner % kLedsPerSide);
}

uint8_t YOf(uint8_t corner) {
  return static_cast<uint8_t>(corner / kLedsPerSide);
}

// The corner `corner` moves to by `wobble`, or `corner` where the bubble
// would leave the cube.
uint8_t WobbledCorner(uint8_t corner, internal::Wobble wobble) {
  uint_fast8_t const x{XOf(corner)};
  uint_fast8_t const y{YOf(corner)};
  uint8_t wobbled{corner};
  if ((wobble == internal::Wobble::kPlusX) && (x < kLastPlace)) {
    wobbled = static_cast<uint8_t>(corner + 1u);
  } else if ((wobble == internal::Wobble::kMinusX) && (x > 0u)) {
    wobbled = static_cast<uint8_t>(corner - 1u);
  } else if ((wobble == internal::Wobble::kPlusY) && (y < kLastPlace)) {
    wobbled = static_cast<uint8_t>(corner + kLedsPerSide);
  } else if ((wobble == internal::Wobble::kMinusY) && (y > 0u)) {
    wobbled = static_cast<uint8_t>(corner - kLedsPerSide);
  } else {
    // No wobble, or one into a wall: it rises straight.
  }
  return wobbled;
}

// Whether `layer` is one of the cube's.
bool IsInTheCube(int_fast8_t layer) {
  return (layer >= 0) && (layer < static_cast<int_fast8_t>(kLedsPerSide));
}

// Lights the 2 x 2 voxels of the lower half of `bubble`, or of its upper half
// where `upper`, where that half lies in a layer of the cube.
void DrawHalf(internal::Bubble bubble, bool upper, Frame& frame) {
  auto const layer{static_cast<int_fast8_t>(bubble.layer + (upper ? 1 : 0))};
  if (IsInTheCube(layer)) {
    uint8_t const x{XOf(bubble.corner)};
    uint8_t const y{YOf(bubble.corner)};
    auto const z{static_cast<uint8_t>(layer)};
    auto const x_beside{static_cast<uint8_t>(x + 1u)};
    auto const y_beside{static_cast<uint8_t>(y + 1u)};
    frame.SetVoxel(x, y, z);
    frame.SetVoxel(x_beside, y, z);
    frame.SetVoxel(x, y_beside, z);
    frame.SetVoxel(x_beside, y_beside, z);
  }
}

}  // namespace

namespace internal {

Bubble NewBubble() {
  auto const place{static_cast<uint8_t>(EffectRandom().Below(kCorners))};
  auto const x{static_cast<uint8_t>(place % kPlaces)};
  auto const y{static_cast<uint8_t>(place / kPlaces)};
  auto const waits{static_cast<int8_t>(EffectRandom().Below(Settings::kWaits))};
  auto const corner{static_cast<uint8_t>(x + (kLedsPerSide * y))};
  return Bubble{corner, static_cast<int8_t>(kHidden - waits)};
}

Wobble WobbleOfChance() {
  Wobble wobble{Wobble::kNone};
  if (EffectRandom().Below(Settings::kWobblesOneIn) == 0u) {
    auto const way{static_cast<uint8_t>(EffectRandom().Below(kWays))};
    wobble = static_cast<Wobble>(way + 1u);
  }
  return wobble;
}

Bubble Risen(Bubble bubble, Wobble wobble) {
  auto const layer{static_cast<int8_t>(bubble.layer + 1)};
  if (layer == kOut) {
    return NewBubble();
  }
  return Bubble{WobbledCorner(bubble.corner, wobble), layer};
}

void DrawBubble(Bubble bubble, Frame& frame) {
  DrawHalf(bubble, false, frame);
  DrawHalf(bubble, true, frame);
}

}  // namespace internal

Bubbles::Bubbles(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void Bubbles::Step() {
  for (internal::Bubble& bubble : bubbles_) {
    if (started_) {
      bubble = internal::Risen(bubble, internal::WobbleOfChance());
    } else {
      bubble = internal::NewBubble();
    }
  }
  started_ = true;
}

void Bubbles::Draw(Frame& frame) const {
  frame.ClearVoxels();
  if (started_) {
    for (internal::Bubble const& bubble : bubbles_) {
      internal::DrawBubble(bubble, frame);
    }
  }
}

}  // namespace ledcube

// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Butterfly.h"

#include <Utl.h>
#include <avr/pgmspace.h>
#include <stdint.h>
#include <utl/array.h>
#include <utl/flash_span.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/motion.h"
#include "ledcube/effect/random.h"
#include "ledcube/effect/way.h"
#include "ledcube/graphics/point.h"

namespace ledcube {
namespace {

using Settings = internal::ButterflySettings;

constexpr utl::array<Voxel, internal::kFlowers> kSeats PROGMEM{
    {internal::SeatOnTheFirst(), {5u, 3u, 3u}, {2u, 6u, 2u}}};

// A wing in cross-section: its two voxels, from the body aside and up.
struct WingPart {
  uint8_t aside;
  uint8_t up;
};
constexpr uint8_t kWingParts{2u};
using Wing = utl::array<WingPart, kWingParts>;
constexpr utl::array<Wing, internal::kWingPoses> kWings PROGMEM{
    {{{{1u, 1u}, {1u, 2u}}},
     {{{1u, 1u}, {2u, 2u}}},
     {{{1u, 0u}, {2u, 0u}}},
     {{{1u, 1u}, {2u, 2u}}}}};

constexpr uint8_t kBodyLength{2u};

// The places it flies to in the air: over the blossoms, and as far from the
// walls and the top as its wings need.
constexpr uint8_t kWingspan{2u};
constexpr uint8_t kPlacesAlongX{kLedsPerSide - (2u * kWingspan)};
constexpr uint8_t kPlacesAlongY{kLedsPerSide - (kBodyLength - 1u)};
constexpr uint8_t kLowestInTheAir{4u};
constexpr uint8_t kLayersInTheAir{2u};
static_assert((kLowestInTheAir + kLayersInTheAir - 1u + kWingspan) ==
                  kLastCoordinate,
              "raised wings reach the top layer, and no further");

Voxel PlaceInTheAir() {
  uint8_t const x{internal::DrawnBelow(kPlacesAlongX)};
  uint8_t const y{internal::DrawnBelow(kPlacesAlongY)};
  uint8_t const z{internal::DrawnBelow(kLayersInTheAir)};
  return Voxel{static_cast<uint8_t>(kWingspan + x), y,
               static_cast<uint8_t>(kLowestInTheAir + z)};
}

// A stem, and on it a blossom of five voxels, a cross.
void DrawFlower(Frame& frame, Voxel seat) {
  constexpr uint8_t kSides{4u};
  auto const head{static_cast<uint8_t>(seat.z - 1u)};
  Voxel const middle{seat.x, seat.y, head};
  for (uint_fast8_t z{0u}; z <= head; z++) {
    frame.SetVoxel(seat.x, seat.y, static_cast<uint8_t>(z));
  }
  for (uint_fast8_t way{0u}; way < kSides; way++) {
    Voxel const petal{internal::NextOn(static_cast<uint8_t>(way), middle)};
    frame.SetVoxel(petal.x, petal.y, petal.z);
  }
}

}  // namespace

namespace internal {

Voxel SeatOn(uint8_t flower) { return utl::flash_span<Voxel>{kSeats}[flower]; }

void DrawButterfly(Frame& frame, Voxel tail, uint8_t pose) {
  Wing const wing{utl::flash_span<Wing>{kWings}[pose]};
  for (uint_fast8_t i{0u}; i < kBodyLength; i++) {
    auto const y{static_cast<uint8_t>(tail.y + i)};
    frame.SetVoxel(tail.x, y, tail.z);
    for (WingPart const part : wing) {
      auto const z{static_cast<uint8_t>(tail.z + part.up)};
      frame.SetVoxel(static_cast<uint8_t>(tail.x - part.aside), y, z);
      frame.SetVoxel(static_cast<uint8_t>(tail.x + part.aside), y, z);
    }
  }
}

}  // namespace internal

Butterfly::Butterfly(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void Butterfly::Step() {
  if (sitting_ > 0u) {
    sitting_--;
    if ((sitting_ % Settings::kStepsPerSlowBeat) == 0u) {
      pose_ = static_cast<uint8_t>((pose_ + 1u) % internal::kWingPoses);
    }
    if (sitting_ == 0u) {
      in_the_air_ = Settings::kPlacesInTheAir;
      target_ = PlaceInTheAir();
    }
    return;
  }
  pose_ = static_cast<uint8_t>((pose_ + 1u) % internal::kWingPoses);
  hovered_++;
  if (hovered_ < Settings::kStepsPerVoxel) {
    return;
  }
  hovered_ = 0u;
  tail_ = Voxel{internal::Nearer(tail_.x, target_.x),
                internal::Nearer(tail_.y, target_.y),
                internal::Nearer(tail_.z, target_.z)};
  if (internal::IsSame(tail_, target_)) {
    Arrive();
  }
}

// In the air, sets out for the next place, or, after the last, for one of the
// other flowers; on a flower, sits down.
void Butterfly::Arrive() {
  if (in_the_air_ == 0u) {
    sitting_ = Settings::kSittingSteps;
    return;
  }
  in_the_air_--;
  if (in_the_air_ > 0u) {
    target_ = PlaceInTheAir();
    return;
  }
  uint8_t const further{internal::DrawnBelow(internal::kFlowers - 1u)};
  flower_ = static_cast<uint8_t>((flower_ + 1u + further) % internal::kFlowers);
  target_ = internal::SeatOn(flower_);
}

void Butterfly::Draw(Frame& frame) const {
  frame.ClearVoxels();
  for (uint_fast8_t flower{0u}; flower < internal::kFlowers; flower++) {
    DrawFlower(frame, internal::SeatOn(static_cast<uint8_t>(flower)));
  }
  internal::DrawButterfly(frame, tail_, pose_);
}

}  // namespace ledcube

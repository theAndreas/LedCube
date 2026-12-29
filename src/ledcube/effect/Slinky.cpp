// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Slinky.h"

#include <Utl.h>
#include <stdint.h>
#include <utl/attributes.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/progress.h"
#include "ledcube/graphics/draw.h"
#include "ledcube/math/sine.h"

namespace ledcube {
namespace {

using Settings = internal::SlinkySettings;

constexpr uint8_t kRings{6u};
constexpr uint8_t kFlight{Settings::kFlightSteps};
constexpr uint8_t kHop{((kRings - 1u) * Settings::kStepsBetweenRings) +
                       kFlight + Settings::kRestSteps};

// Four stairs a round, each a quarter of the floor and 2 voxels lower than the
// one before, so that a round is as high as the cube.
constexpr uint8_t kQuarters{4u};
constexpr uint8_t kSide{kLedsPerSide / 2u};
constexpr uint8_t kDrop{kLedsPerSide / kQuarters};
// The layer of the stair the spring leaves.
constexpr uint8_t kStair{2u};

// Heights are in eighths of a voxel: the first ring of a pile lies on the
// stair, and each other half a voxel above the one below.
constexpr uint8_t kParts{8u};
constexpr uint8_t kDropInParts{kDrop * kParts};
constexpr uint8_t kGround{(kStair + 1u) * kParts};
constexpr uint8_t kBetweenRings{kParts / 2u};
constexpr uint8_t kArch{20u};

// The corner of `quarter`, counterclockwise from that at 0, 0.
Voxel CornerOf(uint8_t quarter) {
  uint8_t const at{static_cast<uint8_t>(quarter % kQuarters)};
  bool const is_far_x{(at == 1u) || (at == 2u)};
  bool const is_far_y{at >= 2u};
  return Voxel{is_far_x ? kSide : uint8_t{0u}, is_far_y ? kSide : uint8_t{0u},
               0u};
}

// The coordinate `flown` steps on the way between `from` and `to`.
uint8_t Between(uint8_t from, uint8_t to, uint8_t flown) {
  auto const left{static_cast<uint8_t>(kFlight - flown)};
  auto const sum{static_cast<uint16_t>((from * left) + (to * flown))};
  return static_cast<uint8_t>((sum + (kFlight / 2u)) / kFlight);
}

// Lights the ring of the spring, 4 x 4 voxels wide, from `corner` on.
void DrawRing(Frame& frame, Voxel corner) {
  Voxel const opposite{static_cast<uint8_t>(corner.x + (kSide - 1u)),
                       static_cast<uint8_t>(corner.y + (kSide - 1u)), corner.z};
  // Cannot fail: each ring lies within the cube.
  utl::Discard(DrawBox(frame, corner, opposite, BoxStyle::kEdges));
}

// Lights the stair in the quarter from `corner` on: its middle, 2 x 2 voxels,
// which the spring stands about.
void DrawStair(Frame& frame, Voxel corner) {
  Voxel const from{static_cast<uint8_t>(corner.x + 1u),
                   static_cast<uint8_t>(corner.y + 1u), corner.z};
  Voxel const to{static_cast<uint8_t>(from.x + 1u),
                 static_cast<uint8_t>(from.y + 1u), corner.z};
  // Cannot fail: each stair lies within the cube.
  utl::Discard(DrawBox(frame, from, to, BoxStyle::kFilled));
}

}  // namespace

Slinky::Slinky(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void Slinky::Step() {
  step_++;
  if (step_ == kHop) {
    step_ = 0u;
    quarter_ = static_cast<uint8_t>((quarter_ + 1u) % kQuarters);
  }
}

void Slinky::Draw(Frame& frame) const {
  frame.ClearVoxels();
  // How far the stair has risen on this hop.
  auto const risen{static_cast<uint8_t>((step_ * kDropInParts) / kHop)};
  for (uint8_t i{0u}; i < kQuarters; i++) {
    // Below the floor a stair is the one a round above.
    auto const below{static_cast<uint8_t>(i * kDrop)};
    Voxel corner{CornerOf(static_cast<uint8_t>(quarter_ + i))};
    corner.z = static_cast<uint8_t>(
        ((kLedsPerSide + kStair + (risen / kParts)) - below) % kLedsPerSide);
    DrawStair(frame, corner);
  }
  Voxel const start{CornerOf(quarter_)};
  Voxel const end{CornerOf(static_cast<uint8_t>(quarter_ + 1u))};
  for (uint8_t ring{0u}; ring < kRings; ring++) {
    auto const leaves{
        static_cast<uint8_t>(ring * Settings::kStepsBetweenRings)};
    uint8_t const flown{
        internal::StepsInto(step_, internal::Movement{leaves, kFlight})};
    // The highest ring leaves first, and lies lowest on the next stair.
    auto const from{static_cast<uint8_t>(
        kGround + (((kRings - 1u) - ring) * kBetweenRings))};
    auto const to{static_cast<uint8_t>((kGround - kDropInParts) +
                                       (ring * kBetweenRings))};
    int8_t const wave{
        Sine(static_cast<uint8_t>((flown * kHalfTurn) / kFlight))};
    auto const arch{static_cast<uint8_t>((wave * kArch) / internal::kWavePeak)};
    auto const height{
        static_cast<uint8_t>(Between(from, to, flown) + arch + risen)};
    DrawRing(frame, Voxel{Between(start.x, end.x, flown),
                          Between(start.y, end.y, flown),
                          static_cast<uint8_t>(height / kParts)});
  }
}

}  // namespace ledcube

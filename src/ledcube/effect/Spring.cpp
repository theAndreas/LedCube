// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Spring.h"

#include <stdint.h>
#include <utl/limits.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/circle.h"
#include "ledcube/math/sine.h"

namespace ledcube {
namespace {

using Settings = internal::SpringSettings;

constexpr uint8_t kSwing{Settings::kSwingSteps};
constexpr uint8_t kSqueeze{Settings::kSqueezeSteps};
constexpr uint16_t kStepsPerRound{kSwing + kSqueeze};
static_assert(kStepsPerRound <= utl::numeric_limits<uint8_t>::Max(),
              "a round whose steps fit their counter");

// Heights are in eighths of a voxel: that of the top at rest, and how far it is
// squeezed below it.
constexpr int16_t kParts{8};
constexpr int16_t kRest{36};
constexpr int16_t kReach{18};
static_assert((kRest + kReach + (kParts / 2)) < (kLedsPerSide * kParts),
              "a spring within the cube");

// The wire is drawn as points near enough to leave no gap.
constexpr uint8_t kTurns{3u};
constexpr uint8_t kPointsPerTurn{32u};
constexpr uint8_t kPoints{kTurns * kPointsPerTurn};
constexpr uint8_t kAnglePerPoint{(2u * kHalfTurn) / kPointsPerTurn};

// How high the top is at `step`: squeezed at the first, at rest once it has
// swung out, and squeezed again at the end.
int16_t TopAt(uint8_t step) {
  if (step >= kSwing) {
    auto const squeezed{static_cast<int16_t>((step - kSwing) * kReach)};
    return static_cast<int16_t>(kRest - (squeezed / kSqueeze));
  }
  auto const left{static_cast<int16_t>(((kSwing - step) * kReach) / kSwing)};
  int8_t const wave{
      Cosine(static_cast<uint8_t>(step * Settings::kAnglePerStep))};
  return static_cast<int16_t>(kRest - ((left * wave) / internal::kWavePeak));
}

}  // namespace

Spring::Spring(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void Spring::Step() {
  step_++;
  if (step_ == kStepsPerRound) {
    step_ = 0u;
  }
}

void Spring::Draw(Frame& frame) const {
  frame.ClearVoxels();
  int16_t const top{TopAt(step_)};
  for (uint_fast8_t i{0u}; i <= kPoints; i++) {
    auto const height{static_cast<int16_t>((top * i) / kPoints)};
    auto const z{static_cast<uint8_t>((height + (kParts / 2)) / kParts)};
    auto const angle{static_cast<uint8_t>(i * kAnglePerPoint)};
    Voxel const voxel{internal::OnTheCircle(angle, z)};
    frame.SetVoxel(voxel.x, voxel.y, voxel.z);
  }
}

}  // namespace ledcube

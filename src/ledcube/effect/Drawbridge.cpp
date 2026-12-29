// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Drawbridge.h"

#include <Utl.h>
#include <stdint.h>
#include <utl/attributes.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/progress.h"
#include "ledcube/graphics/draw.h"
#include "ledcube/math/sine.h"

namespace ledcube {
namespace {

using Settings = internal::DrawbridgeSettings;

using internal::Movement;
using internal::StepsInto;

constexpr Movement kLower{Settings::kUpSteps, Settings::kMoveSteps};
constexpr Movement kCross{kLower.start + kLower.steps, Settings::kCrossSteps};
constexpr Movement kRaise{kCross.start + kCross.steps + Settings::kDownSteps,
                          Settings::kMoveSteps};

// The two towers of the gate stand at the end of the cube at x 0, 2 voxels wide
// each way, on both sides of the way through.
constexpr uint8_t kTowerEnd{1u};
constexpr uint8_t kTowerTop{6u};
constexpr uint8_t kWayStart{kTowerEnd + 1u};
constexpr uint8_t kWayEnd{kLastCoordinate - kWayStart};

// The way through lies in this layer, and the bridge goes on from it, this long
// beyond its hinge; the bank it reaches is as high as the layer below.
constexpr uint8_t kWay{2u};
constexpr uint8_t kHinge{kTowerEnd + 1u};
constexpr uint8_t kLength{kLastCoordinate - kHinge};

constexpr uint8_t kWave{4u};
static_assert((Settings::kStepsPerRound % (kWave * Settings::kDriftSteps)) ==
                  0u,
              "a water that is back where it was after a round");

// The rows the rider rides in.
constexpr uint8_t kMiddle{3u};
constexpr uint8_t kMiddleNext{4u};

// The length of the bridge along an axis, rounded. Pre: `wave` is not below 0.
uint8_t LengthAlong(int8_t wave) {
  return static_cast<uint8_t>(((kLength * wave) + (internal::kWavePeak / 2)) /
                              internal::kWavePeak);
}

// Where the end of the bridge is at `step`, on its side at y 0.
Voxel EndAt(uint8_t step) {
  auto const up{
      static_cast<uint8_t>((Settings::kMoveSteps - StepsInto(step, kLower)) +
                           StepsInto(step, kRaise))};
  auto const angle{
      static_cast<uint8_t>((up * kQuarterTurn) / Settings::kMoveSteps)};
  return Voxel{static_cast<uint8_t>(kHinge + LengthAlong(Cosine(angle))), 0u,
               static_cast<uint8_t>(kWay + LengthAlong(Sine(angle)))};
}

void DrawCastle(Frame& frame) {
  // Cannot fail: the castle and the bank lie within the cube.
  utl::Discard(DrawBox(frame, Voxel{0u, 0u, 0u},
                       Voxel{kTowerEnd, kTowerEnd, kTowerTop},
                       BoxStyle::kFilled));
  utl::Discard(DrawBox(frame, Voxel{0u, kWayEnd + 1u, 0u},
                       Voxel{kTowerEnd, kLastCoordinate, kTowerTop},
                       BoxStyle::kFilled));
  utl::Discard(DrawBox(frame, Voxel{0u, kWayStart, kWay},
                       Voxel{kTowerEnd, kWayEnd, kWay}, BoxStyle::kFilled));
  utl::Discard(DrawBox(frame, Voxel{kLastCoordinate, 0u, 0u},
                       Voxel{kLastCoordinate, kLastCoordinate, kWay - 1u},
                       BoxStyle::kFilled));
}

void DrawMoat(Frame& frame, uint8_t step) {
  auto const drift{static_cast<uint8_t>(step / Settings::kDriftSteps)};
  for (uint8_t y{0u}; y < kLedsPerSide; y++) {
    bool const is_wave{((y + drift) % kWave) != 0u};
    for (uint8_t x{kHinge}; x < kLastCoordinate; x++) {
      // Each other row of the water is a crest.
      frame.WriteVoxel(x, y, 0u, is_wave && ((x % 2u) != 0u));
    }
  }
}

void DrawBridge(Frame& frame, Voxel end) {
  for (uint8_t y{kWayStart}; y <= kWayEnd; y++) {
    // Cannot fail: the bridge lies within the cube.
    utl::Discard(
        DrawLine(frame, Voxel{kHinge, y, kWay}, Voxel{end.x, y, end.z}));
  }
  for (uint8_t const y : {kWayStart, kWayEnd}) {
    // A chain, from the top of the tower to the end of the bridge.
    utl::Discard(DrawLine(frame, Voxel{kTowerEnd, y, kLastCoordinate},
                          Voxel{end.x, y, end.z}));
  }
}

// Draws the rider, a voxel ahead of the back of the horse, `gone` voxels on the
// way from beyond the bank through the gate.
void DrawRider(Frame& frame, uint8_t gone) {
  for (uint8_t const y : {kMiddle, kMiddleNext}) {
    auto const x{static_cast<uint8_t>(kLedsPerSide - gone)};
    if (internal::IsInside(Voxel{x, y, 0u})) {
      frame.SetVoxel(x, y, kWay + 1u);
      frame.SetVoxel(x, y, kWay + 2u);
    }
    auto const back{static_cast<uint8_t>(x + 1u)};
    if (internal::IsInside(Voxel{back, y, 0u})) {
      frame.SetVoxel(back, y, kWay + 1u);
    }
  }
}

}  // namespace

Drawbridge::Drawbridge(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void Drawbridge::Step() { step_++; }

void Drawbridge::Draw(Frame& frame) const {
  frame.ClearVoxels();
  DrawCastle(frame);
  DrawMoat(frame, step_);
  DrawBridge(frame, EndAt(step_));
  // Once more than the cube is long, so that the rider is gone at the end.
  uint8_t const ridden{StepsInto(step_, kCross)};
  DrawRider(frame, static_cast<uint8_t>((ridden * (kLedsPerSide + 2u)) /
                                        kCross.steps));
}

}  // namespace ledcube

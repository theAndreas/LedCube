// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/SpinningTop.h"

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/math/sine.h"

namespace ledcube {
namespace {

using internal::kTopFalls;
using internal::kTopLies;
using internal::kTopRises;
using internal::kTopSteps;
using internal::kTopWobbles;
using internal::kWavePeak;
using Settings = internal::SpinningTopSettings;

// The top, in 16ths of a voxel: a stem from the tip up, a rim about its middle,
// and a smaller ring below it, as of a cone.
constexpr int16_t kPartsPerVoxel{16};
constexpr uint8_t kStemVoxels{7u};
constexpr uint8_t kRimHeight{3 * kPartsPerVoxel};
constexpr uint8_t kRimRadius{44};
constexpr uint8_t kConeHeight{2 * kPartsPerVoxel};
constexpr uint8_t kConeRadius{22};
// The point of the stem that stays over the middle as the top leans: about its
// center of mass.
constexpr uint8_t kHeightOfRest{24};

// A ring is drawn by its points, and the rim has two gaps among them.
constexpr uint8_t kPointsPerRing{32u};
constexpr uint8_t kAngleBetweenPoints{8u};
constexpr uint8_t kPointsPerArc{16u};
constexpr uint8_t kLitPerArc{11u};

// The tilt, in 256ths of a turn, once the top has fallen over: there its rim is
// on the ground as its tip is.
constexpr uint8_t kFallenTilt{32u};
static_assert(Settings::kMostWobble <= kFallenTilt,
              "a wobble that leaves a way to fall");
static_assert(kRimRadius <= kRimHeight,
              "a rim that is not below the ground at an eighth of a turn");

// How far the top leans, and to which side.
struct Pose {
  uint8_t tilt;
  uint8_t side;
};

// A point of the top: how far from the stem, at which angle about it, and how
// high above the tip.
struct TopPoint {
  uint8_t radius;
  uint8_t angle;
  uint8_t height;
};

// A place in a plane, along two axes across each other.
struct PlanePoint {
  int16_t u;
  int16_t v;
};

// `point` turned about 0 by `angle`, from u toward v. Pre: u and v are at most
// 128 either way, so that the sums fit into 16 bits.
PlanePoint Turned(PlanePoint point, uint8_t angle) {
  int8_t const sine{Sine(angle)};
  int8_t const cosine{Cosine(angle)};
  auto const u{static_cast<int16_t>(((point.u * cosine) - (point.v * sine)) /
                                    kWavePeak)};
  auto const v{static_cast<int16_t>(((point.u * sine) + (point.v * cosine)) /
                                    kWavePeak)};
  return PlanePoint{u, v};
}

void DrawPoint(Frame& frame, Pose pose, TopPoint point) {
  // Seen from above, u to the side it leans to; then from that side, v upward.
  PlanePoint const about_stem{Turned(PlanePoint{point.radius, 0}, point.angle)};
  constexpr uint16_t kWholeTurn{2u * kHalfTurn};
  auto const down{static_cast<uint8_t>(kWholeTurn - pose.tilt)};
  auto const above_rest{static_cast<int16_t>(point.height - kHeightOfRest)};
  PlanePoint const leaning{Turned(PlanePoint{about_stem.u, above_rest}, down)};
  PlanePoint const place{
      Turned(PlanePoint{leaning.u, about_stem.v}, pose.side)};
  // The point that stays over the middle sinks as the top leans.
  auto const rest{
      static_cast<int16_t>((kHeightOfRest * Cosine(pose.tilt)) / kWavePeak)};
  // The axis lies between two voxels, the tip in the middle of one.
  constexpr int16_t kAxis{(kLedsPerSide / 2) * kPartsPerVoxel};
  constexpr int16_t kTip{kPartsPerVoxel / 2};
  frame.SetVoxel(
      static_cast<uint8_t>((kAxis + place.u) / kPartsPerVoxel),
      static_cast<uint8_t>((kAxis + place.v) / kPartsPerVoxel),
      static_cast<uint8_t>((kTip + rest + leaning.v) / kPartsPerVoxel));
}

void DrawStem(Frame& frame, Pose pose) {
  for (uint_fast8_t i{0u}; i < kStemVoxels; i++) {
    DrawPoint(frame, pose,
              TopPoint{0u, 0u, static_cast<uint8_t>(i * kPartsPerVoxel)});
  }
}

void DrawRings(Frame& frame, Pose pose, uint8_t spin) {
  for (uint_fast8_t i{0u}; i < kPointsPerRing; i++) {
    auto const angle{static_cast<uint8_t>(spin + (i * kAngleBetweenPoints))};
    DrawPoint(frame, pose, TopPoint{kConeRadius, angle, kConeHeight});
    if ((i % kPointsPerArc) < kLitPerArc) {
      DrawPoint(frame, pose, TopPoint{kRimRadius, angle, kRimHeight});
    }
  }
}

uint8_t TiltAt(uint8_t step) {
  if (step < kTopWobbles) {
    return 0u;
  }
  if (step < kTopFalls) {
    auto const gone{static_cast<uint16_t>(step - kTopWobbles)};
    return static_cast<uint8_t>((gone * Settings::kMostWobble) /
                                Settings::kWobblingSteps);
  }
  constexpr uint8_t kFall{kFallenTilt - Settings::kMostWobble};
  if (step < kTopLies) {
    auto const gone{static_cast<uint16_t>(step - kTopFalls)};
    return static_cast<uint8_t>(Settings::kMostWobble +
                                ((gone * kFall) / Settings::kFallingSteps));
  }
  if (step < kTopRises) {
    return kFallenTilt;
  }
  auto const left{static_cast<uint16_t>(kTopSteps - step)};
  return static_cast<uint8_t>((left * kFallenTilt) / Settings::kRisingSteps);
}

// How far it turns in the step after `step`: about its stem, seen from the side
// it leans to, and that side. The rim is seen to turn by both together.
struct Turn {
  uint8_t spin;
  uint8_t side;
};

Turn TurnAt(uint8_t step) {
  if (step < kTopWobbles) {
    return Turn{Settings::kUprightSpin, 0u};
  }
  if (step < kTopFalls) {
    return Turn{Settings::kWobblingSpin - Settings::kLeanTurn,
                Settings::kLeanTurn};
  }
  if (step < kTopLies) {
    return Turn{Settings::kFallingSpin - Settings::kLeanTurn,
                Settings::kLeanTurn};
  }
  return (step < kTopRises) ? Turn{0u, 0u} : Turn{Settings::kUprightSpin, 0u};
}

}  // namespace

SpinningTop::SpinningTop(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void SpinningTop::Step() {
  Turn const turn{TurnAt(step_)};
  spin_ = static_cast<uint8_t>(spin_ + turn.spin);
  side_ = static_cast<uint8_t>(side_ + turn.side);
  step_++;
  if (step_ == kTopSteps) {
    step_ = 0u;
  }
}

void SpinningTop::Draw(Frame& frame) const {
  frame.ClearVoxels();
  Pose const pose{TiltAt(step_), side_};
  DrawStem(frame, pose);
  DrawRings(frame, pose, spin_);
}

}  // namespace ledcube

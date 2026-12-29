// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Whale.h"

#include <Utl.h>
#include <stdint.h>
#include <utl/min_max.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/progress.h"
#include "ledcube/effect/waves.h"
#include "ledcube/math/sine.h"
#include "ledcube/math/turn.h"

namespace ledcube {
namespace {

using Settings = internal::WhaleSettings;

using internal::Movement;
using internal::PlanePoint;
using internal::StepsInto;

constexpr Movement kRise{Settings::kGoneSteps, Settings::kRiseSteps};
constexpr Movement kBlow{kRise.start + kRise.steps, Settings::kBlowSteps};
constexpr Movement kTurn{kBlow.start + kBlow.steps, Settings::kTurnSteps};
constexpr Movement kSink{kTurn.start + kTurn.steps, Settings::kSinkSteps};

// The waves lie in this layer.
constexpr uint8_t kWater{4u};
static_assert((Settings::kStepsPerRound %
               (internal::kVoxelsPerWave * Settings::kDriftSteps)) == 0u,
              "waves that are back where they were after a round");

/*
 * Places are in eighths of a voxel. The whale is 7 voxels long, its middle at x
 * 3, and lies in this layer and the one above where it blows. Below that it is
 * out of sight, turned or not.
 */
constexpr int8_t kParts{8};
constexpr int16_t kMiddle{3 * kParts};
constexpr int16_t kSurfaced{3 * kParts};
constexpr int16_t kRisen{5 * kParts};
constexpr int16_t kSunk{7 * kParts};
constexpr int8_t kHalfLength{3 * kParts};
constexpr int8_t kStride{kParts / 2};

// The first of the two rows in its middle.
constexpr uint8_t kSide{3u};

// The blowhole, and the lowest layer of the blow.
constexpr uint8_t kBlowhole{5u};
constexpr uint8_t kSpout{5u};
constexpr uint8_t kSpoutLength{kLedsPerSide - kSpout};

// Its fluke, the end of its tail, and the start of its head.
constexpr int8_t kFluke{-kHalfLength};
constexpr int8_t kTail{-kParts};
constexpr int8_t kHead{kHalfLength - kStride};

// How far the whale reaches to each side of the middle at `along` its length,
// in voxels: its fluke is the widest, and its head and its tail are narrow.
uint8_t HalfWidthAt(int8_t along) {
  if (along == kFluke) {
    return 3u;
  }
  bool const is_narrow{(along < kTail) || (along >= kHead)};
  return is_narrow ? 1u : 2u;
}

// How high the middle of the whale is at `step`.
int16_t HeightAt(uint8_t step) {
  auto const risen{(StepsInto(step, kRise) * kRisen) / kRise.steps};
  auto const sunk{(StepsInto(step, kSink) * kSunk) / kSink.steps};
  return static_cast<int16_t>(((kSurfaced - kRisen) + risen) - sunk);
}

// Lights the whale from side to side at `place`, along x and z, where that is
// not below the cube.
void LightAcross(Frame& frame, PlanePoint place, uint8_t half_width) {
  constexpr int16_t kHalf{kParts / 2};
  auto const height{place.v + kHalf};
  if (height < 0) {
    return;
  }
  auto const x{static_cast<uint8_t>((place.u + kHalf) / kParts)};
  auto const z{static_cast<uint8_t>(height / kParts)};
  for (uint8_t aside{0u}; aside < half_width; aside++) {
    frame.SetVoxel(x, static_cast<uint8_t>(kSide - aside), z);
    frame.SetVoxel(x, static_cast<uint8_t>(kSide + 1u + aside), z);
  }
}

void DrawBody(Frame& frame, uint8_t step) {
  int16_t const height{HeightAt(step)};
  auto const turned{static_cast<uint8_t>(
      (StepsInto(step, kTurn) * kQuarterTurn) / kTurn.steps)};
  // Its head goes down, clockwise as seen along y.
  auto const pitch{static_cast<uint8_t>((2 * kHalfTurn) - turned)};
  for (int8_t along{-kHalfLength}; along <= kHalfLength;
       along = static_cast<int8_t>(along + kStride)) {
    // The fluke and the tail are a voxel thick, the rest two.
    int8_t const back{(along < kTail) ? int8_t{0} : kParts};
    for (int8_t up{0}; up <= back; up = static_cast<int8_t>(up + kParts)) {
      PlanePoint const off{internal::Turned(PlanePoint{along, up}, pitch)};
      PlanePoint const place{static_cast<int16_t>(kMiddle + off.u),
                             static_cast<int16_t>(height + off.v)};
      LightAcross(frame, place, HalfWidthAt(along));
    }
  }
}

void DrawBlow(Frame& frame, uint8_t step) {
  uint8_t const blown{StepsInto(step, kBlow)};
  if (blown == kBlow.steps) {
    return;
  }
  auto const risen{static_cast<uint8_t>(blown / Settings::kSpoutSteps)};
  uint8_t const length{utl::Min(risen, kSpoutLength)};
  for (uint8_t up{0u}; up < length; up++) {
    frame.SetVoxel(kBlowhole, kSide, static_cast<uint8_t>(kSpout + up));
  }
  if (risen > kSpoutLength) {
    // The drops about its top.
    auto const z{static_cast<uint8_t>(kLastCoordinate - (risen % 2u))};
    frame.SetVoxel(kBlowhole - 1u, kSide, z);
    frame.SetVoxel(kBlowhole + 1u, kSide, z);
    frame.SetVoxel(kBlowhole, kSide - 1u, z);
    frame.SetVoxel(kBlowhole, kSide + 1u, z);
  }
}

}  // namespace

Whale::Whale(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void Whale::Step() { step_++; }

void Whale::Draw(Frame& frame) const {
  frame.ClearVoxels();
  auto const drift{static_cast<uint8_t>(step_ / Settings::kDriftSteps)};
  internal::DrawWaves(frame, internal::Waves{kWater, drift});
  DrawBody(frame, step_);
  DrawBlow(frame, step_);
}

}  // namespace ledcube

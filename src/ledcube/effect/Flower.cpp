// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Flower.h"

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/progress.h"
#include "ledcube/math/sine.h"

namespace ledcube {
namespace {

using Settings = internal::FlowerSettings;

// The layer of the middle of the blossom, on top of the stem.
constexpr uint8_t kBlossomLayer{internal::kStemLayers - 1u};
static_assert((kBlossomLayer + internal::kPetalLength) <= kLastCoordinate,
              "the closed bud stays within the cube");
static_assert(((2u * internal::kPetalLength) + 1u) <= kLastCoordinate,
              "the open blossom stays within the cube");

// The angle from a petal to the next, and of the first one, half of it, so that
// the blossom is the same on each side.
constexpr uint8_t kBetweenPetals{2u * (kHalfTurn / internal::kPetals)};
constexpr uint8_t kFirstPetal{kBetweenPetals / 2u};
// How far a petal turns as it falls a layer: in all by the angle to the next,
// so that those on the ground lie as they did in the blossom.
constexpr uint8_t kTurnPerLayer{kBetweenPetals / kBlossomLayer};

// The petals between one that comes off and the next, so that they do not come
// off in a row.
constexpr uint8_t kPetalsApart{3u};

/*
 * A petal: its direction and how far it is raised, 0 flat and a quarter turn
 * upright, in 256ths of a turn; its length in voxels, and the layer it starts
 * from.
 */
struct Petal {
  uint8_t angle;
  uint8_t raised;
  uint8_t length;
  uint8_t z;
};

// `voxels` times `wave`, a sine or cosine of an angle of the first quarter,
// rounded.
uint8_t PartOf(uint8_t voxels, int8_t wave) {
  return static_cast<uint8_t>(((voxels * wave) + (internal::kWavePeak / 2)) /
                              internal::kWavePeak);
}

void DrawPetal(Frame& frame, Petal petal) {
  for (uint_fast8_t voxel{1u}; voxel <= petal.length; voxel++) {
    auto const across{static_cast<uint8_t>(2u * voxel)};
    auto const diameter{
        static_cast<uint8_t>(PartOf(across, Cosine(petal.raised)) + 1u)};
    uint8_t const up{PartOf(static_cast<uint8_t>(voxel), Sine(petal.raised))};
    frame.SetVoxel(ToCoordinateOnACircle(Cosine(petal.angle), diameter),
                   ToCoordinateOnACircle(Sine(petal.angle), diameter),
                   static_cast<uint8_t>(petal.z + up));
  }
}

// Two voxels a layer, on one diagonal of the middle and then on the other.
void DrawStem(Frame& frame, uint8_t layers) {
  constexpr uint8_t kLow{kLastCoordinate / 2u};
  constexpr uint8_t kHigh{kLow + 1u};
  for (uint_fast8_t layer{0u}; layer < layers; layer++) {
    auto const z{static_cast<uint8_t>(layer)};
    bool const is_even{(layer % 2u) == 0u};
    frame.SetVoxel(kLow, is_even ? kLow : kHigh, z);
    frame.SetVoxel(kHigh, is_even ? kHigh : kLow, z);
  }
}

// The growth of `voxels` voxels from the step `start` on, which it starts with
// the first.
constexpr internal::Movement GrowthOf(uint8_t voxels, uint16_t start) {
  return internal::Movement{
      static_cast<uint8_t>(start),
      static_cast<uint8_t>((voxels - 1u) * Settings::kStepsPerVoxel)};
}

// The voxels of `growth` at `step`.
uint8_t GrownAt(uint8_t step, internal::Movement growth) {
  uint8_t const steps{internal::StepsInto(step, growth)};
  return static_cast<uint8_t>((steps / Settings::kStepsPerVoxel) + 1u);
}

// How far the petals are raised at `step`.
uint8_t RaisedAt(uint8_t step) {
  uint8_t const steps{internal::StepsInto(
      step, internal::Movement{internal::kBudGrown, Settings::kOpeningSteps})};
  auto const lowered{static_cast<uint8_t>((steps * uint16_t{kQuarterTurn}) /
                                          Settings::kOpeningSteps)};
  return static_cast<uint8_t>(kQuarterTurn - lowered);
}

// The fall of the petal that comes off as the `turn`-th, from 0.
internal::Movement FallOf(uint_fast8_t turn) {
  constexpr uint8_t kFallSteps{kBlossomLayer * Settings::kStepsPerLayerFallen};
  auto const waited{static_cast<uint8_t>(turn * Settings::kStepsBetweenPetals)};
  return internal::Movement{static_cast<uint8_t>(internal::kShedding + waited),
                            kFallSteps};
}

// The layers fallen of `fall` at `step`: the first in its first step.
uint8_t FallenAt(uint8_t step, internal::Movement fall) {
  constexpr uint8_t kToRoundUp{Settings::kStepsPerLayerFallen - 1u};
  uint8_t const steps{internal::StepsInto(step, fall)};
  return static_cast<uint8_t>((steps + kToRoundUp) /
                              Settings::kStepsPerLayerFallen);
}

}  // namespace

Flower::Flower(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void Flower::Step() {
  if (IsDone()) {
    return;
  }
  step_++;
}

void Flower::Draw(Frame& frame) const {
  frame.ClearVoxels();
  DrawStem(frame, GrownAt(step_, GrowthOf(internal::kStemLayers, 0u)));
  if (step_ < internal::kStemGrown) {
    return;
  }
  uint8_t const length{
      GrownAt(step_, GrowthOf(internal::kPetalLength, internal::kStemGrown))};
  uint8_t const raised{RaisedAt(step_)};
  for (uint_fast8_t turn{0u}; turn < internal::kPetals; turn++) {
    uint8_t const fallen{FallenAt(step_, FallOf(turn))};
    auto const direction{
        static_cast<uint8_t>(turn * kPetalsApart * kBetweenPetals)};
    auto const angle{static_cast<uint8_t>(kFirstPetal + direction +
                                          (fallen * kTurnPerLayer))};
    auto const z{static_cast<uint8_t>(kBlossomLayer - fallen)};
    DrawPetal(frame, Petal{angle, raised, length, z});
  }
}

}  // namespace ledcube

// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Submarine.h"

#include <Utl.h>
#include <stdint.h>
#include <utl/attributes.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/progress.h"
#include "ledcube/effect/way.h"
#include "ledcube/graphics/draw.h"

namespace ledcube {
namespace {

using Settings = internal::SubmarineSettings;

using internal::Movement;
using internal::StepsInto;

constexpr uint8_t kPerVoxel{Settings::kStepsPerVoxel};

// The lowest layer of the submarine at the surface, how far that sinks to the
// ground, and how far it rises to where the periscope reaches out of the water.
constexpr uint8_t kSurfaced{4u};
constexpr uint8_t kDepth{4u};
constexpr uint8_t kRise{2u};
constexpr uint8_t kPeriscopeDepth{kSurfaced - kRise};

// The waves lie in this layer, 3 voxels of each 4 lit.
constexpr uint8_t kWater{5u};
constexpr uint8_t kWave{4u};

constexpr uint8_t kWaysToLook{4u};
constexpr uint8_t kTowerTop{kPeriscopeDepth + 2u};
constexpr uint8_t kPeriscopeLength{kLastCoordinate - kTowerTop};

constexpr Movement kSink{Settings::kSurfacedSteps, kDepth * kPerVoxel};
constexpr Movement kFirstRise{kSink.start + kSink.steps + Settings::kDeepSteps,
                              kRise * kPerVoxel};
constexpr Movement kOut{kFirstRise.start + kFirstRise.steps,
                        kPeriscopeLength * Settings::kPeriscopeSteps};
constexpr Movement kLook{kOut.start + kOut.steps,
                         kWaysToLook * Settings::kLookSteps};
constexpr Movement kIn{kLook.start + kLook.steps, kOut.steps};
constexpr Movement kLastRise{kIn.start + kIn.steps,
                             (kDepth - kRise) * kPerVoxel};
// As many as the counter of the steps counts, which begins anew.
constexpr uint16_t kStepsPerDive{256u};
static_assert((kLastRise.start + kLastRise.steps) == kStepsPerDive,
              "a dive as long as the counter of its steps");
static_assert((kStepsPerDive % (kWave * Settings::kDriftSteps)) == 0u,
              "waves that are back where they were after a dive");

// The hull is 2 voxels wide and high, and 6 long; the screw turns behind it,
// and the tower stands on it.
constexpr uint8_t kSide{3u};
constexpr uint8_t kStern{1u};
constexpr uint8_t kBow{6u};
constexpr uint8_t kTower{3u};
constexpr uint8_t kPeriscope{4u};

// The lowest layer of the submarine at `step`.
uint8_t LayerAt(uint8_t step) {
  uint8_t const sunk{StepsInto(step, kSink)};
  auto const risen{static_cast<uint8_t>(StepsInto(step, kFirstRise) +
                                        StepsInto(step, kLastRise))};
  // Half a layer more, as the division rounds down.
  constexpr uint8_t kHalf{kPerVoxel / 2u};
  auto const above{static_cast<uint8_t>((kSink.steps - sunk) + risen + kHalf)};
  return static_cast<uint8_t>(above / kPerVoxel);
}

void DrawWater(Frame& frame, uint8_t step) {
  auto const drift{static_cast<uint8_t>(step / Settings::kDriftSteps)};
  for (uint8_t x{0u}; x < kLedsPerSide; x++) {
    if (((x + drift) % kWave) != 0u) {
      frame.SetVoxel(x, 0u, kWater);
      frame.SetVoxel(x, kLastCoordinate, kWater);
    }
  }
}

void DrawBoat(Frame& frame, uint8_t step) {
  uint8_t const z{LayerAt(step)};
  auto const deck{static_cast<uint8_t>(z + 1u)};
  auto const top{static_cast<uint8_t>(z + 2u)};
  // Cannot fail: the submarine lies within the cube.
  utl::Discard(DrawBox(frame, Voxel{kStern, kSide, z},
                       Voxel{kBow, kSide + 1u, deck}, BoxStyle::kFilled));
  utl::Discard(DrawBox(frame, Voxel{kTower, kSide, top},
                       Voxel{kTower + 1u, kSide + 1u, top}, BoxStyle::kFilled));
  // The two blades of the screw, upon one diagonal or the other.
  bool const turned{((step / Settings::kScrewSteps) % 2u) != 0u};
  frame.SetVoxel(kStern - 1u, kSide, turned ? deck : z);
  frame.SetVoxel(kStern - 1u, kSide + 1u, turned ? z : deck);
}

void DrawPeriscope(Frame& frame, uint8_t step) {
  auto const steps_out{
      static_cast<uint8_t>(StepsInto(step, kOut) - StepsInto(step, kIn))};
  auto const length{
      static_cast<uint8_t>(steps_out / Settings::kPeriscopeSteps)};
  for (uint8_t up{0u}; up < length; up++) {
    frame.SetVoxel(kPeriscope, kSide,
                   static_cast<uint8_t>(kTowerTop + 1u + up));
  }
  if ((step >= kLook.start) && (step < kIn.start)) {
    auto const way{
        static_cast<uint8_t>((step - kLook.start) / Settings::kLookSteps)};
    Voxel const eye{
        internal::NextOn(way, Voxel{kPeriscope, kSide, kLastCoordinate})};
    frame.SetVoxel(eye.x, eye.y, eye.z);
  }
}

}  // namespace

Submarine::Submarine(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void Submarine::Step() { step_++; }

void Submarine::Draw(Frame& frame) const {
  frame.ClearVoxels();
  DrawWater(frame, step_);
  DrawBoat(frame, step_);
  DrawPeriscope(frame, step_);
}

}  // namespace ledcube

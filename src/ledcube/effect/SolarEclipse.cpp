// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/SolarEclipse.h"

#include <Utl.h>
#include <stdint.h>
#include <utl/attributes.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/progress.h"
#include "ledcube/graphics/draw.h"
#include "ledcube/math/distance.h"

namespace ledcube {
namespace {

using Settings = internal::SolarEclipseSettings;

using internal::Movement;
using internal::StepsInto;

// The radius of the sun, and of the moon, in half voxels; and how far the moon
// is aside where it does not hide any of the sun yet.
constexpr uint8_t kRadius{5u};
constexpr uint8_t kAside{12u};
static_assert(kAside > (2u * kRadius), "a moon beside the sun");

// So far aside, in half voxels, it hides the whole sun still.
constexpr int8_t kStillHidden{1};

constexpr Movement kCover{Settings::kSunSteps,
                          kAside * Settings::kStepsPerHalfVoxel};
constexpr Movement kTotal{kCover.start + kCover.steps, Settings::kTotalSteps};
constexpr Movement kUncover{kTotal.start + kTotal.steps, kCover.steps};
// As many as the counter of the steps counts, which begins anew.
constexpr uint16_t kStepsPerRound{256u};
static_assert((kUncover.start + kUncover.steps) == kStepsPerRound,
              "a round as long as the counter of its steps");

// The radius of the corona, in half voxels, by turns; it lies in the two planes
// through the middle of the sun.
constexpr uint8_t kSmallCorona{6u};
constexpr uint8_t kLargeCorona{8u};
constexpr uint8_t kMiddle{3u};

void DrawCorona(Frame& frame, uint8_t radius) {
  for (uint8_t const y : {kMiddle, uint8_t{kMiddle + 1u}}) {
    // Cannot fail: the plane lies within the cube.
    utl::Discard(
        DrawCircle(frame, Plane{Axis::kY, y}, radius, CircleStyle::kFilled));
  }
}

// Darkens what the moon hides where its middle is `aside` half voxels from the
// middle of the cube along x.
void HideBehindTheMoon(Frame& frame, int8_t aside) {
  constexpr uint8_t kSquaredRadius{kRadius * kRadius};
  for (uint8_t z{0u}; z < kLedsPerSide; z++) {
    for (uint8_t x{0u}; x < kLedsPerSide; x++) {
      auto const from_the_moon{
          static_cast<int16_t>(internal::HalfVoxelsFromCenter(x) - aside)};
      auto const squared{
          static_cast<int16_t>((from_the_moon * from_the_moon) +
                               internal::SquaredHalfVoxelsFromCenter(z))};
      if (squared <= kSquaredRadius) {
        frame.SetVoxelsY(x, z, 0u);
      }
    }
  }
}

}  // namespace

SolarEclipse::SolarEclipse(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void SolarEclipse::Step() { step_++; }

void SolarEclipse::Draw(Frame& frame) const {
  frame.ClearVoxels();
  // Cannot fail: the style is one of the enumerators.
  utl::Discard(DrawSphere(frame, kRadius, SphereStyle::kFilled));
  auto const moved{static_cast<uint8_t>(StepsInto(step_, kCover) +
                                        StepsInto(step_, kUncover))};
  auto const aside{
      static_cast<int8_t>((moved / Settings::kStepsPerHalfVoxel) - kAside)};
  bool const is_total{(aside >= -kStillHidden) && (aside <= kStillHidden)};
  if (is_total) {
    bool const is_large{((step_ / Settings::kCoronaSteps) % 2u) != 0u};
    DrawCorona(frame, is_large ? kLargeCorona : kSmallCorona);
  }
  // Total, it stands in the middle, so that the corona is as wide all round.
  HideBehindTheMoon(frame, is_total ? int8_t{0} : aside);
}

}  // namespace ledcube

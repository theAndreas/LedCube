// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Mushroom.h"

#include <Utl.h>
#include <stdint.h>
#include <utl/attributes.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/progress.h"
#include "ledcube/graphics/draw.h"
#include "ledcube/math/sine.h"

namespace ledcube {
namespace {

using Settings = internal::MushroomSettings;

using internal::Movement;
using internal::StepsInto;

constexpr Movement kGrow{0u, Settings::kGrowSteps};
constexpr Movement kOpen{kGrow.steps, Settings::kOpenSteps};
constexpr uint8_t kShed{kOpen.start + kOpen.steps};
constexpr Movement kWither{Settings::kStepsPerRound - (Settings::kWitherSteps +
                                                       Settings::kSproutSteps),
                           Settings::kWitherSteps};

// The edge of the cap lies in this layer where the mushroom is grown up; the
// stalk, 2 voxels wide, reaches up to it.
constexpr uint8_t kCap{5u};
constexpr uint8_t kStalk{3u};

/*
 * The radius of the edge in half voxels: of a mushroom that comes out of the
 * ground, of one grown up, and of one that has opened its cap. The cap is a
 * dome of 3 layers, each smaller than the one below by a voxel.
 */
constexpr uint8_t kSprout{3u};
constexpr uint8_t kClosed{5u};
constexpr uint8_t kOpened{8u};
constexpr uint8_t kSmaller{2u};
constexpr uint8_t kDome{3u};

// The spores fall from the layer below the cap, on a circle of this diameter,
// each this far round from the one before.
constexpr uint8_t kSpores{12u};
constexpr uint8_t kSporesFrom{kCap - 1u};
constexpr uint8_t kSporesAcross{5u};
constexpr uint8_t kAngleBetweenSpores{100u};
constexpr uint8_t kFallSteps{kSporesFrom * Settings::kStepsPerLayer};
constexpr uint8_t kSporeSteps{kFallSteps + Settings::kLieSteps};
static_assert((kShed + ((kSpores - 1u) * Settings::kStepsPerSpore) +
               kSporeSteps) <= Settings::kStepsPerRound,
              "spores that are gone when a round ends");
static_assert(((kSpores - 1u) * Settings::kStepsPerSpore) <=
                  (kWither.start - kShed),
              "spores that fall before the mushroom withers");

// How far `movement` has come at `step`, in parts, of which it has `parts`.
uint8_t PartsOf(Movement movement, uint8_t step, uint8_t parts) {
  return static_cast<uint8_t>((StepsInto(step, movement) * parts) /
                              movement.steps);
}

void DrawCap(Frame& frame, uint8_t edge, uint8_t radius) {
  for (uint8_t up{0u}; up < kDome; up++) {
    auto const smaller{static_cast<uint8_t>(up * kSmaller)};
    if (smaller < radius) {
      // Cannot fail: the cap lies within the cube.
      utl::Discard(DrawCircle(
          frame, Plane{Axis::kZ, static_cast<uint8_t>(edge + up)},
          static_cast<uint8_t>(radius - smaller), CircleStyle::kFilled));
    }
  }
}

// Draws the spores, `step` steps after the first one has come loose.
void DrawSpores(Frame& frame, uint8_t step) {
  for (uint8_t spore{0u}; spore < kSpores; spore++) {
    auto const start{static_cast<uint8_t>(spore * Settings::kStepsPerSpore)};
    bool const is_there{(step >= start) && ((step - start) < kSporeSteps)};
    if (is_there) {
      uint8_t const fallen{StepsInto(step, Movement{start, kFallSteps})};
      auto const angle{static_cast<uint8_t>(
          (spore * kAngleBetweenSpores) + (fallen * Settings::kDriftPerStep))};
      auto const z{static_cast<uint8_t>(kSporesFrom -
                                        (fallen / Settings::kStepsPerLayer))};
      frame.SetVoxel(ToCoordinateOnACircle(Cosine(angle), kSporesAcross),
                     ToCoordinateOnACircle(Sine(angle), kSporesAcross), z);
    }
  }
}

}  // namespace

Mushroom::Mushroom(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void Mushroom::Step() { step_++; }

void Mushroom::Draw(Frame& frame) const {
  frame.ClearVoxels();
  auto const edge{static_cast<uint8_t>(PartsOf(kGrow, step_, kCap) -
                                       PartsOf(kWither, step_, kCap))};
  auto const grown{
      static_cast<uint8_t>(PartsOf(kGrow, step_, kClosed - kSprout) +
                           PartsOf(kOpen, step_, kOpened - kClosed))};
  uint8_t const withered{PartsOf(kWither, step_, kOpened - kSprout)};
  // Cannot fail: the stalk lies within the cube.
  utl::Discard(DrawBox(frame, Voxel{kStalk, kStalk, 0u},
                       Voxel{kStalk + 1u, kStalk + 1u, edge},
                       BoxStyle::kFilled));
  DrawCap(frame, edge, static_cast<uint8_t>((kSprout + grown) - withered));
  if (step_ >= kShed) {
    DrawSpores(frame, static_cast<uint8_t>(step_ - kShed));
  }
}

}  // namespace ledcube

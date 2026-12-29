// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Caterpillar.h"

#include <Utl.h>
#include <stdint.h>
#include <utl/attributes.h>
#include <utl/min_max.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/Butterfly.h"
#include "ledcube/effect/progress.h"
#include "ledcube/graphics/draw.h"
#include "ledcube/graphics/transform.h"

namespace ledcube {
namespace {

using Settings = internal::CaterpillarSettings;

using internal::Movement;
using internal::StepsInto;

// The twig: along x in this row and layer, up to the voxel before its end,
// where the cocoon hangs.
constexpr uint8_t kRow{4u};
constexpr uint8_t kTwig{4u};
constexpr uint8_t kEnd{4u};

/*
 * The way of the caterpillar's head: on the twig up to its end, and down from
 * there, voxel by voxel. The caterpillar is this long, and a voxel longer while
 * its tail has yet to follow its head.
 */
constexpr uint8_t kLength{4u};
constexpr uint8_t kWay{kEnd + kLength};

// The cocoon hangs from the layer of the twig down to the floor, 3 voxels wide
// but for its ends.
constexpr uint8_t kLayers{kTwig + 1u};

// The butterfly comes out in the middle of the cocoon, flies out from below the
// twig toward y 0, and up until it is above the cube.
constexpr Voxel kTail{kEnd, kRow - 1u, 1u};
constexpr uint8_t kFlown{kTail.y + (kLedsPerSide - kTail.z)};
// How far up it is drawn with its wings raised by 2 voxels.
constexpr uint8_t kWingHeight{2u};
constexpr uint8_t kHighest{kLastCoordinate - kWingHeight - kTail.z};

constexpr Movement kCreep{0u, kWay * Settings::kStepsPerVoxel};
constexpr Movement kSpin{kCreep.steps, kLayers * Settings::kStepsPerLayer};
constexpr Movement kStir{kSpin.start + kSpin.steps + Settings::kStillSteps,
                         Settings::kStirSteps};
constexpr uint8_t kHatches{kStir.start + kStir.steps};
constexpr Movement kFly{kHatches + Settings::kRestSteps,
                        kFlown * Settings::kStepsPerFlownVoxel};
static_assert((kFly.start + kFly.steps + Settings::kEmptySteps) ==
                  Settings::kStepsPerRound,
              "a round as long as the counter of its steps");

// Draws the caterpillar, `crept` steps after it came.
void DrawCaterpillar(Frame& frame, uint8_t crept) {
  auto const head{static_cast<uint8_t>(crept / Settings::kStepsPerVoxel)};
  bool const has_moved{(crept % Settings::kStepsPerVoxel) <
                       (Settings::kStepsPerVoxel / 2u)};
  bool const is_long{has_moved && (head < kWay)};
  auto const length{static_cast<uint8_t>(kLength + (is_long ? 1u : 0u))};
  for (uint8_t place{0u}; place <= head; place++) {
    if ((head - place) < length) {
      bool const is_on_the_twig{place <= kEnd};
      uint8_t const x{is_on_the_twig ? place : kEnd};
      auto const down{
          static_cast<uint8_t>(is_on_the_twig ? 0 : (place - kEnd))};
      frame.SetVoxel(x, kRow, static_cast<uint8_t>((kTwig + 1u) - down));
    }
  }
}

// Draws the upper `layers` of the cocoon, its lower half aside by a voxel where
// it stirs.
void DrawCocoon(Frame& frame, uint8_t layers, bool is_aside) {
  for (uint_fast8_t down{0u}; down < layers; down++) {
    auto const z{static_cast<uint8_t>(kTwig - down)};
    bool const is_end{(down == 0u) || (z == 0u)};
    bool const is_moved{is_aside && (down > (kLayers / 2u))};
    uint8_t const around{is_end ? uint8_t{0u} : uint8_t{1u}};
    auto const x{static_cast<uint8_t>(kEnd + (is_moved ? 1u : 0u))};
    // Cannot fail: the cocoon lies within the cube.
    utl::Discard(DrawBox(frame,
                         Voxel{static_cast<uint8_t>(x - around),
                               static_cast<uint8_t>(kRow - around), z},
                         Voxel{static_cast<uint8_t>(x + around),
                               static_cast<uint8_t>(kRow + around), z},
                         BoxStyle::kFilled));
  }
}

// Draws the butterfly at `step`, once it has hatched, which is all there is in
// `frame`.
void DrawHatched(Frame& frame, uint8_t step) {
  auto const flown{static_cast<uint8_t>(StepsInto(step, kFly) /
                                        Settings::kStepsPerFlownVoxel)};
  uint8_t const out{utl::Min(flown, kTail.y)};
  auto const up{static_cast<uint8_t>(flown - out)};
  uint8_t const beat{(step < kFly.start) ? Settings::kStepsPerSlowBeat
                                         : uint8_t{1u}};
  auto const pose{static_cast<uint8_t>((step / beat) % internal::kWingPoses)};
  // As high as its wings let it be drawn, and shifted on from there, so that it
  // leaves the cube through the top.
  uint8_t const drawn_up{utl::Min(up, kHighest)};
  Voxel const tail{kTail.x, static_cast<uint8_t>(kTail.y - out),
                   static_cast<uint8_t>(kTail.z + drawn_up)};
  internal::DrawButterfly(frame, tail, pose);
  for (uint_fast8_t i{drawn_up}; i < up; i++) {
    ShiftUpward(frame);
  }
}

}  // namespace

Caterpillar::Caterpillar(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void Caterpillar::Step() { step_++; }

void Caterpillar::Draw(Frame& frame) const {
  frame.ClearVoxels();
  if (step_ < kHatches) {
    DrawCaterpillar(frame, StepsInto(step_, kCreep));
    auto const spun{static_cast<uint8_t>(StepsInto(step_, kSpin) /
                                         Settings::kStepsPerLayer)};
    uint8_t const stirred{StepsInto(step_, kStir)};
    // Aside at once, then back, and so on by turns.
    bool const is_aside{(step_ >= kStir.start) &&
                        (((stirred / Settings::kStepsPerStir) % 2u) == 0u)};
    DrawCocoon(frame, spun, is_aside);
  } else {
    DrawHatched(frame, step_);
  }
  // Cannot fail: the twig lies within the cube.
  utl::Discard(DrawBox(frame, Voxel{0u, kRow, kTwig},
                       Voxel{kEnd - 1u, kRow, kTwig}, BoxStyle::kFilled));
}

}  // namespace ledcube

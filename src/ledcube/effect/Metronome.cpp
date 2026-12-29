// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Metronome.h"

#include <Utl.h>
#include <stdint.h>
#include <utl/attributes.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/small_cube.h"
#include "ledcube/graphics/draw.h"
#include "ledcube/math/sine.h"

namespace ledcube {
namespace {

using Settings = internal::MetronomeSettings;

constexpr uint8_t kBeats{Settings::kBeats};
constexpr uint8_t kFastest{Settings::kSlowest +
                           ((kBeats - 1u) * Settings::kFasterPerBeat)};
static_assert(kFastest < kHalfTurn, "a hand that is seen to swing");

// The case: a foot on the floor, and behind the hand two edges that lean
// together from its corners.
constexpr Voxel kFrontOfTheFoot{1u, 2u, 0u};
constexpr Voxel kBackOfTheFoot{6u, 5u, 0u};
constexpr Voxel kLeftCorner{1u, 5u, 0u};
constexpr Voxel kLeftTop{3u, 5u, 6u};
constexpr Voxel kRightTop{4u, 5u, 6u};

// The hand swings about a place above the floor, before the case, and carries
// its weight in the same two rows.
constexpr uint8_t kHandY{3u};
constexpr uint8_t kPivotZ{1u};
constexpr uint8_t kWeightY{2u};
// The weight at the slowest beat, as high as this above the pivot at its
// highest; a layer lower at each faster beat.
constexpr uint8_t kHighestWeight{4u};
static_assert((kBeats > 0u) && (kBeats <= kHighestWeight),
              "a weight that stays above the pivot");
constexpr uint8_t kMiddle{kLedsPerSide / 2u};
constexpr uint8_t kHandLength{kLastCoordinate - kPivotZ};

void DrawTheCase(Frame& frame) {
  // None of them can fail: the case lies within the cube.
  utl::Discard(
      DrawBox(frame, kFrontOfTheFoot, kBackOfTheFoot, BoxStyle::kFilled));
  utl::Discard(DrawLine(frame, kLeftCorner, kLeftTop));
  utl::Discard(DrawLine(frame, kBackOfTheFoot, kRightTop));
}

// How far the hand leans aside at the weight, where its tip leans by `lean`: as
// much less as the weight is lower, rounded as DrawLine() does.
uint8_t LeanAt(uint8_t lean, uint8_t above_the_pivot) {
  constexpr uint8_t kHalf{kHandLength / 2u};
  return static_cast<uint8_t>(((lean * above_the_pivot) + kHalf) / kHandLength);
}

}  // namespace

Metronome::Metronome(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void Metronome::Step() {
  uint8_t const before{angle_};
  angle_ = static_cast<uint8_t>(angle_ + Settings::kSlowest +
                                (beat_ * Settings::kFasterPerBeat));
  // The hand passes the middle where its angle begins anew.
  if (angle_ < before) {
    swings_++;
  }
  if (swings_ == Settings::kSwingsPerBeat) {
    swings_ = 0u;
    beat_ = static_cast<uint8_t>((beat_ + 1u) % kBeats);
  }
}

void Metronome::Draw(Frame& frame) const {
  frame.ClearVoxels();
  DrawTheCase(frame);
  int8_t const wave{Sine(angle_)};
  uint8_t const tip{ToCoordinate(wave)};
  bool const is_left{tip < kMiddle};
  uint8_t const pivot{is_left ? static_cast<uint8_t>(kMiddle - 1u) : kMiddle};
  // Cannot fail: the hand lies within the cube.
  utl::Discard(DrawLine(frame, Voxel{pivot, kHandY, kPivotZ},
                        Voxel{tip, kHandY, kLastCoordinate}));
  auto const lean{
      static_cast<uint8_t>(is_left ? (pivot - tip) : (tip - pivot))};
  auto const above_the_pivot{static_cast<uint8_t>(kHighestWeight - beat_)};
  uint8_t const aside{LeanAt(lean, above_the_pivot)};
  // The weight is 2 voxels wide, with the hand in the outer one of its lower
  // layer.
  constexpr uint8_t kInner{1u};
  auto const corner{static_cast<uint8_t>(is_left ? (pivot - aside)
                                                 : (pivot + aside - kInner))};
  internal::DrawSmallCube(
      frame,
      Voxel{corner, kWeightY, static_cast<uint8_t>(kPivotZ + above_the_pivot)});
}

}  // namespace ledcube

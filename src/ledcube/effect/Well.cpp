// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Well.h"

#include <Utl.h>
#include <stdint.h>
#include <utl/attributes.h>
#include <utl/min_max.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/progress.h"
#include "ledcube/effect/small_cube.h"
#include "ledcube/graphics/draw.h"
#include "ledcube/math/sine.h"

namespace ledcube {
namespace {

using Settings = internal::WellSettings;

using internal::Movement;
using internal::StepsInto;

constexpr Movement kLower{0u, Settings::kLowerSteps};
constexpr uint8_t kFull{Settings::kLowerSteps + Settings::kFillSteps};
constexpr Movement kRaise{kFull, Settings::kRaiseSteps};
constexpr Movement kPour{kRaise.start + kRaise.steps, Settings::kPourSteps};

// The shaft is a box from this corner to that, and its wall ends in this layer.
constexpr uint8_t kShaft{1u};
constexpr uint8_t kShaftEnd{kLastCoordinate - kShaft};
constexpr uint8_t kWall{3u};

// The winch lies above the middle of the shaft, along x, and the bucket hangs
// beneath it, in this layer at the highest.
constexpr uint8_t kWinch{6u};
constexpr uint8_t kMiddle{3u};
constexpr uint8_t kHighest{4u};

// The places of the crank's handle about the winch, once round, and those that
// it passes as the bucket goes all the way.
constexpr uint8_t kHandles{8u};
constexpr uint8_t kPlacesDown{kHighest * kHandles};
static_assert((Settings::kRaiseSteps * kPlacesDown) < (UINT16_MAX / 2u),
              "a way up that fits 16 bits");
static_assert((Settings::kLowerSteps * kPlacesDown) < (UINT16_MAX / 2u),
              "a way down that fits 16 bits");

// The water that is poured out: 4 voxels long, it runs over the edge of the
// well to the side of the cube, and falls there.
constexpr uint8_t kStream{4u};
constexpr uint8_t kSpout{5u};
constexpr uint8_t kToTheSide{kLastCoordinate - kSpout};
constexpr uint8_t kStreamsWay{kToTheSide + kHighest + 1u};

// How far the crank has let the bucket down at `step`, in places of its handle.
uint8_t PlacesDownAt(uint8_t step) {
  auto const down{static_cast<uint8_t>((StepsInto(step, kLower) * kPlacesDown) /
                                       kLower.steps)};
  auto const up{static_cast<uint8_t>((StepsInto(step, kRaise) * kPlacesDown) /
                                     kRaise.steps)};
  return static_cast<uint8_t>(down - up);
}

void DrawShaft(Frame& frame) {
  // Cannot fail: the well lies within the cube.
  utl::Discard(DrawBox(frame, Voxel{kShaft, kShaft, 0u},
                       Voxel{kShaftEnd, kShaftEnd, kWall}, BoxStyle::kEdges));
  // The water at its ground.
  utl::Discard(DrawBox(frame, Voxel{kShaft, kShaft, 0u},
                       Voxel{kShaftEnd, kShaftEnd, 0u}, BoxStyle::kFilled));
}

void DrawWinch(Frame& frame, uint8_t places) {
  // Cannot fail: the winch lies within the cube.
  utl::Discard(DrawLine(frame, Voxel{kShaft, kMiddle, kWinch},
                        Voxel{kLastCoordinate, kMiddle, kWinch}));
  for (uint8_t const x : {kShaft, kShaftEnd}) {
    utl::Discard(
        DrawLine(frame, Voxel{x, kMiddle, kWall}, Voxel{x, kMiddle, kWinch}));
  }
  // The handle of the crank, a voxel off the winch.
  constexpr uint8_t kAnglePerPlace{(2u * kHalfTurn) / kHandles};
  auto const angle{static_cast<uint8_t>(places * kAnglePerPlace)};
  frame.SetVoxel(
      kLastCoordinate,
      static_cast<uint8_t>(internal::Swung(kMiddle, 1u, Cosine(angle))),
      static_cast<uint8_t>(internal::Swung(kWinch, 1u, Sine(angle))));
}

void DrawBucket(Frame& frame, uint8_t z, bool full) {
  if (full) {
    internal::DrawSmallCube(frame, Voxel{kMiddle, kMiddle, z});
  }
  // Empty, it lights its bottom alone, below the rope.
  utl::Discard(DrawBox(frame, Voxel{kMiddle, kMiddle, z},
                       Voxel{kMiddle + 1u, kMiddle + 1u, z},
                       BoxStyle::kFilled));
  utl::Discard(DrawLine(frame, Voxel{kMiddle, kMiddle, z},
                        Voxel{kMiddle, kMiddle, kWinch}));
}

// Draws the stream `flowed` voxels on its way, of which `kStream` are wet.
void DrawStream(Frame& frame, uint8_t flowed) {
  for (uint8_t at{0u}; at < kStreamsWay; at++) {
    bool const is_wet{(at < flowed) && ((at + kStream) >= flowed)};
    if (is_wet) {
      uint8_t const y{
          utl::Min(static_cast<uint8_t>(kSpout + at), kLastCoordinate)};
      uint8_t const fallen{
          internal::StepsSinceStartOf(Movement{kToTheSide, kHighest}, at)};
      auto const z{static_cast<uint8_t>(kHighest - fallen)};
      frame.SetVoxel(kMiddle, y, z);
      frame.SetVoxel(kMiddle + 1u, y, z);
    }
  }
}

}  // namespace

Well::Well(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void Well::Step() { step_++; }

void Well::Draw(Frame& frame) const {
  frame.ClearVoxels();
  DrawShaft(frame);
  uint8_t const places{PlacesDownAt(step_)};
  DrawWinch(frame, places);
  // Half a voxel more, as the division rounds down.
  constexpr uint8_t kHalf{kHandles / 2u};
  auto const down{static_cast<uint8_t>((places + kHalf) / kHandles)};
  bool const full{(step_ >= kFull) && (step_ < kPour.start)};
  DrawBucket(frame, static_cast<uint8_t>(kHighest - down), full);
  // The last of the stream passes the end of its way as the pouring ends.
  uint8_t const poured{StepsInto(step_, kPour)};
  DrawStream(frame, static_cast<uint8_t>((poured * (kStreamsWay + kStream)) /
                                         kPour.steps));
}

}  // namespace ledcube

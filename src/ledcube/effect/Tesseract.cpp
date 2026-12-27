// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Tesseract.h"

#include <Utl.h>
#include <stdint.h>
#include <utl/array.h>
#include <utl/bit.h>
#include <utl/clamp.h>

#include "ledcube/Frame.h"
#include "ledcube/graphics/draw.h"
#include "ledcube/graphics/point.h"
#include "ledcube/math/sine.h"

namespace ledcube {
namespace {

using Settings = internal::TesseractSettings;

constexpr uint8_t kStepsPerAxis{Settings::kTurnSteps + Settings::kRestSteps};

// Its corners, by the bits of their index: bit 0 is set where x is 1 rather
// than -1, bit 1 for y, bit 2 for z and bit 3 for the fourth axis.
constexpr uint8_t kDimensions{4u};
constexpr uint8_t kFourth{3u};
constexpr uint8_t kTesseractCorners{16u};

/*
 * It is seen from a point on the fourth axis, 2.5 from its middle: a corner at
 * w is drawn 1.5 / (2.5 - w) times as far from the middle of the cube as it is,
 * so that those at 1 are the corners of the whole cube and those at -1 of one
 * of 4 voxels. In 254ths, as 1 is 127 and a half of it is taken, which keeps
 * the products within an int of 16 bits (T-19).
 */
constexpr int16_t kFocus{(3 * internal::kWavePeak) / 4};
constexpr int16_t kTwiceViewpoint{(5 * internal::kWavePeak) / 2};

using CornerVoxels = utl::array<Voxel, kTesseractCorners>;

// Where the corner `corner` lies along `dimension`: 1 or -1.
int8_t SideOf(uint8_t corner, uint8_t dimension) {
  return utl::Bit<uint8_t>::ReadBit(corner, dimension) ? int8_t{1} : int8_t{-1};
}

// A place of a corner: along an axis of the cube and along the fourth one, 127
// for 1. Both are at most 180, the root of 2, as it turns.
struct Seen {
  int_fast16_t place;
  int_fast16_t depth;
};

// The coordinate at which `seen` is drawn. What bulges out of the cube as it
// turns is laid on its faces.
uint8_t Projected(Seen seen) {
  auto const distance{(kTwiceViewpoint - seen.depth) / 2};
  // At most 251: 180 * 95 over at least 68.
  auto const drawn{static_cast<int16_t>((seen.place * kFocus) / distance)};
  return ToCoordinate(static_cast<int8_t>(
      utl::Clamp<int16_t>(drawn, -internal::kWavePeak, internal::kWavePeak)));
}

Voxel PlaceOf(uint8_t corner, internal::TesseractTurn turn) {
  int8_t const cosine{Cosine(turn.angle)};
  int8_t const sine{Sine(turn.angle)};
  int8_t const along{SideOf(corner, turn.axis)};
  int8_t const fourth{SideOf(corner, kFourth)};
  auto const depth{
      static_cast<int_fast16_t>((along * sine) + (fourth * cosine))};
  internal::Point point{};
  for (uint_fast8_t i{0u}; i < internal::kAxes; i++) {
    auto const dimension{static_cast<uint8_t>(i)};
    auto const place{static_cast<int_fast16_t>(
        (dimension == turn.axis)
            ? ((along * cosine) - (fourth * sine))
            : (SideOf(corner, dimension) * internal::kWavePeak))};
    point[dimension] = Projected(Seen{place, depth});
  }
  return Voxel{point[0u], point[1u], point[2u]};
}

// Lights the edges from `corner` to those that differ from it along one
// dimension and lie at 1 there, so that each edge is drawn once.
void DrawEdgesFrom(Frame& frame, uint8_t corner, CornerVoxels const& places) {
  for (uint_fast8_t i{0u}; i < kDimensions; i++) {
    auto const dimension{static_cast<uint8_t>(i)};
    uint8_t const other{utl::Bit<uint8_t>::SetBit(corner, dimension)};
    // Cannot fail: every corner is drawn within the cube.
    DrawLine(frame, places[corner], places[other]);
  }
}

}  // namespace

namespace internal {

void DrawTesseract(Frame& frame, TesseractTurn turn) {
  CornerVoxels places{};
  for (uint_fast8_t corner{0u}; corner < kTesseractCorners; corner++) {
    places[corner] = PlaceOf(static_cast<uint8_t>(corner), turn);
  }
  for (uint_fast8_t corner{0u}; corner < kTesseractCorners; corner++) {
    DrawEdgesFrom(frame, static_cast<uint8_t>(corner), places);
  }
}

}  // namespace internal

Tesseract::Tesseract(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void Tesseract::Step() {
  step_++;
  if (step_ == kStepsPerAxis) {
    // It looks the same after a quarter turn as before it, so that the turn
    // along the next axis goes on from there.
    step_ = 0u;
    axis_ = static_cast<uint8_t>((axis_ + 1u) % internal::kAxes);
  }
}

void Tesseract::Draw(Frame& frame) const {
  uint8_t const turned{(step_ < Settings::kTurnSteps) ? step_
                                                      : Settings::kTurnSteps};
  auto const angle{static_cast<uint8_t>((turned * uint16_t{kQuarterTurn}) /
                                        Settings::kTurnSteps)};
  frame.ClearVoxels();
  internal::DrawTesseract(frame, internal::TesseractTurn{axis_, angle});
}

}  // namespace ledcube

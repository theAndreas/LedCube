// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/HanoiTowers.h"

#include <Utl.h>
#include <stdint.h>
#include <utl/array.h>
#include <utl/attributes.h>
#include <utl/min_max.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/progress.h"
#include "ledcube/graphics/draw.h"

namespace ledcube {
namespace {

using Settings = internal::HanoiTowersSettings;

constexpr uint8_t kDiscs{3u};
constexpr uint8_t kPlaces{3u};
// The least moves for three discs.
constexpr uint8_t kMoves{7u};

// A disc is 2 voxels high and moves over the others above them all.
constexpr uint8_t kHeight{2u};
constexpr uint8_t kAbove{kLedsPerSide - kHeight};
// It is lifted, moved to the other place and let down by a voxel a step.
constexpr uint8_t kSide{kLedsPerSide / 2u};
constexpr internal::Movement kAcross{kAbove, kSide};
constexpr uint8_t kLetDown{kAbove + kSide};
constexpr uint8_t kMoveSteps{kLetDown + kAbove + Settings::kRestSteps};

using Places = utl::array<uint8_t, kDiscs>;

/*
 * The disc that moves on `move`: the smallest on every second one, the next on
 * every second of the others, and the largest on that left.
 */
uint8_t DiscOf(uint8_t move) {
  if ((move % 2u) != 0u) {
    return 0u;
  }
  return ((move % 4u) != 0u) ? uint8_t{1u} : uint8_t{2u};
}

/*
 * The place `disc` moves to from `place`: one on for the smallest and the
 * largest, one back for that between them, each always the same way round,
 * which solves the puzzle.
 */
constexpr uint8_t PlaceAfter(uint8_t place, uint8_t disc) {
  return static_cast<uint8_t>((place + (((disc % 2u) == 0u) ? 1u : 2u)) %
                              kPlaces);
}

// A disc and the place it lies on.
struct Lying {
  uint8_t disc;
  uint8_t place;
};

// The layer of the disc of `lying`, on the larger ones there.
uint8_t LayerOf(Lying lying, Places const& places) {
  uint8_t layer{0u};
  for (auto larger{static_cast<uint8_t>(lying.disc + 1u)}; larger < kDiscs;
       larger++) {
    layer = static_cast<uint8_t>(
        layer + ((places[larger] == lying.place) ? kHeight : 0u));
  }
  return layer;
}

// The corner of `place`, three of the quarters of the floor.
constexpr Voxel CornerOf(uint8_t place) {
  return Voxel{(place == 1u) ? kSide : uint8_t{0u},
               (place == 2u) ? kSide : uint8_t{0u}, 0u};
}

// Lights a box 2 voxels high of `width` along x and y, whose corner is as far
// from that of its quarter at `corner` as `inset` says.
void DrawPart(Frame& frame, Voxel corner, Voxel inset) {
  Voxel const from{static_cast<uint8_t>(corner.x + inset.x),
                   static_cast<uint8_t>(corner.y + inset.y), corner.z};
  Voxel const to{static_cast<uint8_t>((corner.x + (kSide - 1u)) - inset.x),
                 static_cast<uint8_t>((corner.y + (kSide - 1u)) - inset.y),
                 static_cast<uint8_t>(corner.z + (kHeight - 1u))};
  // Cannot fail: each disc lies within the cube.
  utl::Discard(DrawBox(frame, from, to, BoxStyle::kFilled));
}

// Draws `disc` in the quarter at `corner`: 2 x 2 voxels, 4 x 4 without the
// corners, or 4 x 4.
void DrawDisc(Frame& frame, uint8_t disc, Voxel corner) {
  if (disc == 0u) {
    DrawPart(frame, corner, Voxel{1u, 1u, 0u});
  } else if (disc == 1u) {
    DrawPart(frame, corner, Voxel{1u, 0u, 0u});
    DrawPart(frame, corner, Voxel{0u, 1u, 0u});
  } else {
    DrawPart(frame, corner, Voxel{0u, 0u, 0u});
  }
}

// The coordinate `moved` voxels on the way between those of two places.
constexpr uint8_t Between(uint8_t from, uint8_t to, uint8_t moved) {
  return static_cast<uint8_t>(((from * (kSide - moved)) + (to * moved)) /
                              kSide);
}

// The corner of the moving `disc` at `step` of its move.
Voxel CornerOnTheMove(uint8_t disc, uint8_t step, Places const& places) {
  uint8_t const place{places[disc]};
  uint8_t const next{PlaceAfter(place, disc)};
  uint8_t const moved{internal::StepsInto(step, kAcross)};
  Voxel const from{CornerOf(place)};
  Voxel const to{CornerOf(next)};
  uint8_t z{0u};
  if (step < kLetDown) {
    auto const lifted{
        static_cast<uint8_t>(LayerOf(Lying{disc, place}, places) + step)};
    z = utl::Min(lifted, kAbove);
  } else {
    uint8_t const let_down{
        internal::StepsInto(step, internal::Movement{kLetDown, kAbove})};
    auto const lowered{static_cast<uint8_t>(kAbove - let_down)};
    uint8_t const lowest{LayerOf(Lying{disc, next}, places)};
    z = utl::Max(lowered, lowest);
  }
  return Voxel{Between(from.x, to.x, moved), Between(from.y, to.y, moved), z};
}

}  // namespace

HanoiTowers::HanoiTowers(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void HanoiTowers::Step() {
  step_++;
  if (step_ == kMoveSteps) {
    step_ = 0u;
    uint8_t const disc{DiscOf(move_)};
    places_[disc] = PlaceAfter(places_[disc], disc);
    move_ = (move_ == kMoves) ? uint8_t{1u} : static_cast<uint8_t>(move_ + 1u);
  }
}

void HanoiTowers::Draw(Frame& frame) const {
  frame.ClearVoxels();
  uint8_t const moving{DiscOf(move_)};
  for (uint8_t disc{0u}; disc < kDiscs; disc++) {
    if (disc == moving) {
      DrawDisc(frame, disc, CornerOnTheMove(disc, step_, places_));
    } else {
      Voxel corner{CornerOf(places_[disc])};
      corner.z = LayerOf(Lying{disc, places_[disc]}, places_);
      DrawDisc(frame, disc, corner);
    }
  }
}

}  // namespace ledcube

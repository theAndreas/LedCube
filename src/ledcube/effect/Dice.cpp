// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Dice.h"

#include <Utl.h>
#include <stdint.h>
#include <utl/attributes.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/random.h"
#include "ledcube/graphics/draw.h"
#include "ledcube/graphics/point.h"
#include "ledcube/graphics/transform.h"

namespace ledcube {
namespace {

using Settings = internal::DiceSettings;

// A pip's place in the grid of 3 x 3 on a face, 0 to 2 along each of the
// face's two axes, in the order of internal::ToCube().
struct Pip {
  uint8_t u;
  uint8_t v;
};

// The grid starts within the face's edge, at voxel 1, and a pip is 2 voxels
// wide: three of them fill the 6 voxels between the edges.
constexpr uint8_t kFirstPipVoxel{1u};
constexpr uint8_t kPipWidth{2u};

void DrawPip(Frame& frame, Plane face, Pip pip) {
  auto const first_u{
      static_cast<uint8_t>(kFirstPipVoxel + (pip.u * kPipWidth))};
  auto const first_v{
      static_cast<uint8_t>(kFirstPipVoxel + (pip.v * kPipWidth))};
  for (uint_fast8_t du{0u}; du < kPipWidth; du++) {
    for (uint_fast8_t dv{0u}; dv < kPipWidth; dv++) {
      internal::PlaneVoxel const voxel{static_cast<uint8_t>(first_u + du),
                                       static_cast<uint8_t>(first_v + dv)};
      internal::Light(frame, internal::ToCube(face.axis, voxel, face.index),
                      true);
    }
  }
}

/*
 * The pips of a die: the middle one of each odd number; a pair of corners on
 * a diagonal from 2 on, the other pair from 4 on, and the middle of the two
 * sides at 6.
 */
constexpr uint8_t kFirstCornersFrom{2u};
constexpr uint8_t kSecondCornersFrom{4u};
constexpr uint8_t kSidesAt{6u};

void DrawPair(Frame& frame, Plane face, Pip first, Pip second) {
  DrawPip(frame, face, first);
  DrawPip(frame, face, second);
}

// The numbers of the faces opposite each other add up to this.
constexpr uint8_t kOppositeSum{7u};

// Draws `number` on the face at 0 across `axis`, and the rest to 7 on the
// face at 7.
void DrawOppositeFaces(Frame& die, Axis axis, uint8_t number) {
  internal::DrawPips(die, Plane{axis, 0u}, number);
  internal::DrawPips(die, Plane{axis, kLastCoordinate},
                     static_cast<uint8_t>(kOppositeSum - number));
}

// The numbers of the faces at 0 of the die as it lies at the start.
constexpr uint8_t kAtTheFront{2u};
constexpr uint8_t kOnTheLeft{4u};
constexpr uint8_t kAtTheBottom{6u};

// A tumble turns about x or y: about z the number on top would stay.
constexpr uint32_t kTumbleAxes{2u};
constexpr uint32_t kDirections{2u};

}  // namespace

namespace internal {

void DrawPips(Frame& frame, Plane face, uint8_t number) {
  bool const odd{(number % 2u) == 1u};
  if (odd) {
    DrawPip(frame, face, Pip{1u, 1u});
  }
  if (number >= kFirstCornersFrom) {
    DrawPair(frame, face, Pip{0u, 0u}, Pip{2u, 2u});
  }
  if (number >= kSecondCornersFrom) {
    DrawPair(frame, face, Pip{2u, 0u}, Pip{0u, 2u});
  }
  if (number == kSidesAt) {
    DrawPair(frame, face, Pip{0u, 1u}, Pip{2u, 1u});
  }
}

/*
 * The faces at 0 hold 2, 4 and 6 along x, y and z: the front, the left and
 * the bottom. So those at 7 hold 5, 3 and 1, the back, the right and the top,
 * and 1, 2 and 3 meet at the top right of the front.
 */
Frame NewDie() {
  Frame die;
  // Cannot fail: both corners lie within the cube, and the style is named.
  utl::Discard(DrawBox(die, Voxel{0u, 0u, 0u},
                       Voxel{kLastCoordinate, kLastCoordinate, kLastCoordinate},
                       BoxStyle::kEdges));
  DrawOppositeFaces(die, Axis::kX, kAtTheFront);
  DrawOppositeFaces(die, Axis::kY, kOnTheLeft);
  DrawOppositeFaces(die, Axis::kZ, kAtTheBottom);
  return die;
}

uint8_t TurnsOfChance() {
  constexpr uint32_t kCounts{DiceSettings::kMostTurns -
                             DiceSettings::kFewestTurns + 1u};
  return static_cast<uint8_t>(DiceSettings::kFewestTurns +
                              EffectRandom().Below(kCounts));
}

void TumbleOfChance(Frame& die) {
  bool const about_x{EffectRandom().Below(kTumbleAxes) == 0u};
  Axis const axis{about_x ? Axis::kX : Axis::kY};
  bool const clockwise{EffectRandom().Below(kDirections) == 0u};
  RotationDirection const direction{clockwise
                                        ? RotationDirection::kClockwise
                                        : RotationDirection::kCounterclockwise};
  // Cannot fail: the axis and the direction are named.
  utl::Discard(Rotate(die, axis, direction));
}

}  // namespace internal

Dice::Dice(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void Dice::Step() {
  if (!started_) {
    die_ = internal::NewDie();
    turns_left_ = internal::TurnsOfChance();
    pause_ = Settings::kFirstPauseSteps;
    wait_ = pause_;
    started_ = true;
    return;
  }
  if (wait_ == 0u) {
    return;
  }
  wait_--;
  if ((wait_ == 0u) && (turns_left_ > 0u)) {
    internal::TumbleOfChance(die_);
    turns_left_--;
    pause_++;
    wait_ = (turns_left_ > 0u) ? pause_ : Settings::kRestSteps;
  }
}

void Dice::Draw(Frame& frame) const { frame = die_; }

bool Dice::IsDone() const { return started_ && (wait_ == 0u); }

}  // namespace ledcube

// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/SpaceInvaders.h"

#include <Utl.h>
#include <stdint.h>
#include <utl/attributes.h>
#include <utl/bit.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/motion.h"
#include "ledcube/effect/random.h"
#include "ledcube/effect/way.h"
#include "ledcube/graphics/draw.h"

namespace ledcube {
namespace {

using Settings = internal::SpaceInvadersSettings;
using internal::Invaders;

// The invaders, two along x and y in each layer, from one to the next, and
// their side.
constexpr uint8_t kPerSide{2u};
constexpr uint8_t kPerLayer{kPerSide * kPerSide};
constexpr uint8_t kPlacesApart{3u};
constexpr uint8_t kInvaderSide{2u};
constexpr uint8_t kFormationSide{kPlacesApart + kInvaderSide};

constexpr uint8_t kFirstX{1u};
constexpr uint8_t kLowerLayer{5u};
constexpr uint8_t kLayersApart{2u};
static_assert((kLowerLayer + kLayersApart) == kLastCoordinate,
              "the upper invaders start in the top layer");
// How far they go to the right.
constexpr uint8_t kMostOffset{kLedsPerSide - kFormationSide};

// The layer over the barrel of the cannon: a shot starts there, and there an
// invader has landed.
constexpr uint8_t kOverTheCannon{2u};
static_assert(Settings::kStepsToLoad >= (kLedsPerSide - kOverTheCannon),
              "a shot that is gone before the cannon aims anew, so that one "
              "flies at a time and its target lives until it shoots");

constexpr uint8_t kFlashSteps{2u * Settings::kFlashes *
                              Settings::kStepsPerFlashHalf};

// Whether `coordinate` lies in an invader's side from `first` on.
constexpr bool IsBeside(uint8_t first, uint8_t coordinate) {
  return (coordinate >= first) && (coordinate < (first + kInvaderSide));
}

// The first invader alive from `first` on, and from 0 again after the last.
// Pre: one is alive.
uint8_t FirstAlive(Invaders const& invaders, uint8_t first) {
  uint8_t index{first};
  while (!internal::IsAlive(invaders, index)) {
    index = static_cast<uint8_t>((index + 1u) % internal::kInvaders);
  }
  return index;
}

void DrawInvader(Frame& frame, Voxel corner) {
  Voxel const opposite{static_cast<uint8_t>(corner.x + (kInvaderSide - 1u)),
                       static_cast<uint8_t>(corner.y + (kInvaderSide - 1u)),
                       corner.z};
  // Cannot fail: both corners lie within the cube, and the style is named.
  utl::Discard(DrawBox(frame, corner, opposite, BoxStyle::kFilled));
}

// A cross on the ground, as far as the walls let it, and the barrel on it.
void DrawCannon(Frame& frame, Voxel foot) {
  constexpr uint8_t kSides{4u};
  frame.SetVoxel(foot.x, foot.y, 0u);
  frame.SetVoxel(foot.x, foot.y, 1u);
  for (uint_fast8_t way{0u}; way < kSides; way++) {
    Voxel const beside{internal::NextOn(static_cast<uint8_t>(way), foot)};
    if (internal::IsInside(beside)) {
      frame.SetVoxel(beside.x, beside.y, beside.z);
    }
  }
}

}  // namespace

namespace internal {

bool IsAlive(Invaders const& invaders, uint8_t index) {
  return utl::Bit<uint8_t>::ReadBit(invaders.alive, index);
}

Voxel CornerOf(Invaders const& invaders, uint8_t index) {
  auto const right{static_cast<uint8_t>(index % kPerSide)};
  auto const back{static_cast<uint8_t>((index / kPerSide) % kPerSide)};
  auto const up{static_cast<uint8_t>(index / kPerLayer)};
  auto const layer{static_cast<uint8_t>(kLowerLayer + (up * kLayersApart))};
  return Voxel{static_cast<uint8_t>(kFirstX + (back * kPlacesApart)),
               static_cast<uint8_t>(invaders.offset + (right * kPlacesApart)),
               static_cast<uint8_t>(layer - invaders.sunk)};
}

uint8_t InvaderAt(Invaders const& invaders, Voxel voxel) {
  for (uint_fast8_t i{0u}; i < kInvaders; i++) {
    auto const index{static_cast<uint8_t>(i)};
    if (!IsAlive(invaders, index)) {
      continue;
    }
    Voxel const corner{CornerOf(invaders, index)};
    bool const under_it{IsBeside(corner.x, voxel.x) &&
                        IsBeside(corner.y, voxel.y)};
    if (under_it && (corner.z == voxel.z)) {
      return index;
    }
  }
  return kInvaders;
}

void MoveOn(Invaders& invaders) {
  uint8_t const wall{invaders.to_the_right ? kMostOffset : uint8_t{0u}};
  if (invaders.offset == wall) {
    invaders.sunk++;
    invaders.to_the_right = !invaders.to_the_right;
    return;
  }
  invaders.offset = Nearer(invaders.offset, wall);
}

bool HaveLanded(Invaders const& invaders) {
  // The lower layer comes first, so that the first alive is one of the lowest.
  return CornerOf(invaders, FirstAlive(invaders, 0u)).z <= kOverTheCannon;
}

}  // namespace internal

SpaceInvaders::SpaceInvaders(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void SpaceInvaders::Step() {
  if (over_) {
    flash_ = (flash_ > 0u) ? static_cast<uint8_t>(flash_ - 1u) : flash_;
    return;
  }
  stood_++;
  if (stood_ == Settings::kStepsPerMove) {
    internal::MoveOn(invaders_);
    stood_ = 0u;
  }
  MoveShot();
  if ((invaders_.alive == 0u) || internal::HaveLanded(invaders_)) {
    shot_.z = kLedsPerSide;
    flash_ = kFlashSteps;
    over_ = true;
    return;
  }
  MoveCannon();
}

// Darkens the invader that the shot is in, and the shot with it.
void SpaceInvaders::Shoot() {
  uint8_t const hit{internal::InvaderAt(invaders_, shot_)};
  if (hit < internal::kInvaders) {
    invaders_.alive = utl::Bit<uint8_t>::ClearBit(invaders_.alive, hit);
    shot_.z = kLedsPerSide;
  }
}

// The shot hits before it flies on as well, as an invader may have moved into
// it.
void SpaceInvaders::MoveShot() {
  Shoot();
  if (internal::IsInside(shot_)) {
    shot_.z++;
    Shoot();
  }
}

// Moves the cannon a voxel nearer to where it aims, and shoots from there.
void SpaceInvaders::MoveCannon() {
  if (loading_ > 0u) {
    loading_--;
    if (loading_ == 0u) {
      TakeAim();
    }
    return;
  }
  Voxel const corner{internal::CornerOf(invaders_, target_)};
  auto const x{static_cast<uint8_t>(corner.x + aim_x_)};
  auto const y{static_cast<uint8_t>(corner.y + aim_y_)};
  bool const is_under_it{(cannon_.x == x) && (cannon_.y == y)};
  if (is_under_it) {
    shot_ = Voxel{x, y, kOverTheCannon};
    loading_ = Settings::kStepsToLoad;
    return;
  }
  cannon_.x = internal::Nearer(cannon_.x, x);
  cannon_.y = internal::Nearer(cannon_.y, y);
}

// At a voxel of chance of an invader of chance.
void SpaceInvaders::TakeAim() {
  target_ = FirstAlive(invaders_, internal::DrawnBelow(internal::kInvaders));
  aim_x_ = internal::DrawnBelow(kInvaderSide);
  aim_y_ = internal::DrawnBelow(kInvaderSide);
}

void SpaceInvaders::Draw(Frame& frame) const {
  frame.ClearVoxels();
  bool const dark{((flash_ / Settings::kStepsPerFlashHalf) % 2u) != 0u};
  if (dark) {
    return;
  }
  for (uint_fast8_t i{0u}; i < internal::kInvaders; i++) {
    auto const index{static_cast<uint8_t>(i)};
    if (internal::IsAlive(invaders_, index)) {
      DrawInvader(frame, internal::CornerOf(invaders_, index));
    }
  }
  DrawCannon(frame, cannon_);
  if (internal::IsInside(shot_)) {
    frame.SetVoxel(shot_.x, shot_.y, shot_.z);
  }
}

bool SpaceInvaders::IsDone() const { return over_ && (flash_ == 0u); }

}  // namespace ledcube

// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Swarm.h"

#include <Utl.h>
#include <stdint.h>
#include <utl/array.h>
#include <utl/limits.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/random.h"
#include "ledcube/math/clamp.h"

namespace ledcube {
namespace {

using Settings = internal::SwarmSettings;

constexpr uint8_t kAxes{3u};
// The parts of a voxel along an axis, so that the cube is the 256 values of a
// byte.
constexpr uint8_t kPartsPerVoxel{32u};
static_assert((kPartsPerVoxel * kLedsPerSide) ==
                  (utl::numeric_limits<uint8_t>::Max() + 1),
              "the parts of the cube along an axis are those of a byte");
constexpr int16_t kFirstPart{0};
constexpr int16_t kLastPart{utl::numeric_limits<uint8_t>::Max()};
// The first part of the outer voxel at the high end of an axis.
constexpr uint8_t kHighWall{kLastPart + 1 - kPartsPerVoxel};
constexpr uint8_t kMiddleOfAVoxel{kPartsPerVoxel / 2u};
// The voxels a goal lies in along an axis, 1 to 6, a voxel or more from each
// wall.
constexpr uint32_t kGoalVoxels{kLedsPerSide - 2u};
constexpr uint32_t kParts{kLastPart + 1};

// The sum of the places of all boids along an axis fits in 16 bits, and of
// their speeds as well, as the fast types of 16 bits sum them.
static_assert(Settings::kBoids <=
                  (utl::numeric_limits<uint16_t>::Max() / kLastPart),
              "the places of the boids summed in a uint16_t");
static_assert(Settings::kBoids <= (utl::numeric_limits<int16_t>::Max() /
                                   utl::numeric_limits<int8_t>::Max()),
              "the speeds of the boids summed in an int16_t");
// The push of the boids near one summed in an int16_t: each at most half a
// voxel.
static_assert(Settings::kBoids <=
                  (utl::numeric_limits<int16_t>::Max() / kPartsPerVoxel),
              "the push of the boids summed in an int16_t");
// A speed and its turn within an int8_t, and the tail of a boid at its top
// speed within an int16_t.
static_assert(Settings::kTopSpeed <=
                  (utl::numeric_limits<int8_t>::Max() - Settings::kTurn),
              "a speed turned within an int8_t");
static_assert((Settings::kTailSteps >= 0) &&
                  (Settings::kTailSteps <=
                   ((utl::numeric_limits<int16_t>::Max() - kLastPart) /
                    Settings::kTopSpeed)),
              "the tail of a boid within an int16_t");

// The top speed either way, as the type Clamp() takes it.
constexpr int_fast16_t kFastest{Settings::kTopSpeed};
constexpr int_fast16_t kFastestBack{-Settings::kTopSpeed};

// `value` within the top speed either way.
constexpr int_fast16_t AtMostTheTopSpeed(int_fast16_t value) {
  return internal::Clamp<int_fast16_t>(value, kFastestBack, kFastest);
}

// The push back from a wall of a boid at `part` along an axis.
int_fast8_t WallPushAt(uint8_t part) {
  int_fast8_t push{0};
  if (part < kPartsPerVoxel) {
    push = Settings::kWallPush;
  } else if (part >= kHighWall) {
    push = -Settings::kWallPush;
  } else {
    // Between the outer voxels: no wall near.
  }
  return push;
}

// Whether `a` and `b` are less than a voxel apart along each axis.
bool AreNear(internal::SwarmPoint a, internal::SwarmPoint b) {
  for (uint_fast8_t axis{0u}; axis < kAxes; axis++) {
    auto const distance{static_cast<int_fast16_t>(a[axis] - b[axis])};
    bool const near{(distance < kPartsPerVoxel) &&
                    (-distance < kPartsPerVoxel)};
    if (!near) {
      return false;
    }
  }
  return true;
}

// A part away from a boid at `distance` along an axis, or, at the same place,
// toward 0 for the boid `first` of the two and toward 255 for the other.
int_fast8_t PartAway(int_fast16_t distance, bool first) {
  int_fast8_t part{0};
  if (distance > 0) {
    part = 1;
  } else if (distance < 0) {
    part = -1;
  } else {
    part = first ? -1 : 1;
  }
  return part;
}

// The voxel along an axis of `part`, kept within the cube.
uint8_t VoxelOf(int_fast16_t part) {
  return static_cast<uint8_t>(
      internal::Clamp<int_fast16_t>(part, kFirstPart, kLastPart) /
      kPartsPerVoxel);
}

}  // namespace

namespace internal {

Boid BoidOfChance() {
  Boid boid{{{0u, 0u, 0u}}, {{0, 0, 0}}};
  for (uint8_t& part : boid.position) {
    part = static_cast<uint8_t>(EffectRandom().Below(kParts));
  }
  return boid;
}

SwarmPoint GoalOfChance() {
  SwarmPoint goal{{0u, 0u, 0u}};
  for (uint8_t& part : goal) {
    auto const voxel{
        static_cast<uint8_t>(1u + EffectRandom().Below(kGoalVoxels))};
    part = static_cast<uint8_t>((voxel * kPartsPerVoxel) + kMiddleOfAVoxel);
  }
  return goal;
}

Flock FlockOf(Boids const& boids) {
  Flock flock{{{0u, 0u, 0u}}, {{0, 0, 0}}};
  for (uint_fast8_t axis{0u}; axis < kAxes; axis++) {
    uint_fast16_t places{0u};
    int_fast16_t speeds{0};
    for (Boid const& boid : boids) {
      places += boid.position[axis];
      speeds = static_cast<int_fast16_t>(speeds + boid.speed[axis]);
    }
    flock.center[axis] = static_cast<uint8_t>(places / Settings::kBoids);
    flock.heading[axis] = static_cast<int8_t>(speeds / Settings::kBoids);
  }
  return flock;
}

SwarmSpeed AwayFrom(uint8_t index, Boids const& boids) {
  SwarmPoint const position{boids[index].position};
  SwarmSpeed away{{0, 0, 0}};
  for (uint_fast8_t axis{0u}; axis < kAxes; axis++) {
    int_fast16_t push{0};
    for (uint_fast8_t other{0u}; other < Settings::kBoids; other++) {
      SwarmPoint const there{boids[other].position};
      if ((other != index) && AreNear(position, there)) {
        auto const distance{
            static_cast<int_fast16_t>(position[axis] - there[axis])};
        auto const apart{(distance / Settings::kSeparation) +
                         PartAway(distance, index < other)};
        push = static_cast<int_fast16_t>(push + apart);
      }
    }
    away[axis] = static_cast<int8_t>(AtMostTheTopSpeed(push));
  }
  return away;
}

SwarmSpeed Steered(Boid const& boid, Flock const& flock, SwarmPoint goal,
                   SwarmSpeed away) {
  SwarmSpeed speed{{0, 0, 0}};
  for (uint_fast8_t axis{0u}; axis < kAxes; axis++) {
    int_fast16_t const part{boid.position[axis]};
    auto const to_center{static_cast<int_fast16_t>(flock.center[axis] - part)};
    auto const to_goal{static_cast<int_fast16_t>(goal[axis] - part)};
    auto const pull{static_cast<int_fast16_t>(
        (to_center / Settings::kCohesion) + (to_goal / Settings::kGoalPull))};
    auto const push{static_cast<int_fast16_t>(away[axis] +
                                              WallPushAt(boid.position[axis]))};
    auto const wanted{
        static_cast<int_fast16_t>(flock.heading[axis] + pull + push)};
    auto const turn{static_cast<int_fast16_t>(AtMostTheTopSpeed(wanted) -
                                              boid.speed[axis])};
    speed[axis] = static_cast<int8_t>(
        boid.speed[axis] +
        Clamp<int_fast16_t>(turn, -Settings::kTurn, Settings::kTurn));
  }
  return speed;
}

Boid Moved(Boid const& boid) {
  Boid moved{boid};
  for (uint_fast8_t axis{0u}; axis < kAxes; axis++) {
    auto const part{
        static_cast<int_fast16_t>(boid.position[axis] + boid.speed[axis])};
    int_fast16_t const kept{Clamp<int_fast16_t>(part, kFirstPart, kLastPart)};
    moved.position[axis] = static_cast<uint8_t>(kept);
    if (kept != part) {
      moved.speed[axis] = 0;
    }
  }
  return moved;
}

void DrawBoid(Boid const& boid, Frame& frame) {
  utl::array<uint8_t, kAxes> head{{0u, 0u, 0u}};
  utl::array<uint8_t, kAxes> tail{{0u, 0u, 0u}};
  for (uint_fast8_t axis{0u}; axis < kAxes; axis++) {
    int_fast16_t const part{boid.position[axis]};
    auto const behind{static_cast<int_fast16_t>(
        part - (Settings::kTailSteps * boid.speed[axis]))};
    head[axis] = VoxelOf(part);
    tail[axis] = VoxelOf(behind);
  }
  frame.SetVoxel(head[0], head[1], head[2]);
  frame.SetVoxel(tail[0], tail[1], tail[2]);
}

}  // namespace internal

Swarm::Swarm(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void Swarm::Step() {
  if (!started_) {
    for (internal::Boid& boid : boids_) {
      boid = internal::BoidOfChance();
    }
    goal_ = internal::GoalOfChance();
    started_ = true;
    return;
  }
  // Each boid is steered by the places and speeds of the step before: the
  // flock is taken first, and the steering leaves the places; then all move.
  internal::Flock const flock{internal::FlockOf(boids_)};
  for (uint_fast8_t index{0u}; index < Settings::kBoids; index++) {
    auto const nth{static_cast<uint8_t>(index)};
    internal::Boid& boid{boids_[nth]};
    boid.speed =
        internal::Steered(boid, flock, goal_, internal::AwayFrom(nth, boids_));
  }
  for (internal::Boid& boid : boids_) {
    boid = internal::Moved(boid);
  }
  goal_steps_++;
  if (goal_steps_ == Settings::kStepsPerGoal) {
    goal_ = internal::GoalOfChance();
    goal_steps_ = 0u;
  }
}

void Swarm::Draw(Frame& frame) const {
  frame.ClearVoxels();
  if (started_) {
    for (internal::Boid const& boid : boids_) {
      internal::DrawBoid(boid, frame);
    }
  }
}

}  // namespace ledcube

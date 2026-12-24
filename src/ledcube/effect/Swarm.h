// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Swarm, points that fly together as a flock of birds does, drawn to a
 *        goal of chance.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_SWARM_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_SWARM_H_

#include <Utl.h>
#include <stdint.h>
#include <utl/array.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

// A point in the cube, along x, y and z, in parts of a voxel: a voxel is 32
// parts, so that the cube is 0 to 255 along each axis.
using SwarmPoint = utl::array<uint8_t, 3u>;
// A speed along x, y and z, in parts of a voxel a step.
using SwarmSpeed = utl::array<int8_t, 3u>;

// A member of a swarm, a boid, as Craig Reynolds named it.
struct Boid {
  SwarmPoint position;
  SwarmSpeed speed;
};

// The center of a swarm and its mean speed, its heading.
struct Flock {
  SwarmPoint center;
  SwarmSpeed heading;
};

/*
 * The configuration of Swarm: a value is changed here, and the class's block
 * and docs/effects.md with it. A static_assert checks the bound of each value
 * that has one, beside it, or in the source file where the bound needs the
 * constants of that file.
 */
struct SwarmSettings {
  static constexpr uint16_t kMillisecondsPerStep{50u};
  static constexpr uint8_t kBoids{10u};
  static_assert(kBoids > 0u, "a boid at least");
  // The fastest a boid flies along an axis, in parts a step: a quarter of a
  // voxel, 5 voxels a second.
  static constexpr int8_t kTopSpeed{8};
  static_assert(kTopSpeed > 0, "a boid that flies");
  // The most its speed along an axis changes a step, so that it turns in a
  // curve.
  static constexpr int8_t kTurn{1};
  static_assert(kTurn > 0, "a boid that turns");
  // The center of the swarm draws a boid by its distance from it divided by
  // this, the goal by its distance from that divided by this.
  static constexpr int16_t kCohesion{8};
  static_assert(kCohesion > 0, "a division by more than 0");
  static constexpr int16_t kGoalPull{16};
  static_assert(kGoalPull > 0, "a division by more than 0");
  // A boid less than a voxel away along each axis pushes another away by
  // their distance divided by this, and a part more.
  static constexpr int16_t kSeparation{2};
  static_assert(kSeparation > 0, "a division by more than 0");
  // A boid in the outer voxel along an axis is pushed back from that wall by
  // this much speed.
  static constexpr int8_t kWallPush{4};
  static_assert(kWallPush > 0, "a push away from the wall");
  // The goal moves to a new place after so many steps, 3.2 s.
  static constexpr uint8_t kStepsPerGoal{64u};
  static_assert(kStepsPerGoal > 0u, "a goal held for a step at least");
  // The tail of a boid is where it was so many steps before, at the speed it
  // flies now: a voxel behind it at the top speed.
  static constexpr int16_t kTailSteps{4};
};

using Boids = utl::array<Boid, SwarmSettings::kBoids>;

// A boid at rest at a place of chance in the cube; its chance from the
// generator SeedEffects() seeds.
Boid BoidOfChance();

// A goal of chance: the middle of a voxel of chance, a voxel or more from each
// wall; its chance from the generator SeedEffects() seeds.
SwarmPoint GoalOfChance();

// The center of `boids`, the mean of their places, and their mean speed, each
// rounded toward 0.
Flock FlockOf(Boids const& boids);

/*
 * The speed with which the others of `boids` push the boid at `index` away:
 * each that is less than a voxel from it along each axis by its distance
 * divided by SwarmSettings::kSeparation and a part more, so that two near ones
 * always part; along an axis where both are at the same place, the boid of
 * the lower index toward 0 and the other toward 255. All of them at most at
 * the top speed. Pre: `index` is below SwarmSettings::kBoids.
 */
SwarmSpeed AwayFrom(uint8_t index, Boids const& boids);

/*
 * The speed of `boid` a step later: along each axis turned by at most
 * SwarmSettings::kTurn toward the speed it wants, the heading of `flock`, the
 * pull of its center and of `goal`, the push `away` and that of a wall it is
 * near, at most at the top speed.
 */
SwarmSpeed Steered(Boid const& boid, Flock const& flock, SwarmPoint goal,
                   SwarmSpeed away);

// `boid` a step on at its speed, kept within the cube: along an axis where it
// would leave the cube, it stops at the wall.
Boid Moved(Boid const& boid);

// Draws `boid` on `frame`: its voxel, and its tail, the voxel where it was
// SwarmSettings::kTailSteps steps before at its speed, kept within the cube.
void DrawBoid(Boid const& boid, Frame& frame);

}  // namespace internal
/*! \endcond */

/*!
 * \brief A swarm: ten points that fly together as a flock of birds does, drawn
 *        to a goal of chance, on and on.
 *
 * Each point, a boid, flies toward the center of the swarm, as fast and in the
 * direction the others fly on average, and away from one that comes less than
 * a voxel near, as Craig Reynolds' boids do; all are drawn to a goal, which
 * moves to a place of chance every 3.2 s, and pushed back from a wall they
 * come near. A boid flies at most a quarter of a voxel a step of 50 ms along
 * each axis, and turns in a curve. Each shows as its voxel and a tail, the
 * voxel where it was four steps before at its speed now, so that the tail
 * shows a voxel behind it at the top speed. At the first step the
 * boids are at rest at places of chance and gather from there. All in
 * integers. It draws its chance from the generator that SeedEffects() seeds.
 * An animation for a Player. 67 bytes of RAM.
 */
class Swarm {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 50 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit Swarm(uint16_t milliseconds_per_step =
                     internal::SwarmSettings::kMillisecondsPerStep);

  /*!
   * \brief Steers each boid and moves it a step on, and moves the goal once its
   *        time is up; the first step only starts the swarm, so that an effect
   *        that holds it is made when compiling (M-5).
   */
  void Step();

  /*!
   * \brief Draws the boids on `frame`, which it darkens first.
   *
   * \param[in,out] frame The frame to draw on.
   */
  void Draw(Frame& frame) const;

  /*! \brief Returns false: the swarm flies on and on. */
  static constexpr bool IsDone() { return false; }

  /*! \brief Returns the time of a step, as it was made with. */
  uint16_t GetMillisecondsPerStep() const { return milliseconds_per_step_; }

 private:
  internal::Boids boids_{};
  internal::SwarmPoint goal_{};
  // The steps since the goal moved.
  uint8_t goal_steps_{0u};
  // Whether the first step has put the boids at their places.
  bool started_{false};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_SWARM_H_

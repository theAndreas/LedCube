// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/PongTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_PONGFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_PONGFIXTURE_H_

#include <Utl.h>
#include <gtest/gtest.h>
#include <stdint.h>
#include <utl/bit.h>

#include <bitset>
#include <string>

#include "ledcube/Frame.h"
#include "ledcube/effect/Pong.h"
#include "ledcube/effect/random.h"
#include "test/support/frames.h"

namespace ledcube {

// Each test of Pong seeds the effects with 1.
class PongTest : public ::testing::Test {
 protected:
  void SetUp() override { SeedEffects(1u); }
};

// A paddle, a voxel of its face, and whether the paddle covers it.
struct PongCover {
  internal::Paddle paddle;
  internal::FacePlace place;
  bool covered;
};

class PongCoverTest : public ::testing::TestWithParam<PongCover> {};

inline std::string PongCoverName(
    ::testing::TestParamInfo<PongCover> const& info) {
  return "X" + std::to_string(info.param.place.x) + "Z" +
         std::to_string(info.param.place.z);
}

// A paddle, the ball's voxel along x and z, and the paddle a step later.
struct PongFollow {
  internal::Paddle paddle;
  internal::FacePlace ball;
  internal::Paddle followed;
};

class PongFollowTest : public ::testing::TestWithParam<PongFollow> {};

inline std::string PongFollowName(
    ::testing::TestParamInfo<PongFollow> const& info) {
  return "From" + std::to_string(info.param.paddle.x) +
         std::to_string(info.param.paddle.z) + "To" +
         std::to_string(info.param.ball.x) + std::to_string(info.param.ball.z);
}

// The sideways speeds of `draws` draws: each drawn, as bit speed + 8, and the
// draws beyond 3 either way.
struct PongSideways {
  uint16_t drawn;
  uint16_t astray;
};

inline PongSideways SidewaysOf(uint16_t draws) {
  PongSideways result{0u, 0u};
  for (uint16_t i{0u}; i < draws; i++) {
    int8_t const speed{internal::SidewaysOfChance()};
    bool const within{(speed >= -3) && (speed <= 3)};
    if (within) {
      result.drawn = utl::Bit<uint16_t>::SetBit(
          result.drawn, static_cast<uint8_t>(speed + 8));
    } else {
      result.astray++;
    }
  }
  return result;
}

// What `pong` draws after `steps` steps more.
inline Frame DrawnAfter(Pong& pong, uint16_t steps) {
  for (uint16_t i{0u}; i < steps; i++) {
    pong.Step();
  }
  Frame frame;
  pong.Draw(frame);
  return frame;
}

// The voxels lit in the plane at `y`.
inline uint8_t CountLitAtY(Frame const& frame, uint8_t y) {
  uint8_t lit{0u};
  for (uint8_t z{0u}; z < kLedsPerSide; z++) {
    lit = static_cast<uint8_t>(
        lit + std::bitset<kLedsPerSide>{frame.GetVoxelsX(y, z)}.count());
  }
  return lit;
}

// Of `serves` serves of a new Pong each, those toward either face.
struct PongServes {
  uint16_t to_the_left;
  uint16_t to_the_right;
};

inline PongServes ServesOf(uint16_t serves) {
  PongServes result{0u, 0u};
  for (uint16_t i{0u}; i < serves; i++) {
    Pong pong;
    Frame const frame{DrawnAfter(pong, 3u)};
    result.to_the_left =
        static_cast<uint16_t>(result.to_the_left + CountLitAtY(frame, 2u));
    result.to_the_right =
        static_cast<uint16_t>(result.to_the_right + CountLitAtY(frame, 5u));
  }
  return result;
}

// The voxels lit in the middle of the cube, from 3 to 4 along each axis.
inline uint8_t CountLitInTheMiddle(Frame const& frame) {
  uint8_t lit{0u};
  for (uint8_t y{3u}; y <= 4u; y++) {
    for (uint8_t z{3u}; z <= 4u; z++) {
      lit = static_cast<uint8_t>(lit + frame.GetVoxel(3u, y, z) +
                                 frame.GetVoxel(4u, y, z));
    }
  }
  return lit;
}

// The voxels lit between the faces of the paddles, y 1 to 6.
inline uint16_t CountLitBetween(Frame const& frame) {
  uint16_t lit{0u};
  for (uint8_t y{1u}; y < kLastCoordinate; y++) {
    lit = static_cast<uint16_t>(lit + CountLitAtY(frame, y));
  }
  return lit;
}

// Whether a face of a paddle is lit whole, as a miss flashes it.
inline bool IsAFaceLit(Frame const& frame) {
  return (CountLitAtY(frame, 0u) == 64u) ||
         (CountLitAtY(frame, kLastCoordinate) == 64u);
}

/*
 * From the step at which the first miss lights its face: at which of the 13
 * steps a face is lit whole, step s as bit s.
 */
inline uint16_t FlashOfTheFirstMiss(Pong& pong) {
  uint16_t steps{0u};
  while (!IsAFaceLit(DrawnAfter(pong, 1u)) && (steps < 60000u)) {
    steps++;
  }
  uint16_t lit{1u};
  for (uint8_t step{1u}; step < 13u; step++) {
    lit = utl::Bit<uint16_t>::WriteBit(lit, step,
                                       IsAFaceLit(DrawnAfter(pong, 1u)));
  }
  return lit;
}

// The corner of the paddle in the face at `y` of `frame`, its lit voxel
// nearest x 0 and z 0.
inline internal::Paddle PaddleAt(Frame const& frame, uint8_t y) {
  for (uint8_t z{0u}; z < kLedsPerSide; z++) {
    for (uint8_t x{0u}; x < kLedsPerSide; x++) {
      if (frame.GetVoxel(x, y, z) != 0u) {
        return internal::Paddle{x, z};
      }
    }
  }
  return internal::Paddle{kLedsPerSide, kLedsPerSide};
}

// Whether `after` lies more than a voxel from `before` along x or z.
inline bool Jumped(internal::Paddle before, internal::Paddle after) {
  auto const dx{static_cast<int>(after.x) - static_cast<int>(before.x)};
  auto const dz{static_cast<int>(after.z) - static_cast<int>(before.z)};
  return (dx > 1) || (dx < -1) || (dz > 1) || (dz < -1);
}

/*
 * A game of a Pong from its first step until it is done, or given up after
 * 60000 steps: its steps; the misses, the faces lit whole after one not; the
 * misses whose face was not that of the paddle the ball passed; the balls
 * served anew after the flashes of a miss, and those not from the middle; the
 * runs of steps at which the ball showed at one y, the last of them so far,
 * and those not of 2 steps; the steps between the misses at which not one voxel
 * was lit between the faces, the ball; and at which a face did not hold 9
 * voxels, its paddle, or a paddle moved more than a voxel along x or z.
 */
struct PongGame {
  uint16_t steps;
  uint8_t misses;
  uint8_t not_its_face;
  uint8_t served_anew;
  uint8_t not_from_the_middle;
  uint8_t run;
  uint16_t uneven_runs;
  uint16_t not_a_ball;
  uint16_t not_a_paddle;
  uint16_t jumps;
};

// A step of a game: what it showed before and what it shows now.
struct PongStep {
  Frame before;
  Frame now;
};

// Whether `step` is one of a miss's flashes, or the serve after them, where
// no ball flies between the paddles.
inline bool IsFlashing(PongStep const& step) {
  return IsAFaceLit(step.now) || IsAFaceLit(step.before) ||
         (CountLitBetween(step.now) == 0u);
}

// Whether `step` starts the flashes of a miss.
inline bool StartsAMiss(PongStep const& step) {
  return IsAFaceLit(step.now) && !IsAFaceLit(step.before) &&
         (CountLitBetween(step.before) != 0u);
}

// Whether the face `step` lit at a miss is that of the paddle the ball was
// beside before.
inline bool LightsTheFaceItPassed(PongStep const& step) {
  bool const left{(CountLitAtY(step.now, 0u) == 64u) &&
                  (CountLitAtY(step.before, 1u) == 1u)};
  bool const right{(CountLitAtY(step.now, kLastCoordinate) == 64u) &&
                   (CountLitAtY(step.before, kLastCoordinate - 1u) == 1u)};
  return left || right;
}

// Whether `step` serves a ball anew, after the flashes of a miss.
inline bool ServesAnew(PongStep const& step) {
  return (CountLitBetween(step.before) == 0u) &&
         (CountLitBetween(step.now) == 1u);
}

// The y of the ball between the faces of `frame`, or 8 where none is.
inline uint8_t BallY(Frame const& frame) {
  for (uint8_t y{1u}; y < kLastCoordinate; y++) {
    if (CountLitAtY(frame, y) != 0u) {
      return y;
    }
  }
  return kLedsPerSide;
}

// Counts the step of the run of the ball at its y into `game`, and a run that
// `step` ends.
inline void CountRun(PongGame& game, PongStep const& step) {
  uint8_t const before{BallY(step.before)};
  if (BallY(step.now) == before) {
    game.run++;
    return;
  }
  bool const ended{before != kLedsPerSide};
  game.uneven_runs = static_cast<uint16_t>(
      game.uneven_runs + ((ended && (game.run != 2u)) ? 1u : 0u));
  game.run = 1u;
}

// Whether `step` shows the paddles whole, 9 voxels on each face.
inline bool ShowsBothPaddles(PongStep const& step) {
  return (CountLitAtY(step.now, 0u) == 9u) &&
         (CountLitAtY(step.now, kLastCoordinate) == 9u);
}

// Whether a paddle moved more than a voxel along x or z at `step`.
inline bool JumpsAPaddle(PongStep const& step) {
  return Jumped(PaddleAt(step.before, 0u), PaddleAt(step.now, 0u)) ||
         Jumped(PaddleAt(step.before, kLastCoordinate),
                PaddleAt(step.now, kLastCoordinate));
}

// Counts the misses and the serves anew that `step` showed into `game`.
inline void CountMisses(PongGame& game, PongStep const& step) {
  if (StartsAMiss(step)) {
    game.misses++;
    game.not_its_face = static_cast<uint8_t>(
        game.not_its_face + (LightsTheFaceItPassed(step) ? 0u : 1u));
  }
  if (ServesAnew(step)) {
    game.served_anew++;
    game.not_from_the_middle =
        static_cast<uint8_t>(game.not_from_the_middle +
                             ((CountLitInTheMiddle(step.now) == 1u) ? 0u : 1u));
  }
}

// Counts what `step` showed into `game`.
inline void Count(PongGame& game, PongStep const& step) {
  game.steps++;
  CountMisses(game, step);
  CountRun(game, step);
  if (IsFlashing(step)) {
    return;
  }
  game.not_a_paddle = static_cast<uint16_t>(game.not_a_paddle +
                                            (ShowsBothPaddles(step) ? 0u : 1u));
  game.not_a_ball = static_cast<uint16_t>(
      game.not_a_ball + ((CountLitBetween(step.now) == 1u) ? 0u : 1u));
  game.jumps =
      static_cast<uint16_t>(game.jumps + (JumpsAPaddle(step) ? 1u : 0u));
}

inline PongGame GameOf(Pong& pong) {
  PongGame game{1u, 0u, 0u, 0u, 0u, 1u, 0u, 0u, 0u, 0u};
  PongStep step{DrawnAfter(pong, 1u), Frame{}};
  while (!pong.IsDone() && (game.steps < 60000u)) {
    step.now = DrawnAfter(pong, 1u);
    Count(game, step);
    step.before = step.now;
  }
  return game;
}

/*
 * `games` games of a new Pong each: those not done after 3 misses; the misses
 * that lit another face than that of the paddle passed; the balls served anew
 * and those not from the middle; the runs of the ball at one y not of 2
 * steps; the steps at which a game showed not the
 * ball, not the paddles, or a paddle that jumped; and the games done within
 * `fewest` to `most` steps.
 */
struct PongGames {
  uint16_t not_three_misses;
  uint16_t not_its_face;
  uint16_t served_anew;
  uint16_t not_from_the_middle;
  uint16_t uneven_runs;
  uint16_t not_a_ball;
  uint16_t not_a_paddle;
  uint16_t jumps;
  uint16_t within;
};

// The fewest and the most steps of a game counted as within.
struct PongStepsWithin {
  uint16_t fewest;
  uint16_t most;
};

inline PongGames GamesOf(uint16_t games, PongStepsWithin steps) {
  PongGames result{0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u};
  for (uint16_t i{0u}; i < games; i++) {
    Pong pong;
    PongGame const game{GameOf(pong)};
    bool const three{pong.IsDone() && (game.misses == 3u)};
    result.not_three_misses =
        static_cast<uint16_t>(result.not_three_misses + (three ? 0u : 1u));
    result.not_its_face =
        static_cast<uint16_t>(result.not_its_face + game.not_its_face);
    result.served_anew =
        static_cast<uint16_t>(result.served_anew + game.served_anew);
    result.not_from_the_middle = static_cast<uint16_t>(
        result.not_from_the_middle + game.not_from_the_middle);
    result.uneven_runs =
        static_cast<uint16_t>(result.uneven_runs + game.uneven_runs);
    result.not_a_ball =
        static_cast<uint16_t>(result.not_a_ball + game.not_a_ball);
    result.not_a_paddle =
        static_cast<uint16_t>(result.not_a_paddle + game.not_a_paddle);
    result.jumps = static_cast<uint16_t>(result.jumps + game.jumps);
    bool const within{(game.steps >= steps.fewest) &&
                      (game.steps <= steps.most)};
    result.within = static_cast<uint16_t>(result.within + (within ? 1u : 0u));
  }
  return result;
}

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_PONGFIXTURE_H_

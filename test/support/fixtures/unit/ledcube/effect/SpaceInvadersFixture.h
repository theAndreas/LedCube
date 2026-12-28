// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/SpaceInvadersTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_SPACEINVADERSFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_SPACEINVADERSFIXTURE_H_

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/SpaceInvaders.h"
#include "ledcube/effect/random.h"
#include "test/support/frames.h"

namespace ledcube {

// Each test seeds the effects with 1, so that it knows their chance.
class SpaceInvadersTest : public ::testing::Test {
 protected:
  void SetUp() override { SeedEffects(1u); }
};

// The voxels lit above the barrel of the cannon: the invaders and a shot.
inline uint16_t CountAboveTheCannon(Frame const& frame) {
  return static_cast<uint16_t>(CountLit(frame) - CountLitInLayer(frame, 0u) -
                               CountLitInLayer(frame, 1u));
}

// The barrel of the cannon, the one voxel of layer 1.
inline Voxel BarrelOf(Frame const& frame) {
  for (uint8_t y{0u}; y < kLedsPerSide; y++) {
    for (uint8_t x{0u}; x < kLedsPerSide; x++) {
      if (frame.GetVoxel(x, y, 1u) != 0u) {
        return Voxel{x, y, 1u};
      }
    }
  }
  return Voxel{kLedsPerSide, kLedsPerSide, 1u};
}

// Whether `from` and `to` are more than one apart.
inline bool IsJump(uint8_t from, uint8_t to) {
  return ((from + 1) < to) || ((to + 1) < from);
}

// The voxels lit in `before` and dark in `after`.
inline Frame DarkenedFrom(Frame const& before, Frame const& after) {
  Frame darkened;
  for (uint8_t z{0u}; z < kLedsPerSide; z++) {
    for (uint8_t y{0u}; y < kLedsPerSide; y++) {
      for (uint8_t x{0u}; x < kLedsPerSide; x++) {
        bool const gone{(before.GetVoxel(x, y, z) != 0u) &&
                        (after.GetVoxel(x, y, z) == 0u)};
        darkened.WriteVoxel(x, y, z, gone);
      }
    }
  }
  return darkened;
}

/*
 * Whether from `before` to `after`, where nothing moved, the shot and an
 * invader went dark that the shot was not right below: of an invader hit, a
 * voxel lies over the shot's.
 */
inline bool IsHitAstray(Frame const& before, Frame const& after) {
  Frame const darkened{DarkenedFrom(before, after)};
  bool const nothing_moved{CountDiffering(before, after) == CountLit(darkened)};
  bool const is_hit{nothing_moved && (CountLit(darkened) == 5u)};
  return is_hit && (CountColumnsLighting(darkened, 2u, 2u) != 1u);
}

/*
 * A game from its first step to its end, or given up after 1000: its steps,
 * the dark ones, those with another count of voxels than whole invaders and a
 * shot, those at which the cannon moved more than a voxel, and those at which
 * more than an invader and a shot were gone; the hits of an invader the shot
 * was not below; and whether no invader is left.
 */
struct InvaderGame {
  uint16_t steps;
  uint16_t dark;
  uint16_t not_whole;
  uint16_t jumps;
  uint16_t more_than_a_shot;
  uint16_t astray;
  bool won;
};

inline InvaderGame GameOf(SpaceInvaders& effect) {
  InvaderGame game{};
  Frame before;
  effect.Draw(before);
  uint16_t invaders{8u};
  while (!effect.IsDone() && (game.steps < 1000u)) {
    effect.Step();
    game.steps++;
    Frame frame;
    effect.Draw(frame);
    if (CountLit(frame) == 0u) {
      game.dark++;
      continue;
    }
    uint16_t const above{CountAboveTheCannon(frame)};
    auto const left{static_cast<uint16_t>(above / 4u)};
    game.not_whole =
        static_cast<uint16_t>(game.not_whole + (((above % 4u) > 1u) ? 1u : 0u));
    game.astray = static_cast<uint16_t>(game.astray +
                                        (IsHitAstray(before, frame) ? 1u : 0u));
    game.more_than_a_shot = static_cast<uint16_t>(
        game.more_than_a_shot +
        (((left > invaders) || ((left + 1u) < invaders)) ? 1u : 0u));
    invaders = left;
    Voxel const from{BarrelOf(before)};
    Voxel const to{BarrelOf(frame)};
    game.jumps = static_cast<uint16_t>(
        game.jumps +
        ((IsJump(from.x, to.x) || IsJump(from.y, to.y)) ? 1u : 0u));
    before = frame;
  }
  game.won = invaders == 0u;
  return game;
}

// The sums over games with the seeds 1 to `games`, those that did not go dark
// for nine steps at the end, and the fewest and the most steps of one.
struct InvaderGames {
  uint16_t won;
  uint16_t lost;
  uint16_t not_flashing;
  uint16_t not_whole;
  uint16_t jumps;
  uint16_t more_than_a_shot;
  uint16_t astray;
  uint16_t fewest_steps;
  uint16_t most_steps;
};

inline InvaderGames GamesOfInvaders(uint16_t games) {
  InvaderGames all{};
  all.fewest_steps = UINT16_MAX;
  for (uint16_t seed{1u}; seed <= games; seed++) {
    SeedEffects(seed);
    SpaceInvaders effect;
    InvaderGame const game{GameOf(effect)};
    all.won = static_cast<uint16_t>(all.won + (game.won ? 1u : 0u));
    all.lost = static_cast<uint16_t>(all.lost + (game.won ? 0u : 1u));
    all.not_flashing =
        static_cast<uint16_t>(all.not_flashing + ((game.dark == 9u) ? 0u : 1u));
    all.not_whole = static_cast<uint16_t>(all.not_whole + game.not_whole);
    all.astray = static_cast<uint16_t>(all.astray + game.astray);
    all.jumps = static_cast<uint16_t>(all.jumps + game.jumps);
    all.more_than_a_shot =
        static_cast<uint16_t>(all.more_than_a_shot + game.more_than_a_shot);
    all.fewest_steps =
        (game.steps < all.fewest_steps) ? game.steps : all.fewest_steps;
    all.most_steps =
        (game.steps > all.most_steps) ? game.steps : all.most_steps;
  }
  return all;
}

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_SPACEINVADERSFIXTURE_H_

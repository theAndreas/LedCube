// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// A sketch that plays the library's effects: docs/effects.md's "Effects", its
// table and the seed of their chance, and the playlists of the two examples.

#include <Utl.h>
#include <avr/pgmspace.h>
#include <gtest/gtest.h>
#include <stdint.h>
#include <utl/array.h>
#include <utl/attributes.h>
#include <utl/flash_span.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Player.h"
#include "ledcube/animation/Playlist.h"
#include "ledcube/animation/Transition.h"
#include "ledcube/effect/BouncingPlane.h"
#include "ledcube/effect/Crystal.h"
#include "ledcube/effect/Dice.h"
#include "ledcube/effect/Lightning.h"
#include "ledcube/effect/Maze.h"
#include "ledcube/effect/Pipes.h"
#include "ledcube/effect/Pong.h"
#include "ledcube/effect/Rain.h"
#include "ledcube/effect/SettlingSnow.h"
#include "ledcube/effect/SineWave.h"
#include "ledcube/effect/SlidingCubes.h"
#include "ledcube/effect/SpaceInvaders.h"
#include "ledcube/effect/random.h"
#include "test/support/board.h"
#include "test/support/each_effect.h"
#include "test/support/fixtures/component/EffectsFixture.h"
#include "test/support/frames.h"

namespace ledcube {
namespace {

TYPED_TEST_SUITE(EffectsDoneByChanceTest, EffectsDoneByChance);

/*!
 * Test that each effect done after a time of chance, started by a Player,
 * lights a voxel of the cube in a refresh of its first second.
 */
TYPED_TEST(EffectsDoneByChanceTest, LightsTheCubeWithinASecond) {
  Board board;

  Frame const seen{this->template SeenInTheFirstSecond<TypeParam>(board)};

  EXPECT_GT(CountLit(seen), 0u);
}

/*!
 * Test that the seed of the effects' chance decides what Rain shows.
 *
 * - Two boards seeded alike show the same drops over their first second.
 * - A third seeded otherwise shows other drops.
 */
TEST_F(PlayingEffectsTest, ShowsTheSameOfASeedAndOtherOfAnother) {
  Board first;
  Player<Rain> first_player;
  Board again;
  Player<Rain> again_player;
  Board other;
  Player<Rain> other_player;

  SeedEffects(7u);
  Start(first);
  first_player.Start<Rain>();
  Play(first, first_player, 1000u);
  Frame const first_seen{SeenOverARefresh(first)};
  SeedEffects(7u);
  Start(again);
  again_player.Start<Rain>();
  Play(again, again_player, 1000u);
  Frame const again_seen{SeenOverARefresh(again)};
  SeedEffects(8u);
  Start(other);
  other_player.Start<Rain>();
  Play(other, other_player, 1000u);
  Frame const other_seen{SeenOverARefresh(other)};

  EXPECT_GT(CountLit(first_seen), 0u);
  EXPECT_EQ(CountDiffering(first_seen, again_seen), 0u);
  EXPECT_GT(CountDiffering(first_seen, other_seen), 0u);
}

/*!
 * Test that an effect made with a time of a step steps at it: the bouncing
 * plane, made with 30 ms, half its own, is done after half docs/effects.md's
 * 2.6 s.
 *
 * - 50 ms before 1.3 s, the Player's plane is not done.
 * - 50 ms after it, it is.
 */
TEST_F(PlayingEffectsTest, StepsAnEffectAtTheTimeItIsMadeWith) {
  Board board;
  Start(board);
  Player<BouncingPlane> player;
  player.Start<BouncingPlane>(uint16_t{30u});

  Play(board, player, 1250u);
  bool const done_before{player.IsDone()};
  Play(board, player, 100u);

  EXPECT_FALSE(done_before);
  EXPECT_TRUE(player.IsDone());
}

/*!
 * Test that the settling snow, whose end docs/effects.md gives as one of
 * chance, is done within it, at most 30 s, and not before 22 s: seeded with 1,
 * it fills the cube and sinks away in time.
 */
TEST_F(PlayingEffectsTest, SettlesTheSnowWithinTheTimeTheDocumentationGives) {
  Board board;
  Start(board);
  Player<SettlingSnow> player;
  player.Start<SettlingSnow>();

  Play(board, player, 22000u);
  bool const done_before{player.IsDone()};
  Play(board, player, 8000u);

  EXPECT_FALSE(done_before);
  EXPECT_TRUE(player.IsDone());
}

/*!
 * Test that the sliding cubes, whose end docs/effects.md gives as one of
 * chance, are done within it, at most 33 s, and not before 25 s: seeded with 1,
 * they slide 200 times in time.
 */
TEST_F(PlayingEffectsTest, SlidesTheCubesWithinTheTimeTheDocumentationGives) {
  Board board;
  Start(board);
  Player<SlidingCubes> player;
  player.Start<SlidingCubes>();

  Play(board, player, 25000u);
  bool const done_before{player.IsDone()};
  Play(board, player, 8000u);

  EXPECT_FALSE(done_before);
  EXPECT_TRUE(player.IsDone());
}

/*!
 * Test that the die, whose end docs/effects.md gives as one of chance, is done
 * within it, at most 7.55 s, and not before 5.25 s: seeded with 1, it tumbles
 * and rests in time.
 */
TEST_F(PlayingEffectsTest, ThrowsTheDieWithinTheTimeTheDocumentationGives) {
  Board board;
  Start(board);
  Player<Dice> player;
  player.Start<Dice>();

  Play(board, player, 5200u);
  bool const done_before{player.IsDone()};
  Play(board, player, 2400u);

  EXPECT_FALSE(done_before);
  EXPECT_TRUE(player.IsDone());
}

/*!
 * Test that a game of pong, whose end docs/effects.md gives as one of chance,
 * is done within the time it mostly takes, 8 to 53 s: seeded with 1, the third
 * ball is missed in time.
 */
TEST_F(PlayingEffectsTest, PlaysPongWithinTheTimeTheDocumentationGives) {
  Board board;
  Start(board);
  Player<Pong> player;
  player.Start<Pong>();

  Play(board, player, 8000u);
  bool const done_before{player.IsDone()};
  Play(board, player, 45000u);

  EXPECT_FALSE(done_before);
  EXPECT_TRUE(player.IsDone());
}

/*!
 * Test that the crystal, whose end docs/effects.md gives as one of chance, is
 * done within it, at most 16 s, and not before 4 s: seeded with 1, it grows in
 * time.
 */
TEST_F(PlayingEffectsTest, GrowsTheCrystalWithinTheTimeTheDocumentationGives) {
  Board board;
  Start(board);
  Player<Crystal> player;
  player.Start<Crystal>();

  Play(board, player, 4000u);
  bool const done_before{player.IsDone()};
  Play(board, player, 12000u);

  EXPECT_FALSE(done_before);
  EXPECT_TRUE(player.IsDone());
}

/*!
 * Test that the pipes, whose end docs/effects.md gives as one of chance, are
 * done within it, at most 15 s, and not before 11 s: seeded with 1, they fill
 * the cube in time.
 */
TEST_F(PlayingEffectsTest, GrowsThePipesWithinTheTimeTheDocumentationGives) {
  Board board;
  Start(board);
  Player<Pipes> player;
  player.Start<Pipes>();

  Play(board, player, 11000u);
  bool const done_before{player.IsDone()};
  Play(board, player, 4000u);

  EXPECT_FALSE(done_before);
  EXPECT_TRUE(player.IsDone());
}

/*!
 * Test that the maze, whose table gives some 10 to 25 s, as chance has it, is
 * searched within it: seeded with 1, not before 10 s, and by 25 s.
 */
TEST_F(PlayingEffectsTest, SearchesTheMazeWithinTheTimeTheDocumentationGives) {
  Board board;
  Start(board);
  Player<Maze> player;
  player.Start<Maze>();

  Play(board, player, 10000u);
  bool const done_before{player.IsDone()};
  Play(board, player, 15000u);

  EXPECT_FALSE(done_before);
  EXPECT_TRUE(player.IsDone());
}

/*!
 * Test that the space invaders, whose table gives some 4 to 7 s, as chance has
 * it, are over within it: seeded with 1, not before 4 s, and by 7 s.
 */
TEST_F(PlayingEffectsTest, EndsTheInvadersWithinTheTimeTheDocumentationGives) {
  Board board;
  Start(board);
  Player<SpaceInvaders> player;
  player.Start<SpaceInvaders>();

  Play(board, player, 4000u);
  bool const done_before{player.IsDone()};
  Play(board, player, 3000u);

  EXPECT_FALSE(done_before);
  EXPECT_TRUE(player.IsDone());
}

/*!
 * Test that the playlist of examples/Effects, played from its loop(), plays
 * its effects in turn, each after its transition.
 *
 * - 5 s in, after its dissolve of a second, the wave lights each column, a
 *   voxel or two as it moves on in a refresh.
 * - 12 s in, after the wave's 10 s and a wipe of half a second, the plane
 *   that bounces along z lights layer 6 whole, and no other.
 * - 5 s after the entries up to it are left out and the plane is skipped, the
 *   twisted plane at 38 lights a row of each layer, 6 voxels or more.
 * - 5 s after the same up to the marble run at 92, it lights the row of its
 *   track along the front in layer 6.
 */
TEST_F(PlayingEffectsTest, PlaysTheShowOfTheExampleInTurn) {
  // The table of examples/Effects.
  static constexpr utl::array<PlaylistEntry, 168> kEffectsShow PROGMEM{
      {{0u, 10u, 0u, Transition::kDissolve, 10u},
       {1u, 0u, 2u, Transition::kWipeDown, 5u},
       {2u, 0u, 4u, Transition::kDissolve, 5u},
       {3u, 0u, 3u, Transition::kWipeAlongX, 5u},
       {4u, 10u, 0u, Transition::kWipeUp, 8u},
       {5u, 8u, 0u, Transition::kDissolve, 8u},
       {6u, 8u, 0u, Transition::kWipeAlongY, 5u},
       {7u, 0u, 1u, Transition::kDissolve, 10u},
       {8u, 0u, 1u, Transition::kWipeDown, 5u},
       {9u, 0u, 4u, Transition::kGrow, 8u},
       {10u, 10u, 0u, Transition::kWipeDown, 5u},
       {11u, 0u, 1u, Transition::kCut, 0u},
       {12u, 0u, 4u, Transition::kCut, 0u},
       {13u, 0u, 3u, Transition::kWipeDown, 5u},
       {14u, 10u, 0u, Transition::kDissolve, 8u},
       {15u, 0u, 1u, Transition::kDissolve, 5u},
       {16u, 0u, 2u, Transition::kWipeDown, 5u},
       {17u, 10u, 0u, Transition::kWipeUp, 5u},
       {18u, 20u, 0u, Transition::kWipeDown, 5u},
       {19u, 0u, 3u, Transition::kCut, 0u},
       {20u, 0u, 1u, Transition::kSweep, 8u},
       {21u, 0u, 2u, Transition::kWipeAlongX, 5u},
       {22u, 0u, 4u, Transition::kDissolve, 5u},
       {23u, 8u, 0u, Transition::kWipeUp, 5u},
       {24u, 10u, 0u, Transition::kWipeDown, 5u},
       {25u, 0u, 1u, Transition::kPour, 8u},
       {26u, 0u, 1u, Transition::kWipeAlongX, 5u},
       {27u, 10u, 0u, Transition::kWipeUp, 5u},
       {28u, 0u, 1u, Transition::kWipeDown, 5u},
       {29u, 10u, 0u, Transition::kDissolve, 5u},
       {30u, 0u, 1u, Transition::kWipeAslant, 8u},
       {31u, 10u, 0u, Transition::kWipeUp, 5u},
       {32u, 10u, 0u, Transition::kDissolve, 5u},
       {33u, 10u, 0u, Transition::kWipeAlongY, 5u},
       {34u, 10u, 0u, Transition::kWipeAlongX, 5u},
       {35u, 0u, 2u, Transition::kBlocks, 8u},
       {36u, 60u, 1u, Transition::kDissolve, 5u},
       {37u, 8u, 0u, Transition::kShrink, 8u},
       {38u, 8u, 0u, Transition::kDissolve, 5u},
       {39u, 8u, 0u, Transition::kWipeUp, 5u},
       {40u, 0u, 1u, Transition::kGrow, 8u},
       {41u, 8u, 0u, Transition::kWipeAlongX, 5u},
       {42u, 0u, 2u, Transition::kDissolve, 5u},
       {43u, 0u, 1u, Transition::kWipeDown, 5u},
       {44u, 0u, 4u, Transition::kSweep, 8u},
       {45u, 0u, 2u, Transition::kWipeAlongY, 5u},
       {46u, 0u, 3u, Transition::kDissolve, 5u},
       {47u, 0u, 2u, Transition::kWipeUp, 5u},
       {48u, 15u, 0u, Transition::kPour, 8u},
       {49u, 0u, 1u, Transition::kWipeAlongX, 5u},
       {50u, 0u, 3u, Transition::kDissolve, 5u},
       {51u, 0u, 2u, Transition::kWipeDown, 5u},
       {52u, 8u, 0u, Transition::kWipeAslant, 8u},
       {53u, 10u, 0u, Transition::kWipeAlongY, 5u},
       {54u, 8u, 0u, Transition::kDissolve, 5u},
       {55u, 0u, 3u, Transition::kWipeUp, 5u},
       {56u, 0u, 8u, Transition::kBlocks, 8u},
       {57u, 8u, 0u, Transition::kWipeAlongX, 5u},
       {58u, 10u, 0u, Transition::kDissolve, 5u},
       {59u, 10u, 0u, Transition::kWipeDown, 5u},
       {60u, 8u, 0u, Transition::kShrink, 8u},
       {61u, 10u, 0u, Transition::kWipeAlongY, 5u},
       {62u, 10u, 0u, Transition::kDissolve, 5u},
       {63u, 8u, 0u, Transition::kWipeUp, 5u},
       {64u, 10u, 0u, Transition::kGrow, 8u},
       {65u, 0u, 1u, Transition::kWipeAlongX, 5u},
       {66u, 0u, 6u, Transition::kDissolve, 5u},
       {67u, 15u, 0u, Transition::kWipeUp, 5u},
       {68u, 15u, 0u, Transition::kSweep, 8u},
       {69u, 10u, 0u, Transition::kDissolve, 5u},
       {70u, 10u, 0u, Transition::kWipeAlongX, 5u},
       {71u, 10u, 0u, Transition::kPour, 8u},
       {72u, 0u, 2u, Transition::kWipeUp, 5u},
       {73u, 12u, 0u, Transition::kDissolve, 5u},
       {74u, 12u, 0u, Transition::kWipeAslant, 8u},
       {75u, 0u, 1u, Transition::kWipeAlongY, 5u},
       {76u, 0u, 2u, Transition::kDissolve, 5u},
       {77u, 0u, 1u, Transition::kWipeUp, 5u},
       {78u, 20u, 0u, Transition::kBlocks, 8u},
       {79u, 12u, 0u, Transition::kDissolve, 5u},
       {80u, 12u, 0u, Transition::kWipeUp, 5u},
       {81u, 0u, 1u, Transition::kShrink, 8u},
       {82u, 20u, 0u, Transition::kWipeAlongX, 5u},
       {83u, 12u, 0u, Transition::kDissolve, 5u},
       {84u, 20u, 0u, Transition::kWipeUp, 5u},
       {85u, 0u, 1u, Transition::kGrow, 8u},
       {86u, 15u, 0u, Transition::kWipeAlongX, 5u},
       {87u, 16u, 0u, Transition::kDissolve, 5u},
       {88u, 15u, 0u, Transition::kWipeUp, 5u},
       {89u, 0u, 1u, Transition::kSweep, 8u},
       {90u, 15u, 0u, Transition::kWipeAlongY, 5u},
       {91u, 18u, 0u, Transition::kDissolve, 5u},
       {92u, 20u, 0u, Transition::kPour, 8u},
       {93u, 15u, 0u, Transition::kWipeUp, 5u},
       {94u, 0u, 2u, Transition::kDissolve, 5u},
       {95u, 12u, 0u, Transition::kWipeAlongX, 5u},
       {96u, 15u, 0u, Transition::kWipeAslant, 8u},
       {97u, 0u, 2u, Transition::kWipeDown, 5u},
       {98u, 0u, 1u, Transition::kDissolve, 5u},
       {99u, 20u, 0u, Transition::kWipeUp, 5u},
       {100u, 15u, 0u, Transition::kBlocks, 8u},
       {101u, 20u, 0u, Transition::kWipeAlongY, 5u},
       {102u, 20u, 0u, Transition::kDissolve, 5u},
       {103u, 30u, 0u, Transition::kShrink, 8u},
       {104u, 20u, 0u, Transition::kWipeUp, 5u},
       {105u, 0u, 1u, Transition::kDissolve, 5u},
       {106u, 20u, 0u, Transition::kGrow, 8u},
       {107u, 30u, 0u, Transition::kWipeUp, 5u},
       {108u, 0u, 1u, Transition::kDissolve, 5u},
       {109u, 20u, 0u, Transition::kWipeAlongX, 5u},
       {110u, 15u, 0u, Transition::kSweep, 8u},
       {111u, 30u, 0u, Transition::kDissolve, 5u},
       {112u, 12u, 0u, Transition::kWipeUp, 5u},
       {113u, 20u, 0u, Transition::kPour, 8u},
       {114u, 16u, 0u, Transition::kWipeAlongX, 5u},
       {115u, 11u, 0u, Transition::kDissolve, 5u},
       {116u, 20u, 0u, Transition::kWipeAslant, 8u},
       {117u, 15u, 0u, Transition::kWipeDown, 5u},
       {118u, 12u, 0u, Transition::kWipeUp, 5u},
       {119u, 10u, 0u, Transition::kDissolve, 5u},
       {120u, 14u, 0u, Transition::kWipeAlongX, 5u},
       {121u, 16u, 0u, Transition::kBlocks, 8u},
       {122u, 12u, 0u, Transition::kDissolve, 5u},
       {123u, 10u, 0u, Transition::kWipeAlongX, 5u},
       {124u, 24u, 0u, Transition::kWipeUp, 5u},
       {125u, 16u, 0u, Transition::kShrink, 8u},
       {126u, 11u, 0u, Transition::kDissolve, 5u},
       {127u, 16u, 0u, Transition::kWipeDown, 5u},
       {128u, 10u, 0u, Transition::kWipeUp, 5u},
       {129u, 27u, 0u, Transition::kGrow, 8u},
       {130u, 11u, 0u, Transition::kDissolve, 5u},
       {131u, 11u, 0u, Transition::kWipeUp, 5u},
       {132u, 10u, 0u, Transition::kWipeAlongX, 5u},
       {133u, 13u, 0u, Transition::kSweep, 8u},
       {134u, 10u, 0u, Transition::kWipeDown, 5u},
       {135u, 13u, 0u, Transition::kDissolve, 5u},
       {136u, 24u, 0u, Transition::kWipeUp, 5u},
       {137u, 20u, 0u, Transition::kPour, 8u},
       {138u, 21u, 0u, Transition::kWipeUp, 5u},
       {139u, 16u, 0u, Transition::kDissolve, 5u},
       {140u, 12u, 0u, Transition::kWipeDown, 5u},
       {141u, 18u, 0u, Transition::kWipeAlongX, 5u},
       {142u, 21u, 0u, Transition::kWipeUp, 5u},
       {143u, 21u, 0u, Transition::kWipeDown, 5u},
       {144u, 20u, 0u, Transition::kWipeAslant, 8u},
       {145u, 16u, 0u, Transition::kWipeAlongX, 5u},
       {146u, 21u, 0u, Transition::kWipeUp, 5u},
       {147u, 21u, 0u, Transition::kDissolve, 5u},
       {148u, 21u, 0u, Transition::kWipeDown, 5u},
       {149u, 21u, 0u, Transition::kWipeUp, 5u},
       {150u, 19u, 0u, Transition::kWipeDown, 5u},
       {151u, 21u, 0u, Transition::kWipeUp, 5u},
       {152u, 21u, 0u, Transition::kBlocks, 8u},
       {153u, 21u, 0u, Transition::kWipeDown, 5u},
       {154u, 21u, 0u, Transition::kWipeDown, 5u},
       {155u, 21u, 0u, Transition::kWipeUp, 5u},
       {156u, 21u, 0u, Transition::kDissolve, 5u},
       {157u, 21u, 0u, Transition::kWipeDown, 5u},
       {158u, 21u, 0u, Transition::kWipeDown, 5u},
       {159u, 21u, 0u, Transition::kWipeUp, 5u},
       {160u, 21u, 0u, Transition::kShrink, 8u},
       {161u, 21u, 0u, Transition::kWipeDown, 5u},
       {162u, 21u, 0u, Transition::kWipeDown, 5u},
       {163u, 21u, 0u, Transition::kWipeUp, 5u},
       {164u, 11u, 0u, Transition::kDissolve, 10u},
       {165u, 20u, 0u, Transition::kWipeUp, 5u},
       {166u, 15u, 0u, Transition::kDissolve, 5u},
       {167u, 19u, 0u, Transition::kGrow, 8u}}};
  Board board;
  Start(board);
  EffectsShow show{utl::flash_span<PlaylistEntry>{kEffectsShow}};
  show.UseTransitions();
  auto const loop{[&show, &board](uint32_t now) {
    utl::Discard(show.Update(board.cube(), now));
  }};

  board.Run(5000u, loop);
  Frame const wave{SeenOverARefresh(board, loop)};
  board.Run(12000u - board.now(), loop);
  Frame const plane{SeenOverARefresh(board, loop)};
  SkipTo(show, 2u, 38u);
  board.Run(5000u, loop);
  Frame const twisted{SeenOverARefresh(board, loop)};
  SkipTo(show, 39u, 92u);
  board.Run(5000u, loop);
  Frame const marbles{SeenOverARefresh(board, loop)};

  EXPECT_EQ(CountColumnsLighting(wave, 1u, 2u), 64u);
  EXPECT_EQ(LitLayers(plane), 0x40u);
  EXPECT_EQ(CountLit(plane), 64u);
  EXPECT_GE(CountLitInLayer(twisted, 0u), 6u);
  EXPECT_GE(CountLitInLayer(twisted, 3u), 6u);
  EXPECT_EQ(marbles.GetVoxelsY(0u, 6u), 0xFFu);
}

/*!
 * Test that the playlist of examples/FewEffects, played from its loop(), plays
 * its effects in turn, each after its transition.
 *
 * - 5 s in, after its dissolve of a second, the wave lights each column.
 * - 12 s in, after the wave's 10 s and a wipe of half a second, the plane
 *   that bounces along z lights layer 6 whole, and no other.
 * - 2 s after the entries up to the snake are left out and the plane is
 *   skipped, the snake lights its eight voxels, or nine as it moves on in a
 *   refresh.
 */
TEST_F(PlayingEffectsTest, PlaysTheShowOfFewEffectsInTurn) {
  // The table of examples/FewEffects.
  static constexpr utl::array<PlaylistEntry, 8> kFewEffectsShow PROGMEM{
      {{0u, 10u, 0u, Transition::kDissolve, 10u},
       {1u, 0u, 2u, Transition::kWipeDown, 5u},
       {2u, 0u, 4u, Transition::kDissolve, 5u},
       {3u, 8u, 0u, Transition::kWipeAlongY, 5u},
       {4u, 10u, 0u, Transition::kWipeDown, 5u},
       {5u, 0u, 4u, Transition::kDissolve, 5u},
       {6u, 0u, 6u, Transition::kDissolve, 5u},
       {7u, 15u, 0u, Transition::kWipeUp, 5u}}};
  Board board;
  Start(board);
  FewEffectsShow show{utl::flash_span<PlaylistEntry>{kFewEffectsShow}};
  show.UseTransitions();

  Play(board, show, 5000u);
  Frame const wave{PlayAndSee(board, show, Board::kMillisecondsPerRefresh)};
  Play(board, show, 12000u - board.now());
  Frame const plane{PlayAndSee(board, show, Board::kMillisecondsPerRefresh)};
  SkipTo(show, 2u, 7u);
  Play(board, show, 2000u);
  Frame const snake{PlayAndSee(board, show, Board::kMillisecondsPerRefresh)};

  EXPECT_EQ(CountColumnsLighting(wave, 1u, 2u), 64u);
  EXPECT_EQ(LitLayers(plane), 0x40u);
  EXPECT_EQ(CountLit(plane), 64u);
  EXPECT_GE(CountLit(snake), 8u);
  EXPECT_LE(CountLit(snake), 9u);
}

/*!
 * Test that an entry of two runs of Lightning, 0.5 s each, before the wave
 * starts its effect anew for the second run, as docs/effects.md's "an effect
 * that is done ... starts anew for the entry's next run" says.
 *
 * - In its second run, from 0.5 s to 1 s, the cube shows a bolt from the
 *   top layer to the bottom one, in fewer than half the columns, where the
 *   wave lights each.
 * - From 1 s on, the wave lights each column.
 */
TEST_F(PlayingEffectsTest, StartsAnEffectAnewForTheNextRunOfItsEntry) {
  static constexpr utl::array<PlaylistEntry, 2> kTwoStrikesThenTheWave PROGMEM{
      {{0u, 0u, 2u}, {1u, 1u, 0u}}};
  Board board;
  Start(board);
  Playlist<Lightning, SineWave> show{
      utl::flash_span<PlaylistEntry>{kTwoStrikesThenTheWave}};

  Play(board, show, 500u);
  Frame const second_strike{PlayAndSee(board, show, 450u)};
  Play(board, show, 1100u - board.now());
  Frame const wave{PlayAndSee(board, show, Board::kMillisecondsPerRefresh)};

  EXPECT_EQ(LitLayers(second_strike), 0xFFu);
  EXPECT_LT(CountColumnsLighting(second_strike, 1u, 8u), 32u);
  EXPECT_EQ(CountColumnsLighting(wave, 1u, 2u), 64u);
}

}  // namespace
}  // namespace ledcube

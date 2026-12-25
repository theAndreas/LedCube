// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*
 * A sketch that plays animations one after another by a Playlist:
 * docs/effects.md's "Animations", its table of entries, Shuffle(), the
 * favourites and the transitions.
 */

#include "ledcube/animation/Playlist.h"

#include <Utl.h>
#include <avr/pgmspace.h>
#include <gtest/gtest.h>
#include <stdint.h>
#include <utl/array.h>
#include <utl/attributes.h>
#include <utl/bit.h>
#include <utl/flash_span.h>
#include <utl/status.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Transition.h"
#include "test/support/board.h"
#include "test/support/fixtures/component/PlaylistFixture.h"
#include "test/support/frames.h"

namespace ledcube {
namespace {

/*!
 * Test that a table of two entries, a second each, played from loop(), plays
 * them in turn and then the first again.
 *
 * - In the first second the cube shows the first entry's layer.
 * - In the next the second's.
 * - After the last it plays the first again.
 */
TEST_F(PlaylistTest, PlaysItsEntriesInTurnAndFromTheFirstAgain) {
  Board board;
  Start(board);
  // The layers 0 and 1, a second each.
  static constexpr utl::array<PlaylistEntry, 2> kTwoInTurn PROGMEM{
      {{0u, 1u, 0u}, {1u, 1u, 0u}}};
  LayerPlaylist playlist{utl::flash_span<PlaylistEntry>{kTwoInTurn}};
  auto const loop{[&playlist, &board](uint32_t now) {
    utl::Discard(playlist.Update(board.cube(), now));
  }};

  board.Run(500u, loop);
  Frame const first{SeenOverARefresh(board, loop)};
  board.Run(1000u - Board::kMillisecondsPerRefresh, loop);
  Frame const second{SeenOverARefresh(board, loop)};
  board.Run(1000u - Board::kMillisecondsPerRefresh, loop);
  Frame const first_again{SeenOverARefresh(board, loop)};

  EXPECT_EQ(LitLayers(first), 0x01u);
  EXPECT_EQ(LitLayers(second), 0x02u);
  EXPECT_EQ(LitLayers(first_again), 0x01u);
}

/*!
 * Test that Shuffle() on a table of the layers 0 to 3, a second each, seeded
 * 42, plays each entry once a round, each round in another order.
 *
 * - The first round shows each layer once, 3, 2, 1, 0, not the table's order.
 * - The second shows each once again, 3, 2, 0, 1: in another order, and not
 *   starting with the layer the first ended with.
 */
TEST_F(PlaylistTest, ShufflesEachEntryOnceARoundInAnotherOrder) {
  static constexpr utl::array<PlaylistEntry, 4> kFourInTurn PROGMEM{
      {{0u, 1u, 0u}, {1u, 1u, 0u}, {2u, 1u, 0u}, {3u, 1u, 0u}}};
  Board board;
  Start(board);
  LayerPlaylist playlist{utl::flash_span<PlaylistEntry>{kFourInTurn}};
  ASSERT_EQ(playlist.Shuffle(42u), utl::Status::Ok());

  utl::array<uint8_t, 8> const shown{LayersEachSecond(board, playlist)};

  EXPECT_EQ(shown, (utl::array<uint8_t, 8>{{0x08u, 0x04u, 0x02u, 0x01u, 0x08u,
                                            0x04u, 0x01u, 0x02u}}));
}

/*!
 * Test that a table of the layers 0 to 3, a second each, with entry 1 left out
 * by SetFavourite(), plays the layers 0, 2 and 3 in turn, and never 1.
 */
TEST_F(PlaylistTest, PlaysItsFavouritesAlone) {
  static constexpr utl::array<PlaylistEntry, 4> kFourInTurn PROGMEM{
      {{0u, 1u, 0u}, {1u, 1u, 0u}, {2u, 1u, 0u}, {3u, 1u, 0u}}};
  Board board;
  Start(board);
  LayerPlaylist playlist{utl::flash_span<PlaylistEntry>{kFourInTurn}};
  ASSERT_EQ(playlist.SetFavourite(1u, false), utl::Status::Ok());

  utl::array<uint8_t, 8> const shown{LayersEachSecond(board, playlist)};

  EXPECT_EQ(shown, (utl::array<uint8_t, 8>{{0x01u, 0x04u, 0x08u, 0x01u, 0x04u,
                                            0x08u, 0x01u, 0x04u}}));
}

/*!
 * Test that a dissolve of a second into the whole cube, after a second of
 * the bottom layer, lights the cube voxel by voxel, not a layer at a time.
 *
 * - Halfway through, the cube shows more than the layer and less than all,
 *   and the top layer in part: voxel by voxel, not a layer at a time.
 * - Once it is over, the cube is lit whole.
 */
TEST_F(PlaylistTest, DissolvesIntoTheNextEntryVoxelByVoxel) {
  Board board;
  Start(board);
  // The layer 0 for a second, then the whole cube after a dissolve of 1 s.
  static constexpr utl::array<PlaylistEntry, 2> kDissolveIntoAllLit PROGMEM{
      {{0u, 1u, 0u}, {1u, 9u, 0u, Transition::kDissolve, 10u}}};
  IntoAllLitPlaylist playlist{
      utl::flash_span<PlaylistEntry>{kDissolveIntoAllLit}};
  playlist.UseTransitions();
  auto const loop{[&playlist, &board](uint32_t now) {
    utl::Discard(playlist.Update(board.cube(), now));
  }};

  board.Run(1500u, loop);
  Frame const halfway{SeenOverARefresh(board, loop)};
  board.Run(600u, loop);
  Frame const over{SeenOverARefresh(board, loop)};

  EXPECT_GT(CountLit(halfway), 64u);
  EXPECT_LT(CountLit(halfway), 512u);
  EXPECT_GT(CountLitInLayer(halfway, 7u), 0u);
  EXPECT_LT(CountLitInLayer(halfway, 7u), 64u);
  EXPECT_EQ(CountLit(over), 512u);
}

/*!
 * Test that a wipe down of 0.8 s into the whole cube, after a second of the
 * bottom layer, lights the cube layer by layer from the top.
 *
 * - Halfway through, the cube shows the top layers lit and the layer above
 *   the bottom dark.
 * - Once it is over, the cube is lit whole.
 */
TEST_F(PlaylistTest, WipesDownIntoTheNextEntryLayerByLayer) {
  Board board;
  Start(board);
  // The layer 0 for a second, then the whole cube after a wipe down of
  // 0.8 s, a layer each 0.1 s.
  static constexpr utl::array<PlaylistEntry, 2> kWipeDownIntoAllLit PROGMEM{
      {{0u, 1u, 0u}, {1u, 9u, 0u, Transition::kWipeDown, 8u}}};
  IntoAllLitPlaylist playlist{
      utl::flash_span<PlaylistEntry>{kWipeDownIntoAllLit}};
  playlist.UseTransitions();
  auto const loop{[&playlist, &board](uint32_t now) {
    utl::Discard(playlist.Update(board.cube(), now));
  }};

  board.Run(1450u, loop);
  Frame const halfway{SeenOverARefresh(board, loop)};
  board.Run(500u, loop);
  Frame const over{SeenOverARefresh(board, loop)};

  EXPECT_EQ(utl::Bit<uint8_t>::ReadBitGroup(LitLayers(halfway), 0xC0u), 0xC0u);
  EXPECT_FALSE(utl::Bit<uint8_t>::ReadBit(LitLayers(halfway), 1u));
  EXPECT_EQ(CountLit(over), 512u);
}

/*!
 * Test that an entry of a wipe down of 0.8 s into the whole cube for a
 * second, after a second of the bottom layer, counts its second from the end
 * of the wipe.
 *
 * - At 2.7 s, 0.9 s after the wipe, the cube is still lit whole.
 * - At 2.9 s the playlist has cut back into the bottom layer.
 */
TEST_F(PlaylistTest, CountsTheSecondsOfAnEntryFromTheEndOfItsTransition) {
  static constexpr utl::array<PlaylistEntry, 2> kWipeDownIntoAllLit PROGMEM{
      {{0u, 1u, 0u}, {1u, 1u, 0u, Transition::kWipeDown, 8u}}};
  Board board;
  Start(board);
  IntoAllLitPlaylist playlist{
      utl::flash_span<PlaylistEntry>{kWipeDownIntoAllLit}};
  playlist.UseTransitions();
  auto const loop{[&playlist, &board](uint32_t now) {
    utl::Discard(playlist.Update(board.cube(), now));
  }};

  board.Run(2700u, loop);
  Frame const before_its_end{SeenOverARefresh(board, loop)};
  board.Run(2900u - board.now(), loop);
  Frame const after_its_end{SeenOverARefresh(board, loop)};

  EXPECT_EQ(CountLit(before_its_end), 512u);
  EXPECT_EQ(LitLayers(after_its_end), 0x01u);
}

/*!
 * Test that a playlist whose sketch never calls UseTransitions() cuts into
 * an entry that names a wipe down, the cube lit whole just after the second
 * of the bottom layer.
 */
TEST_F(PlaylistTest, CutsIntoEachEntryWithoutUseTransitions) {
  static constexpr utl::array<PlaylistEntry, 2> kWipeDownIntoAllLit PROGMEM{
      {{0u, 1u, 0u}, {1u, 9u, 0u, Transition::kWipeDown, 8u}}};
  Board board;
  Start(board);
  IntoAllLitPlaylist playlist{
      utl::flash_span<PlaylistEntry>{kWipeDownIntoAllLit}};
  auto const loop{[&playlist, &board](uint32_t now) {
    utl::Discard(playlist.Update(board.cube(), now));
  }};

  board.Run(1050u, loop);
  Frame const after_the_cut{SeenOverARefresh(board, loop)};

  EXPECT_EQ(CountLit(after_the_cut), 512u);
}

/*!
 * Test that an entry that runs an animation to its end twice, 0.3 s a run,
 * its seconds 0 for no limit, ends after its second run, before an entry of
 * layer 1.
 *
 * - At 0.45 s, in its second run, the cube shows its layer 0.
 * - At 0.75 s, after both, the cube shows the next entry's layer 1.
 */
TEST_F(PlaylistTest, EndsAnEntryAfterItsRuns) {
  // Lights the layer 0, a step each 100 ms; done after its third, 0.3 s.
  class ThreeStepsOfLayer0 {
   public:
    void Step() { steps_++; }
    void Draw(Frame& frame) const {
      frame.ClearVoxels();
      utl::Discard(frame.SetPlane(Plane{Axis::kZ, layer_}));
    }
    [[nodiscard]] bool IsDone() const { return steps_ == 3u; }
    [[nodiscard]] static uint16_t GetMillisecondsPerStep() { return 100u; }

   private:
    uint8_t layer_{0u};
    uint8_t steps_{0u};
  };
  static constexpr utl::array<PlaylistEntry, 2> kTwoRunsThenLayer1 PROGMEM{
      {{0u, 0u, 2u}, {1u, 1u, 0u}}};
  Board board;
  Start(board);
  Playlist<ThreeStepsOfLayer0, Layer<1>> playlist{
      utl::flash_span<PlaylistEntry>{kTwoRunsThenLayer1}};
  auto const loop{[&playlist, &board](uint32_t now) {
    utl::Discard(playlist.Update(board.cube(), now));
  }};

  board.Run(450u, loop);
  Frame const second_run{SeenOverARefresh(board, loop)};
  board.Run(750u - board.now(), loop);
  Frame const next_entry{SeenOverARefresh(board, loop)};

  EXPECT_EQ(LitLayers(second_run), 0x01u);
  EXPECT_EQ(LitLayers(next_entry), 0x02u);
}

}  // namespace
}  // namespace ledcube

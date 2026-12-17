// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/FallingBlocks.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/FallingBlocksFixture.h"

namespace ledcube {
namespace {

/*!
 * Test that it has, where the compiler checks it, the members a Player calls,
 * of the types Animation.h names.
 */
TEST_F(FallingBlocksTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<FallingBlocks>::kValue,
                "FallingBlocks is an animation a Player can play");
}

/*!
 * Test that before the first step, at which the first block appears, a frame
 * lit in full is drawn dark.
 */
TEST_F(FallingBlocksTest, StartsDark) {
  FallingBlocks const blocks;
  Frame frame;
  frame.SetVoxels();

  blocks.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(0, 7), 0x00u);
  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0x00u);
}

/*!
 * Test that at the first step of seed 1 an L of three cells of 2 x 2 voxels,
 * (1, 0), (1, 1) and (2, 1), appears in the top layer.
 */
TEST_F(FallingBlocksTest, LetsTheFirstBlockAppearAtTheTop) {
  FallingBlocks blocks;
  StepBy(blocks, 1u);
  Frame frame;

  blocks.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(0, 7), 0x0Cu);
  EXPECT_EQ(frame.GetVoxelsXFast(1, 7), 0x0Cu);
  EXPECT_EQ(frame.GetVoxelsXFast(2, 7), 0x3Cu);
  EXPECT_EQ(frame.GetVoxelsXFast(0, 6), 0x00u);
}

/*!
 * Test that at the second step of seed 1 the L is a layer lower.
 */
TEST_F(FallingBlocksTest, LetsABlockFallALayerAStep) {
  FallingBlocks blocks;
  StepBy(blocks, 2u);
  Frame frame;

  blocks.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(0, 6), 0x0Cu);
  EXPECT_EQ(frame.GetVoxelsXFast(0, 7), 0x00u);
}

/*!
 * Test that at step 8 of seed 1 the L lands on the floor.
 */
TEST_F(FallingBlocksTest, LetsABlockLandOnTheFloor) {
  FallingBlocks blocks;
  StepBy(blocks, 8u);
  Frame frame;

  blocks.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0x0Cu);
  EXPECT_EQ(frame.GetVoxelsXFast(2, 0), 0x3Cu);
  EXPECT_EQ(frame.GetVoxelsXFast(0, 1), 0x00u);
}

/*!
 * Test that at step 9 of seed 1 the L stays settled on the floor, and the next
 * block, a bar of two, is at the top.
 */
TEST_F(FallingBlocksTest, KeepsALandedBlockAndLetsTheNextAppear) {
  FallingBlocks blocks;
  StepBy(blocks, 9u);
  Frame frame;

  blocks.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0x0Cu);
  EXPECT_EQ(frame.GetVoxelsXFast(4, 7), 0x0Fu);
}

/*!
 * Test that at step 16 of seed 1 the bar of two has landed beside the L, at
 * (0, 2) and (1, 2).
 */
TEST_F(FallingBlocksTest, LetsTheNextBlockLandBesideIt) {
  FallingBlocks blocks;
  StepBy(blocks, 16u);
  Frame frame;

  blocks.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(4, 0), 0x0Fu);
  EXPECT_EQ(frame.GetVoxelsXFast(4, 1), 0x00u);
  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0x0Cu);
}

/*!
 * Test that a block falls where it may, as one in eight does, not as low as any
 * can: at step 32 of seed 1 the block that appeared at step 25 has settled in
 * layer 1 over a gap at the cell (3, 2).
 */
TEST_F(FallingBlocksTest, LetsABlockFallWhereItMayNowAndThen) {
  FallingBlocks blocks;
  StepBy(blocks, 32u);
  Frame frame;

  blocks.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(2, 1), 0x30u);
  EXPECT_EQ(frame.GetVoxelsXFast(4, 1), 0xF0u);
  // The gap beneath the cell (3, 2).
  EXPECT_EQ(frame.GetVoxelsXFast(4, 0), 0x3Fu);
}

/*!
 * Test that at step 164 of seed 1, the last before layer 2 fills, the layer is
 * drawn as it is, before it flashes.
 */
TEST_F(FallingBlocksTest, ShowsTheLayerBeforeItFills) {
  FallingBlocks blocks;
  StepBy(blocks, 164u);
  Frame frame;

  blocks.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(0, 2), 0xFFu);
}

/*!
 * Test that at step 165 of seed 1, at which layer 2 fills, it flashes, dark
 * first, the layer below lit.
 */
TEST_F(FallingBlocksTest, DarkensAFullLayerFirst) {
  FallingBlocks blocks;
  StepBy(blocks, 165u);
  Frame frame;

  blocks.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(0, 2), 0x00u);
  EXPECT_EQ(frame.GetVoxelsXFast(0, 1), 0xFFu);
}

/*!
 * Test that at step 166 of seed 1, the second of the flash, the full layer is
 * lit.
 */
TEST_F(FallingBlocksTest, LightsAFullLayerAgain) {
  FallingBlocks blocks;
  StepBy(blocks, 166u);
  Frame frame;

  blocks.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(0, 2), 0xFFu);
}

/*!
 * Test that at step 167 of seed 1, the third of the flash, the full layer is
 * dark again.
 */
TEST_F(FallingBlocksTest, DarkensAFullLayerOnceMore) {
  FallingBlocks blocks;
  StepBy(blocks, 167u);
  Frame frame;

  blocks.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(0, 2), 0x00u);
}

/*!
 * Test that at step 168 of seed 1, the end of the flash, layer 2 is taken away
 * and the layers below are kept.
 */
TEST_F(FallingBlocksTest, TakesAFullLayerAway) {
  FallingBlocks blocks;
  StepBy(blocks, 168u);
  Frame frame;

  blocks.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(0, 2), 0x00u);
  EXPECT_EQ(frame.GetVoxelsXFast(0, 1), 0xFFu);
  EXPECT_EQ(frame.GetVoxelsXFast(6, 1), 0x3Fu);
}

/*!
 * Test that at step 168 of seed 1 the next block appears at the top, in the
 * step that takes the layer away.
 */
TEST_F(FallingBlocksTest, LetsTheNextBlockAppearOnceTheLayerIsGone) {
  FallingBlocks blocks;
  StepBy(blocks, 168u);
  Frame frame;

  blocks.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(6, 7), 0xC0u);
  EXPECT_EQ(frame.GetVoxelsXFast(0, 7), 0x00u);
}

/*!
 * Test that the layers above a full floor drop into its place once it is gone,
 * at step 287 of seed 1.
 *
 * - The floor filled at step 284.
 * - The cells (2, 0), (3, 0), (2, 1) and (3, 1) of layer 1 have dropped into
 *   it.
 */
TEST_F(FallingBlocksTest, LetsTheLayersAboveDropIntoTheFloor) {
  FallingBlocks blocks;
  StepBy(blocks, 287u);
  Frame frame;

  blocks.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0xF0u);
  EXPECT_EQ(frame.GetVoxelsXFast(2, 0), 0xF0u);
  EXPECT_EQ(frame.GetVoxelsXFast(4, 0), 0x00u);
  EXPECT_EQ(frame.GetVoxelsXFast(0, 1), 0x00u);
  EXPECT_EQ(frame.GetVoxelsXFast(2, 1), 0x00u);
}

/*!
 * Test that a full top layer, with no layer above to drop into its place, is
 * taken away as well, at step 1024 of seed 1.
 *
 * - The top layer filled and flashed from step 1021.
 * - Once it is gone, the layer below stays.
 * - The next block appears at (1, 0).
 */
TEST_F(FallingBlocksTest, TakesAFullTopLayerAway) {
  FallingBlocks blocks;
  StepBy(blocks, 1024u);
  Frame frame;

  blocks.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(0, 7), 0x0Cu);
  EXPECT_EQ(frame.GetVoxelsXFast(2, 7), 0x00u);
  EXPECT_EQ(frame.GetVoxelsXFast(6, 7), 0x00u);
  EXPECT_EQ(frame.GetVoxelsXFast(0, 6), 0x03u);
  EXPECT_EQ(frame.GetVoxelsXFast(6, 6), 0xFFu);
}

/*!
 * Test that the game goes on where the stack reaches the top, at step 974 of
 * seed 1.
 *
 * - Two blocks have settled in the top layer, at (0, 1) and at (1, 1) and
 *   (1, 2).
 * - The next appears beside them, at (0, 3) and (1, 3).
 */
TEST_F(FallingBlocksTest, LetsABlockInBesideTheStackInTheTopLayer) {
  FallingBlocks blocks;
  StepBy(blocks, 974u);
  Frame frame;

  blocks.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(0, 7), 0x00u);
  EXPECT_EQ(frame.GetVoxelsXFast(2, 7), 0x0Fu);
  EXPECT_EQ(frame.GetVoxelsXFast(4, 7), 0x0Cu);
  EXPECT_EQ(frame.GetVoxelsXFast(6, 7), 0x0Fu);
}

/*!
 * Test that the game plays on and on, never done: its end is the Playlist's
 * seconds.
 */
TEST(FallingBlocksNeverDoneTest, IsNeverDone) {
  static_assert(!FallingBlocks::IsDone(), "the game plays on and on");
  EXPECT_FALSE(FallingBlocks::IsDone());
}

/*!
 * Test that a step takes 60 ms, also where the compiler computes it.
 */
TEST(FallingBlocksNeverDoneTest, StepsEach60Milliseconds) {
  static_assert(FallingBlocks::GetMillisecondsPerStep() == 60u, "60 ms");
  EXPECT_EQ(FallingBlocks::GetMillisecondsPerStep(), 60u);
}

}  // namespace
}  // namespace ledcube

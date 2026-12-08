// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/FallingBlocks.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "ledcube/effect/random.h"

namespace ledcube {
namespace {

static_assert(internal::IsAnimation<FallingBlocks>::kValue,
              "FallingBlocks is an animation a Player can play");

void StepBy(FallingBlocks& blocks, uint16_t steps) {
  for (uint16_t i{0u}; i < steps; i++) {
    blocks.Step();
  }
}

// Each test seeds the effects with 1. The first block is an L of three cells,
// (1, 0), (1, 1) and (2, 1), which lands on the floor at step 8; the second a
// bar of two, (0, 2) and (1, 2), which appears as the first settles at step
// 9. The block that appears at step 25 falls where it may and settles at step
// 32 in layer 1, over a gap at the cell (3, 2). Layer 2 fills at step 165.
class FallingBlocksTest : public ::testing::Test {
 protected:
  void SetUp() override { SeedEffects(1u); }
};

TEST_F(FallingBlocksTest, StartsDark) {
  FallingBlocks const blocks;
  Frame frame;
  frame.SetVoxels();

  blocks.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(0, 7), 0x00u);
  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0x00u);
}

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

TEST_F(FallingBlocksTest, LetsABlockFallALayerAStep) {
  FallingBlocks blocks;
  StepBy(blocks, 2u);
  Frame frame;

  blocks.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(0, 6), 0x0Cu);
  EXPECT_EQ(frame.GetVoxelsXFast(0, 7), 0x00u);
}

TEST_F(FallingBlocksTest, LetsABlockLandOnTheFloor) {
  FallingBlocks blocks;
  StepBy(blocks, 8u);
  Frame frame;

  blocks.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0x0Cu);
  EXPECT_EQ(frame.GetVoxelsXFast(2, 0), 0x3Cu);
  EXPECT_EQ(frame.GetVoxelsXFast(0, 1), 0x00u);
}

TEST_F(FallingBlocksTest, KeepsALandedBlockAndLetsTheNextAppear) {
  FallingBlocks blocks;
  StepBy(blocks, 9u);
  Frame frame;

  blocks.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0x0Cu);
  EXPECT_EQ(frame.GetVoxelsXFast(4, 7), 0x0Fu);
}

TEST_F(FallingBlocksTest, LetsTheNextBlockLandBesideIt) {
  FallingBlocks blocks;
  StepBy(blocks, 16u);
  Frame frame;

  blocks.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(4, 0), 0x0Fu);
  EXPECT_EQ(frame.GetVoxelsXFast(4, 1), 0x00u);
  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0x0Cu);
}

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

TEST_F(FallingBlocksTest, ShowsTheLayerBeforeItFills) {
  FallingBlocks blocks;
  StepBy(blocks, 164u);
  Frame frame;

  blocks.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(0, 2), 0xFFu);
}

TEST_F(FallingBlocksTest, DarkensAFullLayerFirst) {
  FallingBlocks blocks;
  StepBy(blocks, 165u);
  Frame frame;

  blocks.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(0, 2), 0x00u);
  EXPECT_EQ(frame.GetVoxelsXFast(0, 1), 0xFFu);
}

TEST_F(FallingBlocksTest, LightsAFullLayerAgain) {
  FallingBlocks blocks;
  StepBy(blocks, 166u);
  Frame frame;

  blocks.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(0, 2), 0xFFu);
}

TEST_F(FallingBlocksTest, DarkensAFullLayerOnceMore) {
  FallingBlocks blocks;
  StepBy(blocks, 167u);
  Frame frame;

  blocks.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(0, 2), 0x00u);
}

TEST_F(FallingBlocksTest, TakesAFullLayerAway) {
  FallingBlocks blocks;
  StepBy(blocks, 168u);
  Frame frame;

  blocks.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(0, 2), 0x00u);
  EXPECT_EQ(frame.GetVoxelsXFast(0, 1), 0xFFu);
  EXPECT_EQ(frame.GetVoxelsXFast(6, 1), 0x3Fu);
}

TEST_F(FallingBlocksTest, LetsTheNextBlockAppearOnceTheLayerIsGone) {
  FallingBlocks blocks;
  StepBy(blocks, 168u);
  Frame frame;

  blocks.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(6, 7), 0xC0u);
  EXPECT_EQ(frame.GetVoxelsXFast(0, 7), 0x00u);
}

// At step 284 the floor fills, under the cells (2, 0), (3, 0), (2, 1) and
// (3, 1) of layer 1, which drop into its place once it is gone.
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

// At step 1021 the top layer fills and flashes; once it is gone, the layer
// below stays, and the next block appears at (1, 0).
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

// At step 974 a block settles in the top layer, at (0, 1), (1, 1) and
// (1, 2), and the next appears beside it, at (0, 3) and (1, 3): the stack
// reaches the top, and the game goes on.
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

TEST(FallingBlocksNeverDoneTest, IsNeverDone) {
  static_assert(!FallingBlocks::IsDone(), "the game plays on and on");
  EXPECT_FALSE(FallingBlocks::IsDone());
}

TEST(FallingBlocksNeverDoneTest, StepsEach60Milliseconds) {
  static_assert(FallingBlocks::GetMillisecondsPerStep() == 60u, "60 ms");
  EXPECT_EQ(FallingBlocks::GetMillisecondsPerStep(), 60u);
}

}  // namespace
}  // namespace ledcube

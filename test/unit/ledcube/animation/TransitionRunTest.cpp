// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/animation/TransitionRun.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Transition.h"

namespace ledcube::internal {
namespace {

constexpr uint32_t kStart{1000u};
// 1 s, in tenths.
constexpr uint8_t kOneSecond{10u};

// The voxels lit in `frame`.
uint16_t CountLit(Frame const& frame) {
  uint16_t lit{0u};
  for (uint8_t z{0u}; z < kLedsPerSide; z++) {
    for (uint8_t y{0u}; y < kLedsPerSide; y++) {
      for (uint8_t x{0u}; x < kLedsPerSide; x++) {
        lit = static_cast<uint16_t>(lit + frame.GetVoxelFast(x, y, z));
      }
    }
  }
  return lit;
}

Frame AllLit() {
  Frame frame;
  frame.SetVoxels();
  return frame;
}

TEST(TransitionRunTest, DoesNotRunForACut) {
  TransitionRun run;

  run.Start(kStart, Transition::kCut, kOneSecond);

  EXPECT_FALSE(run.IsRunning());
}

TEST(TransitionRunTest, DoesNotRunForNoTime) {
  TransitionRun run;

  run.Start(kStart, Transition::kDissolve, 0u);

  EXPECT_FALSE(run.IsRunning());
}

TEST(TransitionRunTest, RunsOnceStarted) {
  TransitionRun run;

  run.Start(kStart, Transition::kDissolve, kOneSecond);

  EXPECT_TRUE(run.IsRunning());
}

TEST(TransitionRunTest, DissolvesNothingAtItsStart) {
  TransitionRun run;
  run.Start(kStart, Transition::kDissolve, kOneSecond);
  Frame frame;

  run.Apply(frame, AllLit(), kStart);

  EXPECT_EQ(CountLit(frame), 0u);
}

TEST(TransitionRunTest, DissolvesHalfTheVoxelsHalfwayThrough) {
  TransitionRun run;
  run.Start(kStart, Transition::kDissolve, kOneSecond);
  Frame frame;

  run.Apply(frame, AllLit(), kStart + 500u);

  EXPECT_EQ(CountLit(frame), 256u);
}

TEST(TransitionRunTest, DissolvesEveryVoxelOnceAtItsEnd) {
  TransitionRun run;
  run.Start(kStart, Transition::kDissolve, kOneSecond);
  Frame frame;
  run.Apply(frame, AllLit(), kStart + 300u);
  run.Apply(frame, AllLit(), kStart + 700u);

  run.Apply(frame, AllLit(), kStart + 1000u);

  EXPECT_EQ(CountLit(frame), 512u);
}

// A voxel it took over once is not taken over again: what the frame holds
// there by then stays.
TEST(TransitionRunTest, TakesEachVoxelOverOnce) {
  TransitionRun run;
  run.Start(kStart, Transition::kDissolve, kOneSecond);
  Frame frame;
  run.Apply(frame, AllLit(), kStart + 500u);
  frame.ClearVoxels();

  run.Apply(frame, AllLit(), kStart + 1000u);

  EXPECT_EQ(CountLit(frame), 256u);
}

TEST(TransitionRunTest, EndsOnceItTookEveryVoxelOver) {
  TransitionRun run;
  run.Start(kStart, Transition::kDissolve, kOneSecond);
  Frame frame;

  run.Apply(frame, AllLit(), kStart + 1000u);

  EXPECT_FALSE(run.IsRunning());
}

TEST(TransitionRunTest, KeepsTheVoxelsItHasNotReached) {
  TransitionRun run;
  run.Start(kStart, Transition::kDissolve, kOneSecond);
  Frame frame;
  frame.SetVoxels();

  run.Apply(frame, Frame{}, kStart + 250u);

  EXPECT_EQ(CountLit(frame), 384u);
}

TEST(TransitionRunTest, CountsItsTimeAcrossTheClocksOverflow) {
  TransitionRun run;
  run.Start(0xFFFFFE0Cu, Transition::kDissolve, kOneSecond);
  Frame frame;

  run.Apply(frame, AllLit(), 0x000001F4u);

  EXPECT_EQ(CountLit(frame), 512u);
}

TEST(TransitionRunTest, WipesTheTopLayerFirstDown) {
  TransitionRun run;
  run.Start(kStart, Transition::kWipeDown, 8u);
  Frame frame;

  run.Apply(frame, AllLit(), kStart + 100u);

  EXPECT_EQ(frame.GetVoxelsZFast(4, 4), 0x80u);
}

TEST(TransitionRunTest, WipesTheBottomLayerFirstUp) {
  TransitionRun run;
  run.Start(kStart, Transition::kWipeUp, 8u);
  Frame frame;

  run.Apply(frame, AllLit(), kStart + 100u);

  EXPECT_EQ(frame.GetVoxelsZFast(4, 4), 0x01u);
}

TEST(TransitionRunTest, WipesThePlaneAtXZeroFirstAlongX) {
  TransitionRun run;
  run.Start(kStart, Transition::kWipeAlongX, 8u);
  Frame frame;

  run.Apply(frame, AllLit(), kStart + 100u);

  EXPECT_EQ(frame.GetVoxelsXFast(4, 4), 0x01u);
}

TEST(TransitionRunTest, WipesThePlaneAtYZeroFirstAlongY) {
  TransitionRun run;
  run.Start(kStart, Transition::kWipeAlongY, 8u);
  Frame frame;

  run.Apply(frame, AllLit(), kStart + 100u);

  EXPECT_EQ(frame.GetVoxelsYFast(4, 4), 0x01u);
}

TEST(TransitionRunTest, WipesEveryPlaneAtItsEnd) {
  TransitionRun run;
  run.Start(kStart, Transition::kWipeDown, 8u);
  Frame frame;

  run.Apply(frame, AllLit(), kStart + 800u);

  EXPECT_EQ(CountLit(frame), 512u);
}

// A value cast from a number names no transition: it is a cut.
TEST(TransitionRunTest, DoesNotRunForATransitionNoEnumeratorNames) {
  TransitionRun run;

  run.Start(kStart, static_cast<Transition>(99u), kOneSecond);

  EXPECT_FALSE(run.IsRunning());
}

// The LFSR's order from 1: 1, then 272, the voxel at x 0, y 2 and z 4.
TEST(TransitionRunTest, DissolvesTheVoxelsInTheLfsrsOrder) {
  TransitionRun run;
  run.Start(kStart, Transition::kDissolve, kOneSecond);
  Frame frame;

  run.Apply(frame, AllLit(), kStart + 4u);

  EXPECT_EQ(CountLit(frame), 2u);
  EXPECT_EQ(frame.GetVoxelFast(1, 0, 0), 1u);
  EXPECT_EQ(frame.GetVoxelFast(0, 2, 4), 1u);
}

TEST(TransitionRunTest, DissolvesTheVoxelZeroLast) {
  TransitionRun run;
  run.Start(kStart, Transition::kDissolve, kOneSecond);
  Frame frame;

  run.Apply(frame, AllLit(), kStart + 999u);

  EXPECT_EQ(CountLit(frame), 511u);
  EXPECT_EQ(frame.GetVoxelFast(0, 0, 0), 0u);
}

TEST(TransitionRunTest, DissolvesInTheShortestTimeHalfInHalfOfIt) {
  TransitionRun run;
  run.Start(kStart, Transition::kDissolve, 1u);
  Frame frame;

  run.Apply(frame, AllLit(), kStart + 50u);

  EXPECT_EQ(CountLit(frame), 256u);
}

TEST(TransitionRunTest, DissolvesInTheLongestTimeTheLastVoxelAtItsEnd) {
  TransitionRun run;
  run.Start(kStart, Transition::kDissolve, 255u);
  Frame frame;
  run.Apply(frame, AllLit(), kStart + 25499u);
  ASSERT_EQ(CountLit(frame), 511u);

  run.Apply(frame, AllLit(), kStart + 25500u);

  EXPECT_EQ(CountLit(frame), 512u);
}

TEST(TransitionRunTest, WipesDownTheLayerBelowNext) {
  TransitionRun run;
  run.Start(kStart, Transition::kWipeDown, 8u);
  Frame frame;

  run.Apply(frame, AllLit(), kStart + 200u);

  EXPECT_EQ(frame.GetVoxelsZFast(4, 4), 0xC0u);
}

TEST(TransitionRunTest, WipesUpTheLayerAboveNext) {
  TransitionRun run;
  run.Start(kStart, Transition::kWipeUp, 8u);
  Frame frame;

  run.Apply(frame, AllLit(), kStart + 200u);

  EXPECT_EQ(frame.GetVoxelsZFast(4, 4), 0x03u);
}

TEST(TransitionRunTest, WipesAlongXThePlaneAtXOneNext) {
  TransitionRun run;
  run.Start(kStart, Transition::kWipeAlongX, 8u);
  Frame frame;

  run.Apply(frame, AllLit(), kStart + 200u);

  EXPECT_EQ(frame.GetVoxelsXFast(4, 4), 0x03u);
}

TEST(TransitionRunTest, WipesAlongYThePlaneAtYOneNext) {
  TransitionRun run;
  run.Start(kStart, Transition::kWipeAlongY, 8u);
  Frame frame;

  run.Apply(frame, AllLit(), kStart + 200u);

  EXPECT_EQ(frame.GetVoxelsYFast(4, 4), 0x03u);
}

// Started again halfway through, a dissolve takes over from its first voxel.
TEST(TransitionRunTest, DissolvesFromItsFirstVoxelWhenStartedAgain) {
  TransitionRun run;
  run.Start(kStart, Transition::kDissolve, kOneSecond);
  Frame before;
  run.Apply(before, AllLit(), kStart + 500u);
  run.Start(kStart + 500u, Transition::kDissolve, kOneSecond);
  Frame frame;

  run.Apply(frame, AllLit(), kStart + 504u);

  EXPECT_EQ(CountLit(frame), 2u);
  EXPECT_EQ(frame.GetVoxelFast(1, 0, 0), 1u);
  EXPECT_EQ(frame.GetVoxelFast(0, 2, 4), 1u);
}

}  // namespace
}  // namespace ledcube::internal

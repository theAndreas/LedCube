// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Helix.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"

namespace ledcube {
namespace {

static_assert(internal::IsAnimation<Helix>::kValue,
              "Helix is an animation a Player can play");

void StepBy(Helix& helix, uint8_t steps) {
  for (uint8_t i{0u}; i < steps; i++) {
    helix.Step();
  }
}

// In layer 0 the two strands lie at (7, 4) and (0, 4), opposite.
TEST(HelixTest, StartsWithTheStrandsOppositeAtTheBottom) {
  Helix const helix;
  Frame frame;

  helix.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(4, 0), 0x81u);
}

// Two layers up, a quarter turn on: (4, 7) and (4, 0).
TEST(HelixTest, TwistsAQuarterTurnEachTwoLayers) {
  Helix const helix;
  Frame frame;

  helix.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsYFast(4, 2), 0x81u);
}

TEST(HelixTest, LightsTwoVoxelsALayer) {
  Helix const helix;
  Frame frame;
  frame.SetVoxels();

  helix.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(4, 4), 0x81u);
  EXPECT_EQ(frame.GetVoxelsXFast(3, 4), 0x00u);
}

// 16 steps, a quarter turn: the bottom layer as layer 2 was.
TEST(HelixTest, TurnsAQuarterIn16Steps) {
  Helix helix;
  StepBy(helix, 16u);
  Frame frame;

  helix.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsYFast(4, 0), 0x81u);
}

TEST(HelixTest, IsNeverDone) {
  static_assert(!Helix::IsDone(), "a helix runs on");
  EXPECT_FALSE(Helix::IsDone());
}

TEST(HelixTest, StepsEach30Milliseconds) {
  static_assert(Helix::GetMillisecondsPerStep() == 30u, "30 ms");
  EXPECT_EQ(Helix::GetMillisecondsPerStep(), 30u);
}

}  // namespace
}  // namespace ledcube

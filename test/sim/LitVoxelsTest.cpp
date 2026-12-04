// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "sim/LitVoxels.h"

#include <gtest/gtest.h>

#include "ledcube/Frame.h"
#include "sim/Hc595Chain.h"

namespace ledcube::sim {
namespace {

TEST(LitVoxelsTest, ShowsNothingBeforeALatch) {
  LitVoxels lit;

  Frame const seen{lit.Look()};

  EXPECT_EQ(seen.GetVoxelsXFast(0, 0), 0x00);
  EXPECT_EQ(seen.GetVoxelsXFast(7, 7), 0x00);
}

TEST(LitVoxelsTest, LightsTheRowsOfTheLayerLatched) {
  LitVoxels lit;

  lit.Latch(Bytes{0x20, 0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80});

  Frame const seen{lit.Look()};
  EXPECT_EQ(seen.GetVoxelsXFast(0, 5), 0x03);
  EXPECT_EQ(seen.GetVoxelsXFast(7, 5), 0x80);
  EXPECT_EQ(seen.GetVoxelsXFast(0, 4), 0x00);
  EXPECT_EQ(seen.GetVoxelsXFast(0, 6), 0x00);
}

TEST(LitVoxelsTest, LightsEveryLayerTheLayerByteNames) {
  LitVoxels lit;

  lit.Latch(Bytes{0x81, 0x00, 0x00, 0x00, 0x18, 0x00, 0x00, 0x00, 0x00});

  Frame const seen{lit.Look()};
  EXPECT_EQ(seen.GetVoxelsXFast(3, 0), 0x18);
  EXPECT_EQ(seen.GetVoxelsXFast(3, 7), 0x18);
  EXPECT_EQ(seen.GetVoxelsXFast(3, 1), 0x00);
}

TEST(LitVoxelsTest, ShowsTheLastLatchOfALayer) {
  LitVoxels lit;
  lit.Latch(Bytes{0x04, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00});

  lit.Latch(Bytes{0x04, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00});

  EXPECT_EQ(lit.Look().GetVoxelsXFast(0, 2), 0x01);
}

TEST(LitVoxelsTest, KeepsALayerLitThroughALatchOfNoLayer) {
  LitVoxels lit;
  lit.Latch(Bytes{0x02, 0x00, 0x42, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00});

  lit.Latch(Bytes{0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00});

  EXPECT_EQ(lit.Look().GetVoxelsXFast(1, 1), 0x42);
}

TEST(LitVoxelsTest, DarkensALayerNotLatchedSinceTheLastLook) {
  LitVoxels lit;
  lit.Latch(Bytes{0x08, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0});
  lit.Latch(Bytes{0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0F});
  Frame const first{lit.Look()};

  Frame const second{lit.Look()};

  EXPECT_EQ(first.GetVoxelsXFast(7, 3), 0xF0);
  EXPECT_EQ(second.GetVoxelsXFast(7, 3), 0x00);
}

TEST(LitVoxelsTest, KeepsTheLayerTheChainStillHoldsLit) {
  LitVoxels lit;
  lit.Latch(Bytes{0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0F});
  Frame const first{lit.Look()};

  Frame const second{lit.Look()};

  EXPECT_EQ(first.GetVoxelsXFast(7, 4), 0x0F);
  EXPECT_EQ(second.GetVoxelsXFast(7, 4), 0x0F);
}

TEST(LitVoxelsTest, DarkensALayerOnceTheChainHoldsNoLayer) {
  LitVoxels lit;
  lit.Latch(Bytes{0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0F});
  lit.Latch(Bytes{0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00});
  Frame const first{lit.Look()};

  Frame const second{lit.Look()};

  EXPECT_EQ(first.GetVoxelsXFast(7, 4), 0x0F);
  EXPECT_EQ(second.GetVoxelsXFast(7, 4), 0x00);
}

TEST(LitVoxelsTest, IgnoresALatchShorterThanTheChain) {
  LitVoxels lit;

  lit.Latch(Bytes{0x01, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF});

  EXPECT_EQ(lit.Look().GetVoxelsXFast(0, 0), 0x00);
}

TEST(LitVoxelsTest, KeepsWhatTheChainHoldsThroughALatchOfAnotherLength) {
  LitVoxels lit;
  lit.Latch(Bytes{0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0F});
  lit.Latch(Bytes{0x00, 0x00});
  Frame const first{lit.Look()};

  Frame const second{lit.Look()};

  EXPECT_EQ(first.GetVoxelsXFast(7, 4), 0x0F);
  EXPECT_EQ(second.GetVoxelsXFast(7, 4), 0x0F);
}

TEST(LitVoxelsTest, IgnoresALatchLongerThanTheChain) {
  LitVoxels lit;

  lit.Latch(Bytes{0x01, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF});

  EXPECT_EQ(lit.Look().GetVoxelsXFast(0, 0), 0x00);
}

}  // namespace
}  // namespace ledcube::sim

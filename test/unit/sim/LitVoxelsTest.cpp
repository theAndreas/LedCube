// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "sim/LitVoxels.h"

#include <gtest/gtest.h>

#include "ledcube/Frame.h"
#include "sim/Hc595Chain.h"

namespace ledcube::sim {
namespace {

// Tests a look before any latch, at the first and the last row of the cube.
TEST(LitVoxelsTest, ShowsNothingBeforeALatch) {
  LitVoxels lit;

  Frame const seen{lit.Look()};

  EXPECT_EQ(seen.GetVoxelsXFast(0, 0), 0x00);
  EXPECT_EQ(seen.GetVoxelsXFast(7, 7), 0x00);
}

// Tests a latch of layer 5 with its first and last row lit, and the layers
// on both sides of it, which stay dark.
TEST(LitVoxelsTest, LightsTheRowsOfTheLayerLatched) {
  LitVoxels lit;

  lit.Latch(Bytes{0x20, 0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80});

  Frame const seen{lit.Look()};
  EXPECT_EQ(seen.GetVoxelsXFast(0, 5), 0x03);
  EXPECT_EQ(seen.GetVoxelsXFast(7, 5), 0x80);
  EXPECT_EQ(seen.GetVoxelsXFast(0, 4), 0x00);
  EXPECT_EQ(seen.GetVoxelsXFast(0, 6), 0x00);
}

// Tests a byte of the layers that names layers 0 and 7 at once, which light
// the same row, and layer 1 between them, which stays dark.
TEST(LitVoxelsTest, LightsEveryLayerTheLayerByteNames) {
  LitVoxels lit;

  lit.Latch(Bytes{0x81, 0x00, 0x00, 0x00, 0x18, 0x00, 0x00, 0x00, 0x00});

  Frame const seen{lit.Look()};
  EXPECT_EQ(seen.GetVoxelsXFast(3, 0), 0x18);
  EXPECT_EQ(seen.GetVoxelsXFast(3, 7), 0x18);
  EXPECT_EQ(seen.GetVoxelsXFast(3, 1), 0x00);
}

// Tests two latches of layer 2 before a look, the second with fewer voxels
// lit: the layer looks as the second lit it.
TEST(LitVoxelsTest, ShowsTheLastLatchOfALayer) {
  LitVoxels lit;
  lit.Latch(Bytes{0x04, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00});

  lit.Latch(Bytes{0x04, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00});

  EXPECT_EQ(lit.Look().GetVoxelsXFast(0, 2), 0x01);
}

// Tests layer 1 followed by a latch of zeros, as the library darkens the
// chain between two layers against ghosting.
TEST(LitVoxelsTest, KeepsALayerLitThroughALatchOfNoLayer) {
  LitVoxels lit;
  lit.Latch(Bytes{0x02, 0x00, 0x42, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00});

  lit.Latch(Bytes{0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00});

  EXPECT_EQ(lit.Look().GetVoxelsXFast(1, 1), 0x42);
}

// Tests layer 3 lit before the first look and layer 4 left in the chain:
// the second look sees layer 3 dark.
TEST(LitVoxelsTest, DarkensALayerNotLatchedSinceTheLastLook) {
  LitVoxels lit;
  lit.Latch(Bytes{0x08, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0});
  lit.Latch(Bytes{0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0F});
  Frame const first{lit.Look()};

  Frame const second{lit.Look()};

  EXPECT_EQ(first.GetVoxelsXFast(7, 3), 0xF0);
  EXPECT_EQ(second.GetVoxelsXFast(7, 3), 0x00);
}

// Tests two looks after one latch of layer 4, as a refresh that hangs keeps
// that layer in the chain.
TEST(LitVoxelsTest, KeepsTheLayerTheChainStillHoldsLit) {
  LitVoxels lit;
  lit.Latch(Bytes{0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0F});
  Frame const first{lit.Look()};

  Frame const second{lit.Look()};

  EXPECT_EQ(first.GetVoxelsXFast(7, 4), 0x0F);
  EXPECT_EQ(second.GetVoxelsXFast(7, 4), 0x0F);
}

// Tests layer 4 and then zeros latched, as a cube that stops: the first look
// still sees the layer, the second no more.
TEST(LitVoxelsTest, DarkensALayerOnceTheChainHoldsNoLayer) {
  LitVoxels lit;
  lit.Latch(Bytes{0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0F});
  lit.Latch(Bytes{0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00});
  Frame const first{lit.Look()};

  Frame const second{lit.Look()};

  EXPECT_EQ(first.GetVoxelsXFast(7, 4), 0x0F);
  EXPECT_EQ(second.GetVoxelsXFast(7, 4), 0x00);
}

// Tests a latch of 8 bytes, one short of the chain's 9, which lights nothing.
TEST(LitVoxelsTest, IgnoresALatchShorterThanTheChain) {
  LitVoxels lit;

  lit.Latch(Bytes{0x01, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF});

  EXPECT_EQ(lit.Look().GetVoxelsXFast(0, 0), 0x00);
}

// Tests layer 4 and then a latch of 2 bytes, which leaves layer 4 held by
// the chain for the second look.
TEST(LitVoxelsTest, KeepsWhatTheChainHoldsThroughALatchOfAnotherLength) {
  LitVoxels lit;
  lit.Latch(Bytes{0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0F});
  lit.Latch(Bytes{0x00, 0x00});
  Frame const first{lit.Look()};

  Frame const second{lit.Look()};

  EXPECT_EQ(first.GetVoxelsXFast(7, 4), 0x0F);
  EXPECT_EQ(second.GetVoxelsXFast(7, 4), 0x0F);
}

// Tests a latch of 10 bytes, one beyond the chain's 9, which lights nothing.
TEST(LitVoxelsTest, IgnoresALatchLongerThanTheChain) {
  LitVoxels lit;

  lit.Latch(Bytes{0x01, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF});

  EXPECT_EQ(lit.Look().GetVoxelsXFast(0, 0), 0x00);
}

}  // namespace
}  // namespace ledcube::sim

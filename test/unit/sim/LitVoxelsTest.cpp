// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "sim/LitVoxels.h"

#include <gtest/gtest.h>

#include "ledcube/Frame.h"
#include "sim/Hc595Chain.h"

namespace ledcube::sim {
namespace {

/*!
 * Test that a look before any latch sees the first and the last row of the
 * cube dark.
 */
TEST(LitVoxelsTest, ShowsNothingBeforeALatch) {
  LitVoxels lit;

  Frame const seen{lit.Look()};

  EXPECT_EQ(seen.GetVoxelsXFast(0, 0), 0x00);
  EXPECT_EQ(seen.GetVoxelsXFast(7, 7), 0x00);
}

/*!
 * Test that a latch of layer 5 with its first and last row lit lights those
 * rows, and the layers on both sides of it stay dark.
 */
TEST(LitVoxelsTest, LightsTheRowsOfTheLayerLatched) {
  LitVoxels lit;

  lit.Latch(Bytes{0x20, 0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80});

  Frame const seen{lit.Look()};
  EXPECT_EQ(seen.GetVoxelsXFast(0, 5), 0x03);
  EXPECT_EQ(seen.GetVoxelsXFast(7, 5), 0x80);
  EXPECT_EQ(seen.GetVoxelsXFast(0, 4), 0x00);
  EXPECT_EQ(seen.GetVoxelsXFast(0, 6), 0x00);
}

/*!
 * Test that a byte of the layers that names layers 0 and 7 at once lights
 * the same row in both, and layer 1 between them stays dark.
 */
TEST(LitVoxelsTest, LightsEveryLayerTheLayerByteNames) {
  LitVoxels lit;

  lit.Latch(Bytes{0x81, 0x00, 0x00, 0x00, 0x18, 0x00, 0x00, 0x00, 0x00});

  Frame const seen{lit.Look()};
  EXPECT_EQ(seen.GetVoxelsXFast(3, 0), 0x18);
  EXPECT_EQ(seen.GetVoxelsXFast(3, 7), 0x18);
  EXPECT_EQ(seen.GetVoxelsXFast(3, 1), 0x00);
}

/*!
 * Test that of two latches of layer 2 before a look, the second with fewer
 * voxels lit, the layer looks as the second lit it.
 */
TEST(LitVoxelsTest, ShowsTheLastLatchOfALayer) {
  LitVoxels lit;
  lit.Latch(Bytes{0x04, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00});

  lit.Latch(Bytes{0x04, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00});

  EXPECT_EQ(lit.Look().GetVoxelsXFast(0, 2), 0x01);
}

/*!
 * Test that layer 1 followed by a latch of zeros, as the library darkens the
 * chain between two layers against ghosting, stays lit.
 */
TEST(LitVoxelsTest, KeepsALayerLitThroughALatchOfNoLayer) {
  LitVoxels lit;
  lit.Latch(Bytes{0x02, 0x00, 0x42, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00});

  lit.Latch(Bytes{0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00});

  EXPECT_EQ(lit.Look().GetVoxelsXFast(1, 1), 0x42);
}

/*!
 * Test that layer 3, lit before the first look, with layer 4 left in the
 * chain, is dark to the second look.
 */
TEST(LitVoxelsTest, DarkensALayerNotLatchedSinceTheLastLook) {
  LitVoxels lit;
  lit.Latch(Bytes{0x08, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0});
  lit.Latch(Bytes{0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0F});
  Frame const first{lit.Look()};

  Frame const second{lit.Look()};

  EXPECT_EQ(first.GetVoxelsXFast(7, 3), 0xF0);
  EXPECT_EQ(second.GetVoxelsXFast(7, 3), 0x00);
}

/*!
 * Test that two looks after one latch of layer 4 both see it lit, as a
 * refresh that hangs keeps that layer in the chain.
 */
TEST(LitVoxelsTest, KeepsTheLayerTheChainStillHoldsLit) {
  LitVoxels lit;
  lit.Latch(Bytes{0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0F});
  Frame const first{lit.Look()};

  Frame const second{lit.Look()};

  EXPECT_EQ(first.GetVoxelsXFast(7, 4), 0x0F);
  EXPECT_EQ(second.GetVoxelsXFast(7, 4), 0x0F);
}

/*!
 * Test that layer 4 and then zeros latched, as a cube that stops, leave the
 * layer lit to the first look, and dark to the second.
 */
TEST(LitVoxelsTest, DarkensALayerOnceTheChainHoldsNoLayer) {
  LitVoxels lit;
  lit.Latch(Bytes{0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0F});
  lit.Latch(Bytes{0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00});
  Frame const first{lit.Look()};

  Frame const second{lit.Look()};

  EXPECT_EQ(first.GetVoxelsXFast(7, 4), 0x0F);
  EXPECT_EQ(second.GetVoxelsXFast(7, 4), 0x00);
}

/*!
 * Test that a latch of 8 bytes, one short of the chain's 9, lights nothing.
 */
TEST(LitVoxelsTest, IgnoresALatchShorterThanTheChain) {
  LitVoxels lit;

  lit.Latch(Bytes{0x01, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF});

  EXPECT_EQ(lit.Look().GetVoxelsXFast(0, 0), 0x00);
}

/*!
 * Test that layer 4 and then a latch of 2 bytes leave layer 4 held by the
 * chain for the second look.
 */
TEST(LitVoxelsTest, KeepsWhatTheChainHoldsThroughALatchOfAnotherLength) {
  LitVoxels lit;
  lit.Latch(Bytes{0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0F});
  lit.Latch(Bytes{0x00, 0x00});
  Frame const first{lit.Look()};

  Frame const second{lit.Look()};

  EXPECT_EQ(first.GetVoxelsXFast(7, 4), 0x0F);
  EXPECT_EQ(second.GetVoxelsXFast(7, 4), 0x0F);
}

/*!
 * Test that a latch of 10 bytes, one beyond the chain's 9, lights nothing.
 */
TEST(LitVoxelsTest, IgnoresALatchLongerThanTheChain) {
  LitVoxels lit;

  lit.Latch(Bytes{0x01, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF});

  EXPECT_EQ(lit.Look().GetVoxelsXFast(0, 0), 0x00);
}

}  // namespace
}  // namespace ledcube::sim

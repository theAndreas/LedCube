// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "extras/control/view/voxel_colour.h"

#include <gtest/gtest.h>

// Its PrintTo(), which GoogleTest finds by the type of a colour.
#include "test/support/fixtures/unit/control/view/voxel_colour_fixture.h"  // IWYU pragma: keep

namespace control {
namespace {

/*!
 * Test that a dark voxel is drawn dark whatever the brightness.
 */
TEST(VoxelColourTest, DrawsADarkVoxelDark) {
  EXPECT_EQ(VoxelColour(false, 255u), kDark);
}

/*!
 * Test that a voxel lit at the full brightness is drawn in the colour of a
 * lit LED.
 */
TEST(VoxelColourTest, DrawsAVoxelLitInFull) {
  EXPECT_EQ(VoxelColour(true, 255u), kLit);
}

/*!
 * Test that a voxel lit at level 0 is drawn as a dark one.
 */
TEST(VoxelColourTest, DrawsAVoxelAtLevel0AsDark) {
  EXPECT_EQ(VoxelColour(true, 0u), kDark);
}

/*!
 * Test that a voxel lit at level 128 is drawn about half the way from dark
 * to lit, each channel cut down: 0x3C + (0xFF - 0x3C) * 128 / 255 is 0x9D
 * of blue.
 */
TEST(VoxelColourTest, DrawsAVoxelAtHalfTheBrightnessHalfWay) {
  EXPECT_EQ(VoxelColour(true, 128u), (Rgb{0x42u, 0x7Cu, 0x9Du}));
}

}  // namespace
}  // namespace control

// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/picture/Picture.h"

#include <Utl.h>
#include <gtest/gtest.h>
#include <stdint.h>
#include <utl/result.h>
#include <utl/status.h>

#include "ledcube/Error.h"
#include "ledcube/Frame.h"
#include "ledcube/picture/Pen.h"
#include "ledcube/picture/level.h"

namespace ledcube {
namespace {

/*!
 * Test that a picture made with no argument is dark: no voxel of any bit plane
 * lit.
 */
TEST(PictureTest, StartsDark) {
  Picture const picture{};

  EXPECT_EQ(picture.GetVoxel(0u, 0u, 0u), 0u);
  EXPECT_EQ(picture.GetBitPlane(0u).GetVoxelsXFast(0u, 0u), 0u);
  EXPECT_EQ(picture.GetBitPlane(3u).GetVoxelsXFast(7u, 7u), 0u);
}

/*!
 * Test that a voxel set at level 7, code 9, is lit in bit planes 0 and 3 and
 * dark in 1 and 2.
 */
TEST(PictureTest, SpreadsTheCodeOfAVoxelOverTheBitPlanes) {
  Picture picture{};

  EXPECT_EQ(picture.SetVoxelAt(3u, 1u, 2u, Pen{7u}), utl::Status::Ok());

  EXPECT_EQ(picture.GetBitPlane(0u).GetVoxelsXFast(1u, 2u), 0x08u);
  EXPECT_EQ(picture.GetBitPlane(1u).GetVoxelsXFast(1u, 2u), 0x00u);
  EXPECT_EQ(picture.GetBitPlane(2u).GetVoxelsXFast(1u, 2u), 0x00u);
  EXPECT_EQ(picture.GetBitPlane(3u).GetVoxelsXFast(1u, 2u), 0x08u);
}

/*!
 * Test that a voxel set at level 7 reads back as level 7.
 */
TEST(PictureTest, ReadsTheLevelOfAVoxelBack) {
  Picture picture{};
  picture.SetVoxel(3u, 1u, 2u, Pen{7u});

  utl::Result<uint8_t> const level{picture.GetVoxelAt(3u, 1u, 2u)};

  ASSERT_TRUE(level.IsOk());
  EXPECT_EQ(level.value(), 7u);
}

/*!
 * Test that a voxel set at the full level and then at level 1 is at level 1:
 * the bits of the full level that code 1 lacks are cleared.
 *
 * - The voxel reads back as level 1.
 * - Bit planes 1 to 3 hold it no longer.
 */
TEST(PictureTest, SetsAVoxelDarkerThanItWas) {
  Picture picture{};
  picture.SetVoxel(0u, 0u, 0u, Pen{kMaxLevel});

  picture.SetVoxel(0u, 0u, 0u, Pen{1u});

  EXPECT_EQ(picture.GetVoxel(0u, 0u, 0u), 1u);
  EXPECT_EQ(picture.GetBitPlane(0u).GetVoxelsXFast(0u, 0u), 0x01u);
  EXPECT_EQ(picture.GetBitPlane(3u).GetVoxelsXFast(0u, 0u), 0x00u);
}

/*!
 * Test that a pen of level 0 darkens a voxel lit at the full level.
 */
TEST(PictureTest, DarkensAVoxelAtLevelZero) {
  Picture picture{};
  picture.SetVoxel(7u, 7u, 7u, Pen{kMaxLevel});

  picture.SetVoxel(7u, 7u, 7u, Pen{0u});

  EXPECT_EQ(picture.GetVoxel(7u, 7u, 7u), 0u);
}

/*!
 * Test that a voxel set leaves its neighbour in the same row as it was.
 */
TEST(PictureTest, LeavesTheOtherVoxelsOfTheRow) {
  Picture picture{};
  picture.SetVoxel(4u, 0u, 0u, Pen{3u});

  picture.SetVoxel(5u, 0u, 0u, Pen{kMaxLevel});

  EXPECT_EQ(picture.GetVoxel(4u, 0u, 0u), 3u);
}

/*!
 * Test that `Draw()` sets each voxel the drawing lights to the pen's level.
 *
 * - The drawing lights the row at y 0 of layer 0.
 * - Each of its voxels reads back as level 3, code 3: bit planes 0 and 1 hold
 *   the whole row, 2 and 3 none of it.
 */
TEST(PictureTest, DrawsAtThePensLevel) {
  Picture picture{};

  picture.Draw(Pen{3u},
               [](Frame& frame) { frame.SetVoxelsXFast(0u, 0u, 0xFFu); });

  EXPECT_EQ(picture.GetVoxel(0u, 0u, 0u), 3u);
  EXPECT_EQ(picture.GetVoxel(7u, 0u, 0u), 3u);
  EXPECT_EQ(picture.GetBitPlane(1u).GetVoxelsXFast(0u, 0u), 0xFFu);
  EXPECT_EQ(picture.GetBitPlane(2u).GetVoxelsXFast(0u, 0u), 0x00u);
}

/*!
 * Test that `Draw()` reaches the last row of the top layer, at y and z 7.
 */
TEST(PictureTest, DrawsTheLastRowOfTheTopLayer) {
  Picture picture{};

  picture.Draw(Pen{5u}, [](Frame& frame) { frame.SetVoxelFast(7u, 7u, 7u); });

  EXPECT_EQ(picture.GetVoxel(7u, 7u, 7u), 5u);
}

/*!
 * Test that `Draw()` sets a voxel the drawing lights darker than it was, as
 * `SetVoxelAt()` does.
 */
TEST(PictureTest, DrawsOverABrighterVoxel) {
  Picture picture{};
  picture.SetVoxel(2u, 0u, 0u, Pen{kMaxLevel});

  picture.Draw(Pen{3u},
               [](Frame& frame) { frame.SetVoxelsXFast(0u, 0u, 0x0Fu); });

  EXPECT_EQ(picture.GetVoxel(2u, 0u, 0u), 3u);
}

/*!
 * Test that `Draw()` leaves the voxels the drawing does not light as they were,
 * in the same row as in another.
 *
 * - (6, 0, 0), in the drawn row but not drawn, stays at the full level.
 * - (0, 5, 7), in a row not drawn, stays at level 4.
 */
TEST(PictureTest, LeavesWhatItDoesNotDraw) {
  Picture picture{};
  picture.SetVoxel(6u, 0u, 0u, Pen{kMaxLevel});
  picture.SetVoxel(0u, 5u, 7u, Pen{4u});

  picture.Draw(Pen{3u},
               [](Frame& frame) { frame.SetVoxelsXFast(0u, 0u, 0x0Fu); });

  EXPECT_EQ(picture.GetVoxel(6u, 0u, 0u), kMaxLevel);
  EXPECT_EQ(picture.GetVoxel(0u, 5u, 7u), 4u);
}

/*!
 * Test that `Draw()` with a pen of level 0 darkens what the drawing lights,
 * as an eraser.
 */
TEST(PictureTest, ErasesWhatItDrawsAtLevelZero) {
  Picture picture{};
  picture.SetVoxel(1u, 2u, 3u, Pen{kMaxLevel});

  picture.Draw(Pen{0u}, [](Frame& frame) { frame.SetVoxelFast(1u, 2u, 3u); });

  EXPECT_EQ(picture.GetVoxel(1u, 2u, 3u), 0u);
}

/*!
 * Test that `ClearVoxels()` darkens a picture with voxels lit at several
 * levels.
 */
TEST(PictureTest, ClearsEveryVoxel) {
  Picture picture{};
  picture.SetVoxel(0u, 0u, 0u, Pen{kMaxLevel});
  picture.SetVoxel(7u, 7u, 7u, Pen{1u});

  picture.ClearVoxels();

  EXPECT_EQ(picture.GetVoxel(0u, 0u, 0u), 0u);
  EXPECT_EQ(picture.GetVoxel(7u, 7u, 7u), 0u);
}

/*!
 * Test that an x of 8, the first coordinate past the edge of the cube, is
 * refused as out of range, and the picture left dark.
 */
TEST(PictureTest, RefusesAVoxelBeyondTheCube) {
  Picture picture{};

  EXPECT_EQ(picture.SetVoxelAt(8u, 0u, 0u, Pen{kMaxLevel}), Error::kOutOfRange);

  EXPECT_EQ(picture.GetBitPlane(0u).GetVoxelsXFast(0u, 0u), 0u);
}

/*!
 * Test that a z of 8, past the top layer, is refused when read.
 */
TEST(PictureTest, RefusesToReadAVoxelBeyondTheCube) {
  Picture const picture{};

  utl::Result<uint8_t> const level{picture.GetVoxelAt(0u, 0u, 8u)};

  EXPECT_EQ(level.status(), Error::kOutOfRange);
}

}  // namespace
}  // namespace ledcube

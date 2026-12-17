// Copyright 2017 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/Frame.h"

#include <Utl.h>
#include <gtest/gtest.h>
#include <stdint.h>
#include <utl/result.h>
#include <utl/status.h>

#include "ledcube/Error.h"

namespace ledcube {
namespace {

/*!
 * Test that a voxel inside the cube is lit and reads back as bit x of its row
 * along x.
 */
TEST(FrameTest, SetsAVoxel) {
  Frame frame;

  EXPECT_EQ(frame.SetVoxel(3, 1, 0), utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(1, 0), 0x08);
}

/*!
 * Test that an x of 8, the first coordinate past the edge of the cube, is
 * refused as out of range.
 */
TEST(FrameTest, RefusesAVoxelBeyondTheCube) {
  Frame frame;

  EXPECT_EQ(frame.SetVoxel(8, 0, 0), Error::kOutOfRange);
}

/*!
 * Test that clearing a voxel of a frame with every voxel lit darkens only its
 * one bit.
 */
TEST(FrameTest, ClearsAVoxel) {
  Frame frame;
  frame.SetVoxels();

  EXPECT_EQ(frame.ClearVoxel(3, 1, 0), utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(1, 0), 0xF7);
}

/*!
 * Test that a y of 8, the first coordinate past the edge, on the second axis,
 * is refused as out of range.
 */
TEST(FrameTest, RefusesToClearAVoxelBeyondTheCube) {
  Frame frame;

  EXPECT_EQ(frame.ClearVoxel(0, 8, 0), Error::kOutOfRange);
}

/*!
 * Test that a value of true on a dark frame lights the one voxel.
 */
TEST(FrameTest, WritesAVoxelOn) {
  Frame frame;

  EXPECT_EQ(frame.WriteVoxel(3, 1, 0, true), utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(1, 0), 0x08);
}

/*!
 * Test that a value of false on a frame with every voxel lit darkens only the
 * one voxel.
 */
TEST(FrameTest, WritesAVoxelOff) {
  Frame frame;
  frame.SetVoxels();

  EXPECT_EQ(frame.WriteVoxel(3, 1, 0, false), utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(1, 0), 0xF7);
}

/*!
 * Test that a z of 8, the first coordinate past the edge, on the third axis,
 * is refused as out of range.
 */
TEST(FrameTest, RefusesToWriteAVoxelBeyondTheCube) {
  Frame frame;

  EXPECT_EQ(frame.WriteVoxel(0, 0, 8, true), Error::kOutOfRange);
}

/*!
 * Test that a voxel reads back as lit after it was lit.
 */
TEST(FrameTest, GetsAVoxelItDrew) {
  Frame frame;
  ASSERT_EQ(frame.SetVoxel(3, 1, 0), utl::Status::Ok());

  utl::Result<bool> const on{frame.GetVoxel(3, 1, 0)};

  ASSERT_TRUE(on.IsOk());
  EXPECT_TRUE(on.value());
}

/*!
 * Test that the dark neighbour of a lit voxel reads as dark, so that a read
 * takes its own bit.
 */
TEST(FrameTest, GetsAVoxelThatIsOff) {
  Frame frame;
  ASSERT_EQ(frame.SetVoxel(3, 1, 0), utl::Status::Ok());

  utl::Result<bool> const on{frame.GetVoxel(2, 1, 0)};

  ASSERT_TRUE(on.IsOk());
  EXPECT_FALSE(on.value());
}

/*!
 * Test that an x of 8, past the edge, is refused on a read as on a write.
 */
TEST(FrameTest, RefusesToGetAVoxelBeyondTheCube) {
  Frame const frame{};

  utl::Result<bool> const on{frame.GetVoxel(8, 0, 0)};

  EXPECT_EQ(on.status(), Error::kOutOfRange);
}

/*!
 * Test that a row of lit and dark voxels, 0xA5, reads back as it was written.
 */
TEST(FrameTest, SetsTheVoxelsAlongX) {
  Frame frame;

  EXPECT_EQ(frame.SetVoxelsX(1, 0, 0xA5), utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(1, 0), 0xA5);
}

/*!
 * Test that a y of 8, past the edge, of the row along x at y and z is refused
 * as out of range.
 */
TEST(FrameTest, RefusesToSetVoxelsAlongXBeyondTheCube) {
  Frame frame;

  EXPECT_EQ(frame.SetVoxelsX(8, 0, 0xA5), Error::kOutOfRange);
}

/*!
 * Test that a row written unchecked reads back as it was through the checked
 * read.
 */
TEST(FrameTest, GetsTheVoxelsAlongX) {
  Frame frame;
  frame.SetVoxelsXFast(1, 0, 0xA5);

  utl::Result<uint8_t> const voxels{frame.GetVoxelsX(1, 0)};

  ASSERT_TRUE(voxels.IsOk());
  EXPECT_EQ(voxels.value(), 0xA5);
}

/*!
 * Test that a z of 8, past the edge, of the row along x at y and z is refused
 * as out of range.
 */
TEST(FrameTest, RefusesToGetVoxelsAlongXBeyondTheCube) {
  Frame const frame{};

  utl::Result<uint8_t> const voxels{frame.GetVoxelsX(0, 8)};

  EXPECT_EQ(voxels.status(), Error::kOutOfRange);
}

/*!
 * Test that 0xA5 along y at x 3 sets bit 3 of the row along x at each y to bit
 * y of the value.
 *
 * - At y 0, a lit bit of the value, the row along x is 0x08.
 * - At y 1, a dark one, it is 0x00.
 * - At y 7, the last, it is 0x08.
 */
TEST(FrameTest, SetsTheVoxelsAlongY) {
  Frame frame;

  EXPECT_EQ(frame.SetVoxelsY(3, 0, 0xA5), utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0x08);
  EXPECT_EQ(frame.GetVoxelsXFast(1, 0), 0x00);
  EXPECT_EQ(frame.GetVoxelsXFast(7, 0), 0x08);
}

/*!
 * Test that a z of 8, past the edge, of the row along y at x and z is refused
 * as out of range.
 */
TEST(FrameTest, RefusesToSetVoxelsAlongYBeyondTheCube) {
  Frame frame;

  EXPECT_EQ(frame.SetVoxelsY(0, 8, 0xA5), Error::kOutOfRange);
}

/*!
 * Test that the voxels at y 0 and 7 of x 3, the ends of the row along y, read
 * as its lowest and its highest bit, 0x81.
 */
TEST(FrameTest, GetsTheVoxelsAlongY) {
  Frame frame;
  frame.SetVoxelsXFast(0, 0, 0x08);
  frame.SetVoxelsXFast(7, 0, 0x08);

  utl::Result<uint8_t> const voxels{frame.GetVoxelsY(3, 0)};

  ASSERT_TRUE(voxels.IsOk());
  EXPECT_EQ(voxels.value(), 0x81);
}

/*!
 * Test that an x of 8, past the edge, of the row along y at x and z is refused
 * as out of range.
 */
TEST(FrameTest, RefusesToGetVoxelsAlongYBeyondTheCube) {
  Frame const frame{};

  utl::Result<uint8_t> const voxels{frame.GetVoxelsY(8, 0)};

  EXPECT_EQ(voxels.status(), Error::kOutOfRange);
}

/*!
 * Test that 0xA5 along z at x 3 and y 1 sets bit 3 of the row along x in each
 * layer z to bit z of the value.
 *
 * - In layer 0, a lit bit of the value, the row along x is 0x08.
 * - In layer 1, a dark one, it is 0x00.
 * - In layer 7, the last, it is 0x08.
 */
TEST(FrameTest, SetsTheVoxelsAlongZ) {
  Frame frame;

  EXPECT_EQ(frame.SetVoxelsZ(3, 1, 0xA5), utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(1, 0), 0x08);
  EXPECT_EQ(frame.GetVoxelsXFast(1, 1), 0x00);
  EXPECT_EQ(frame.GetVoxelsXFast(1, 7), 0x08);
}

/*!
 * Test that an x of 8, past the edge, of the row along z at x and y is refused
 * as out of range.
 */
TEST(FrameTest, RefusesToSetVoxelsAlongZBeyondTheCube) {
  Frame frame;

  EXPECT_EQ(frame.SetVoxelsZ(8, 0, 0xA5), Error::kOutOfRange);
}

/*!
 * Test that the voxels at z 0 and 7 of x 3 and y 1, the ends of the row along
 * z, read as its lowest and its highest bit, 0x81.
 */
TEST(FrameTest, GetsTheVoxelsAlongZ) {
  Frame frame;
  frame.SetVoxelsXFast(1, 0, 0x08);
  frame.SetVoxelsXFast(1, 7, 0x08);

  utl::Result<uint8_t> const voxels{frame.GetVoxelsZ(3, 1)};

  ASSERT_TRUE(voxels.IsOk());
  EXPECT_EQ(voxels.value(), 0x81);
}

/*!
 * Test that a y of 8, past the edge, of the row along z at x and y is refused
 * as out of range.
 */
TEST(FrameTest, RefusesToGetVoxelsAlongZBeyondTheCube) {
  Frame const frame{};

  utl::Result<uint8_t> const voxels{frame.GetVoxelsZ(0, 8)};

  EXPECT_EQ(voxels.status(), Error::kOutOfRange);
}

/*!
 * Test that a voxel inside the cube, as the unchecked call asks of its caller,
 * is lit.
 */
TEST(FrameTest, SetsAVoxelWithoutACheck) {
  Frame frame;

  frame.SetVoxelFast(3, 1, 0);

  EXPECT_EQ(frame.GetVoxelsXFast(1, 0), 0x08);
}

/*!
 * Test that clearing a voxel unchecked on a frame with every voxel lit darkens
 * only its one bit.
 */
TEST(FrameTest, ClearsAVoxelWithoutACheck) {
  Frame frame;
  frame.SetVoxels();

  frame.ClearVoxelFast(3, 1, 0);

  EXPECT_EQ(frame.GetVoxelsXFast(1, 0), 0xF7);
}

/*!
 * Test that a value of true written unchecked on a dark frame lights the one
 * voxel.
 */
TEST(FrameTest, WritesAVoxelWithoutACheck) {
  Frame frame;

  frame.WriteVoxelFast(3, 1, 0, true);

  EXPECT_EQ(frame.GetVoxelsXFast(1, 0), 0x08);
}

/*!
 * Test that a lit voxel and its dark neighbour read unchecked as 1 and 0.
 */
TEST(FrameTest, GetsAVoxelWithoutACheck) {
  Frame frame;
  frame.SetVoxelsXFast(1, 0, 0x08);

  EXPECT_EQ(frame.GetVoxelFast(3, 1, 0), 1);
  EXPECT_EQ(frame.GetVoxelFast(2, 1, 0), 0);
}

/*!
 * Test that 0x81, the two ends of the row along y, reads back unchecked as it
 * was written.
 */
TEST(FrameTest, SetsTheVoxelsAlongYWithoutACheck) {
  Frame frame;

  frame.SetVoxelsYFast(3, 0, 0x81);

  EXPECT_EQ(frame.GetVoxelsYFast(3, 0), 0x81);
}

/*!
 * Test that 0x81, the two ends of the row along z, reads back unchecked as it
 * was written.
 */
TEST(FrameTest, SetsTheVoxelsAlongZWithoutACheck) {
  Frame frame;

  frame.SetVoxelsZFast(3, 1, 0x81);

  EXPECT_EQ(frame.GetVoxelsZFast(3, 1), 0x81);
}

/*!
 * Test that lighting every voxel lights the first and the last row along x,
 * at y and z 0 and at 7.
 */
TEST(FrameTest, SetsEveryVoxel) {
  Frame frame;

  frame.SetVoxels();

  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0xFF);
  EXPECT_EQ(frame.GetVoxelsXFast(7, 7), 0xFF);
}

/*!
 * Test that clearing a frame with every voxel lit darkens its first and its
 * last row.
 */
TEST(FrameTest, ClearsEveryVoxel) {
  Frame frame;
  frame.SetVoxels();

  frame.ClearVoxels();

  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0x00);
  EXPECT_EQ(frame.GetVoxelsXFast(7, 7), 0x00);
}

/*!
 * Test that the last plane across x lights bit 7 of every row along x.
 */
TEST(FrameTest, SetsAPlaneAcrossX) {
  Frame frame;

  EXPECT_EQ(frame.SetPlane(Plane{Axis::kX, 7}), utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0x80);
  EXPECT_EQ(frame.GetVoxelsXFast(7, 7), 0x80);
}

/*!
 * Test that the plane at y 2 lights whole rows along x in each layer, and the
 * rows beside it stay dark.
 */
TEST(FrameTest, SetsAPlaneAcrossY) {
  Frame frame;

  EXPECT_EQ(frame.SetPlane(Plane{Axis::kY, 2}), utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(2, 0), 0xFF);
  EXPECT_EQ(frame.GetVoxelsXFast(2, 7), 0xFF);
  EXPECT_EQ(frame.GetVoxelsXFast(1, 0), 0x00);
  EXPECT_EQ(frame.GetVoxelsXFast(3, 7), 0x00);
}

/*!
 * Test that the plane at z 0 lights the first layer, and the layer above stays
 * dark.
 */
TEST(FrameTest, SetsAPlaneAcrossZ) {
  Frame frame;

  EXPECT_EQ(frame.SetPlane(Plane{Axis::kZ, 0}), utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0xFF);
  EXPECT_EQ(frame.GetVoxelsXFast(7, 0), 0xFF);
  EXPECT_EQ(frame.GetVoxelsXFast(0, 1), 0x00);
}

/*!
 * Test that the first plane across x on a lit frame darkens bit 0 of every
 * row.
 */
TEST(FrameTest, ClearsAPlaneAcrossX) {
  Frame frame;
  frame.SetVoxels();

  EXPECT_EQ(frame.ClearPlane(Plane{Axis::kX, 0}), utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0xFE);
  EXPECT_EQ(frame.GetVoxelsXFast(7, 7), 0xFE);
}

/*!
 * Test that the last plane across y on a lit frame darkens its rows, and the
 * row beside it stays lit.
 */
TEST(FrameTest, ClearsAPlaneAcrossY) {
  Frame frame;
  frame.SetVoxels();

  EXPECT_EQ(frame.ClearPlane(Plane{Axis::kY, 7}), utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(7, 0), 0x00);
  EXPECT_EQ(frame.GetVoxelsXFast(7, 7), 0x00);
  EXPECT_EQ(frame.GetVoxelsXFast(6, 0), 0xFF);
}

/*!
 * Test that the layer at z 4 on a lit frame darkens, and the layers on both
 * sides stay lit.
 */
TEST(FrameTest, ClearsAPlaneAcrossZ) {
  Frame frame;
  frame.SetVoxels();

  EXPECT_EQ(frame.ClearPlane(Plane{Axis::kZ, 4}), utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(0, 4), 0x00);
  EXPECT_EQ(frame.GetVoxelsXFast(7, 4), 0x00);
  EXPECT_EQ(frame.GetVoxelsXFast(0, 3), 0xFF);
  EXPECT_EQ(frame.GetVoxelsXFast(0, 5), 0xFF);
}

/*!
 * Test that an index of 8 across z is refused and lights nothing, not even the
 * last layer.
 */
TEST(FrameTest, RefusesToSetAPlaneBeyondTheCube) {
  Frame frame;

  EXPECT_EQ(frame.SetPlane(Plane{Axis::kZ, 8}), Error::kOutOfRange);
  EXPECT_EQ(frame.GetVoxelsXFast(0, 7), 0x00);
}

/*!
 * Test that an index of 8 across x on a lit frame is refused and darkens
 * nothing.
 */
TEST(FrameTest, RefusesToClearAPlaneBeyondTheCube) {
  Frame frame;
  frame.SetVoxels();

  EXPECT_EQ(frame.ClearPlane(Plane{Axis::kX, 8}), Error::kOutOfRange);
  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0xFF);
}

/*!
 * Test that an axis of 3, one past Axis::kZ, is refused and lights nothing.
 */
TEST(FrameTest, RefusesToSetAPlaneAcrossAnAxisItDoesNotName) {
  Frame frame;
  // SetPlane() refuses a value no enumerator names (coding-style.md T-15).
  Axis const unnamed{static_cast<Axis>(3)};

  EXPECT_EQ(frame.SetPlane(Plane{unnamed, 0}), Error::kOutOfRange);

  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0x00);
}

/*!
 * Test that an axis of 3, one past Axis::kZ, on a lit frame is refused and
 * darkens nothing.
 */
TEST(FrameTest, RefusesToClearAPlaneAcrossAnAxisItDoesNotName) {
  Frame frame;
  frame.SetVoxels();
  // ClearPlane() refuses a value no enumerator names (coding-style.md T-15).
  Axis const unnamed{static_cast<Axis>(3)};

  EXPECT_EQ(frame.ClearPlane(Plane{unnamed, 0}), Error::kOutOfRange);

  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0xFF);
}

}  // namespace
}  // namespace ledcube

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

// Tests a voxel inside the cube, read back as bit x of its row along x.
TEST(FrameTest, SetsAVoxel) {
  Frame frame;

  EXPECT_EQ(frame.SetVoxel(3, 1, 0), utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(1, 0), 0x08);
}

// Tests an x of 8, the first coordinate past the edge of the cube.
TEST(FrameTest, RefusesAVoxelBeyondTheCube) {
  Frame frame;

  EXPECT_EQ(frame.SetVoxel(8, 0, 0), Error::kOutOfRange);
}

// Tests a frame with every voxel lit, so that only the one bit clears.
TEST(FrameTest, ClearsAVoxel) {
  Frame frame;
  frame.SetVoxels();

  EXPECT_EQ(frame.ClearVoxel(3, 1, 0), utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(1, 0), 0xF7);
}

// Tests a y of 8, the first coordinate past the edge, on the second axis.
TEST(FrameTest, RefusesToClearAVoxelBeyondTheCube) {
  Frame frame;

  EXPECT_EQ(frame.ClearVoxel(0, 8, 0), Error::kOutOfRange);
}

// Tests a value of true on a dark frame, which lights the one voxel.
TEST(FrameTest, WritesAVoxelOn) {
  Frame frame;

  EXPECT_EQ(frame.WriteVoxel(3, 1, 0, true), utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(1, 0), 0x08);
}

// Tests a value of false on a frame with every voxel lit.
TEST(FrameTest, WritesAVoxelOff) {
  Frame frame;
  frame.SetVoxels();

  EXPECT_EQ(frame.WriteVoxel(3, 1, 0, false), utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(1, 0), 0xF7);
}

// Tests a z of 8, the first coordinate past the edge, on the third axis.
TEST(FrameTest, RefusesToWriteAVoxelBeyondTheCube) {
  Frame frame;

  EXPECT_EQ(frame.WriteVoxel(0, 0, 8, true), Error::kOutOfRange);
}

// Tests a voxel read back after it was lit.
TEST(FrameTest, GetsAVoxelItDrew) {
  Frame frame;
  ASSERT_EQ(frame.SetVoxel(3, 1, 0), utl::Status::Ok());

  utl::Result<bool> const on{frame.GetVoxel(3, 1, 0)};

  ASSERT_TRUE(on.IsOk());
  EXPECT_TRUE(on.value());
}

// Tests the dark neighbour of a lit voxel, so that a read takes its own bit.
TEST(FrameTest, GetsAVoxelThatIsOff) {
  Frame frame;
  ASSERT_EQ(frame.SetVoxel(3, 1, 0), utl::Status::Ok());

  utl::Result<bool> const on{frame.GetVoxel(2, 1, 0)};

  ASSERT_TRUE(on.IsOk());
  EXPECT_FALSE(on.value());
}

// Tests an x of 8, past the edge, on a read rather than a write.
TEST(FrameTest, RefusesToGetAVoxelBeyondTheCube) {
  Frame const frame{};

  utl::Result<bool> const on{frame.GetVoxel(8, 0, 0)};

  EXPECT_EQ(on.status(), Error::kOutOfRange);
}

// Tests a row of lit and dark voxels, 0xA5, read back as it was written.
TEST(FrameTest, SetsTheVoxelsAlongX) {
  Frame frame;

  EXPECT_EQ(frame.SetVoxelsX(1, 0, 0xA5), utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(1, 0), 0xA5);
}

// Tests a y of 8, past the edge, of the row along x at y and z.
TEST(FrameTest, RefusesToSetVoxelsAlongXBeyondTheCube) {
  Frame frame;

  EXPECT_EQ(frame.SetVoxelsX(8, 0, 0xA5), Error::kOutOfRange);
}

// Tests a row written unchecked and read back through the checked read.
TEST(FrameTest, GetsTheVoxelsAlongX) {
  Frame frame;
  frame.SetVoxelsXFast(1, 0, 0xA5);

  utl::Result<uint8_t> const voxels{frame.GetVoxelsX(1, 0)};

  ASSERT_TRUE(voxels.IsOk());
  EXPECT_EQ(voxels.value(), 0xA5);
}

// Tests a z of 8, past the edge, of the row along x at y and z.
TEST(FrameTest, RefusesToGetVoxelsAlongXBeyondTheCube) {
  Frame const frame{};

  utl::Result<uint8_t> const voxels{frame.GetVoxelsX(0, 8)};

  EXPECT_EQ(voxels.status(), Error::kOutOfRange);
}

// Tests 0xA5 along y at x 3: bit y of the value is bit 3 of the row along x
// at that y, checked at a lit y, a dark one and the last.
TEST(FrameTest, SetsTheVoxelsAlongY) {
  Frame frame;

  EXPECT_EQ(frame.SetVoxelsY(3, 0, 0xA5), utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0x08);
  EXPECT_EQ(frame.GetVoxelsXFast(1, 0), 0x00);
  EXPECT_EQ(frame.GetVoxelsXFast(7, 0), 0x08);
}

// Tests a z of 8, past the edge, of the row along y at x and z.
TEST(FrameTest, RefusesToSetVoxelsAlongYBeyondTheCube) {
  Frame frame;

  EXPECT_EQ(frame.SetVoxelsY(0, 8, 0xA5), Error::kOutOfRange);
}

// Tests the voxels at y 0 and 7 of x 3, the ends of the row along y, which
// read as its lowest and its highest bit.
TEST(FrameTest, GetsTheVoxelsAlongY) {
  Frame frame;
  frame.SetVoxelsXFast(0, 0, 0x08);
  frame.SetVoxelsXFast(7, 0, 0x08);

  utl::Result<uint8_t> const voxels{frame.GetVoxelsY(3, 0)};

  ASSERT_TRUE(voxels.IsOk());
  EXPECT_EQ(voxels.value(), 0x81);
}

// Tests an x of 8, past the edge, of the row along y at x and z.
TEST(FrameTest, RefusesToGetVoxelsAlongYBeyondTheCube) {
  Frame const frame{};

  utl::Result<uint8_t> const voxels{frame.GetVoxelsY(8, 0)};

  EXPECT_EQ(voxels.status(), Error::kOutOfRange);
}

// Tests 0xA5 along z at x 3 and y 1: bit z of the value is bit 3 of the row
// along x in layer z, checked at a lit layer, a dark one and the last.
TEST(FrameTest, SetsTheVoxelsAlongZ) {
  Frame frame;

  EXPECT_EQ(frame.SetVoxelsZ(3, 1, 0xA5), utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(1, 0), 0x08);
  EXPECT_EQ(frame.GetVoxelsXFast(1, 1), 0x00);
  EXPECT_EQ(frame.GetVoxelsXFast(1, 7), 0x08);
}

// Tests an x of 8, past the edge, of the row along z at x and y.
TEST(FrameTest, RefusesToSetVoxelsAlongZBeyondTheCube) {
  Frame frame;

  EXPECT_EQ(frame.SetVoxelsZ(8, 0, 0xA5), Error::kOutOfRange);
}

// Tests the voxels at z 0 and 7 of x 3 and y 1, the ends of the row along z,
// which read as its lowest and its highest bit.
TEST(FrameTest, GetsTheVoxelsAlongZ) {
  Frame frame;
  frame.SetVoxelsXFast(1, 0, 0x08);
  frame.SetVoxelsXFast(1, 7, 0x08);

  utl::Result<uint8_t> const voxels{frame.GetVoxelsZ(3, 1)};

  ASSERT_TRUE(voxels.IsOk());
  EXPECT_EQ(voxels.value(), 0x81);
}

// Tests a y of 8, past the edge, of the row along z at x and y.
TEST(FrameTest, RefusesToGetVoxelsAlongZBeyondTheCube) {
  Frame const frame{};

  utl::Result<uint8_t> const voxels{frame.GetVoxelsZ(0, 8)};

  EXPECT_EQ(voxels.status(), Error::kOutOfRange);
}

// Tests a voxel inside the cube, as the unchecked call asks of its caller.
TEST(FrameTest, SetsAVoxelWithoutACheck) {
  Frame frame;

  frame.SetVoxelFast(3, 1, 0);

  EXPECT_EQ(frame.GetVoxelsXFast(1, 0), 0x08);
}

// Tests a frame with every voxel lit, so that only the one bit clears.
TEST(FrameTest, ClearsAVoxelWithoutACheck) {
  Frame frame;
  frame.SetVoxels();

  frame.ClearVoxelFast(3, 1, 0);

  EXPECT_EQ(frame.GetVoxelsXFast(1, 0), 0xF7);
}

// Tests a value of true on a dark frame, which lights the one voxel.
TEST(FrameTest, WritesAVoxelWithoutACheck) {
  Frame frame;

  frame.WriteVoxelFast(3, 1, 0, true);

  EXPECT_EQ(frame.GetVoxelsXFast(1, 0), 0x08);
}

// Tests a lit voxel and its dark neighbour, which read as 1 and 0.
TEST(FrameTest, GetsAVoxelWithoutACheck) {
  Frame frame;
  frame.SetVoxelsXFast(1, 0, 0x08);

  EXPECT_EQ(frame.GetVoxelFast(3, 1, 0), 1);
  EXPECT_EQ(frame.GetVoxelFast(2, 1, 0), 0);
}

// Tests 0x81, the two ends of the row along y, read back unchecked.
TEST(FrameTest, SetsTheVoxelsAlongYWithoutACheck) {
  Frame frame;

  frame.SetVoxelsYFast(3, 0, 0x81);

  EXPECT_EQ(frame.GetVoxelsYFast(3, 0), 0x81);
}

// Tests 0x81, the two ends of the row along z, read back unchecked.
TEST(FrameTest, SetsTheVoxelsAlongZWithoutACheck) {
  Frame frame;

  frame.SetVoxelsZFast(3, 1, 0x81);

  EXPECT_EQ(frame.GetVoxelsZFast(3, 1), 0x81);
}

// Tests the first and the last row along x, at y and z 0 and at 7.
TEST(FrameTest, SetsEveryVoxel) {
  Frame frame;

  frame.SetVoxels();

  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0xFF);
  EXPECT_EQ(frame.GetVoxelsXFast(7, 7), 0xFF);
}

// Tests a frame with every voxel lit, at its first and its last row.
TEST(FrameTest, ClearsEveryVoxel) {
  Frame frame;
  frame.SetVoxels();

  frame.ClearVoxels();

  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0x00);
  EXPECT_EQ(frame.GetVoxelsXFast(7, 7), 0x00);
}

// Tests the last plane across x, bit 7 of every row along x.
TEST(FrameTest, SetsAPlaneAcrossX) {
  Frame frame;

  EXPECT_EQ(frame.SetPlane(Plane{Axis::kX, 7}), utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0x80);
  EXPECT_EQ(frame.GetVoxelsXFast(7, 7), 0x80);
}

// Tests the plane at y 2, whole rows along x in each layer, and the rows
// beside it, which stay dark.
TEST(FrameTest, SetsAPlaneAcrossY) {
  Frame frame;

  EXPECT_EQ(frame.SetPlane(Plane{Axis::kY, 2}), utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(2, 0), 0xFF);
  EXPECT_EQ(frame.GetVoxelsXFast(2, 7), 0xFF);
  EXPECT_EQ(frame.GetVoxelsXFast(1, 0), 0x00);
  EXPECT_EQ(frame.GetVoxelsXFast(3, 7), 0x00);
}

// Tests the plane at z 0, the first layer, and the layer above, which stays
// dark.
TEST(FrameTest, SetsAPlaneAcrossZ) {
  Frame frame;

  EXPECT_EQ(frame.SetPlane(Plane{Axis::kZ, 0}), utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0xFF);
  EXPECT_EQ(frame.GetVoxelsXFast(7, 0), 0xFF);
  EXPECT_EQ(frame.GetVoxelsXFast(0, 1), 0x00);
}

// Tests the first plane across x on a lit frame, bit 0 of every row.
TEST(FrameTest, ClearsAPlaneAcrossX) {
  Frame frame;
  frame.SetVoxels();

  EXPECT_EQ(frame.ClearPlane(Plane{Axis::kX, 0}), utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0xFE);
  EXPECT_EQ(frame.GetVoxelsXFast(7, 7), 0xFE);
}

// Tests the last plane across y on a lit frame, and the row beside it, which
// stays lit.
TEST(FrameTest, ClearsAPlaneAcrossY) {
  Frame frame;
  frame.SetVoxels();

  EXPECT_EQ(frame.ClearPlane(Plane{Axis::kY, 7}), utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(7, 0), 0x00);
  EXPECT_EQ(frame.GetVoxelsXFast(7, 7), 0x00);
  EXPECT_EQ(frame.GetVoxelsXFast(6, 0), 0xFF);
}

// Tests the layer at z 4 on a lit frame, and the layers on both sides, which
// stay lit.
TEST(FrameTest, ClearsAPlaneAcrossZ) {
  Frame frame;
  frame.SetVoxels();

  EXPECT_EQ(frame.ClearPlane(Plane{Axis::kZ, 4}), utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(0, 4), 0x00);
  EXPECT_EQ(frame.GetVoxelsXFast(7, 4), 0x00);
  EXPECT_EQ(frame.GetVoxelsXFast(0, 3), 0xFF);
  EXPECT_EQ(frame.GetVoxelsXFast(0, 5), 0xFF);
}

// Tests an index of 8 across z, which lights nothing, not even the last
// layer.
TEST(FrameTest, RefusesToSetAPlaneBeyondTheCube) {
  Frame frame;

  EXPECT_EQ(frame.SetPlane(Plane{Axis::kZ, 8}), Error::kOutOfRange);
  EXPECT_EQ(frame.GetVoxelsXFast(0, 7), 0x00);
}

// Tests an index of 8 across x on a lit frame, which darkens nothing.
TEST(FrameTest, RefusesToClearAPlaneBeyondTheCube) {
  Frame frame;
  frame.SetVoxels();

  EXPECT_EQ(frame.ClearPlane(Plane{Axis::kX, 8}), Error::kOutOfRange);
  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0xFF);
}

// Tests an axis of 3, one past Axis::kZ, which lights nothing.
TEST(FrameTest, RefusesToSetAPlaneAcrossAnAxisItDoesNotName) {
  Frame frame;
  // SetPlane() refuses a value no enumerator names (coding-style.md T-15).
  Axis const unnamed{static_cast<Axis>(3)};

  EXPECT_EQ(frame.SetPlane(Plane{unnamed, 0}), Error::kOutOfRange);

  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0x00);
}

// Tests an axis of 3, one past Axis::kZ, on a lit frame, which darkens
// nothing.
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

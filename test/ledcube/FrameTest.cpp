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

TEST(FrameTest, SetsAVoxel) {
  Frame frame;

  EXPECT_EQ(frame.SetVoxel(3, 1, 0), utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(1, 0), 0x08);
}

TEST(FrameTest, RefusesAVoxelBeyondTheCube) {
  Frame frame;

  EXPECT_EQ(frame.SetVoxel(8, 0, 0), Error::kOutOfRange);
}

TEST(FrameTest, ClearsAVoxel) {
  Frame frame;
  frame.SetVoxels();

  EXPECT_EQ(frame.ClearVoxel(3, 1, 0), utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(1, 0), 0xF7);
}

TEST(FrameTest, RefusesToClearAVoxelBeyondTheCube) {
  Frame frame;

  EXPECT_EQ(frame.ClearVoxel(0, 8, 0), Error::kOutOfRange);
}

TEST(FrameTest, WritesAVoxelOn) {
  Frame frame;

  EXPECT_EQ(frame.WriteVoxel(3, 1, 0, true), utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(1, 0), 0x08);
}

TEST(FrameTest, WritesAVoxelOff) {
  Frame frame;
  frame.SetVoxels();

  EXPECT_EQ(frame.WriteVoxel(3, 1, 0, false), utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(1, 0), 0xF7);
}

TEST(FrameTest, RefusesToWriteAVoxelBeyondTheCube) {
  Frame frame;

  EXPECT_EQ(frame.WriteVoxel(0, 0, 8, true), Error::kOutOfRange);
}

TEST(FrameTest, GetsAVoxelItDrew) {
  Frame frame;
  ASSERT_EQ(frame.SetVoxel(3, 1, 0), utl::Status::Ok());

  utl::Result<bool> const on{frame.GetVoxel(3, 1, 0)};

  ASSERT_TRUE(on.IsOk());
  EXPECT_TRUE(on.value());
}

TEST(FrameTest, GetsAVoxelThatIsOff) {
  Frame frame;
  ASSERT_EQ(frame.SetVoxel(3, 1, 0), utl::Status::Ok());

  utl::Result<bool> const on{frame.GetVoxel(2, 1, 0)};

  ASSERT_TRUE(on.IsOk());
  EXPECT_FALSE(on.value());
}

TEST(FrameTest, RefusesToGetAVoxelBeyondTheCube) {
  Frame const frame{};

  utl::Result<bool> const on{frame.GetVoxel(8, 0, 0)};

  EXPECT_EQ(on.status(), Error::kOutOfRange);
}

TEST(FrameTest, SetsTheVoxelsAlongX) {
  Frame frame;

  EXPECT_EQ(frame.SetVoxelsX(1, 0, 0xA5), utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(1, 0), 0xA5);
}

TEST(FrameTest, RefusesToSetVoxelsAlongXBeyondTheCube) {
  Frame frame;

  EXPECT_EQ(frame.SetVoxelsX(8, 0, 0xA5), Error::kOutOfRange);
}

TEST(FrameTest, GetsTheVoxelsAlongX) {
  Frame frame;
  frame.SetVoxelsXFast(1, 0, 0xA5);

  utl::Result<uint8_t> const voxels{frame.GetVoxelsX(1, 0)};

  ASSERT_TRUE(voxels.IsOk());
  EXPECT_EQ(voxels.value(), 0xA5);
}

TEST(FrameTest, RefusesToGetVoxelsAlongXBeyondTheCube) {
  Frame const frame{};

  utl::Result<uint8_t> const voxels{frame.GetVoxelsX(0, 8)};

  EXPECT_EQ(voxels.status(), Error::kOutOfRange);
}

TEST(FrameTest, SetsTheVoxelsAlongY) {
  Frame frame;

  EXPECT_EQ(frame.SetVoxelsY(3, 0, 0xA5), utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0x08);
  EXPECT_EQ(frame.GetVoxelsXFast(1, 0), 0x00);
  EXPECT_EQ(frame.GetVoxelsXFast(7, 0), 0x08);
}

TEST(FrameTest, RefusesToSetVoxelsAlongYBeyondTheCube) {
  Frame frame;

  EXPECT_EQ(frame.SetVoxelsY(0, 8, 0xA5), Error::kOutOfRange);
}

TEST(FrameTest, GetsTheVoxelsAlongY) {
  Frame frame;
  frame.SetVoxelsXFast(0, 0, 0x08);
  frame.SetVoxelsXFast(7, 0, 0x08);

  utl::Result<uint8_t> const voxels{frame.GetVoxelsY(3, 0)};

  ASSERT_TRUE(voxels.IsOk());
  EXPECT_EQ(voxels.value(), 0x81);
}

TEST(FrameTest, RefusesToGetVoxelsAlongYBeyondTheCube) {
  Frame const frame{};

  utl::Result<uint8_t> const voxels{frame.GetVoxelsY(8, 0)};

  EXPECT_EQ(voxels.status(), Error::kOutOfRange);
}

TEST(FrameTest, SetsTheVoxelsAlongZ) {
  Frame frame;

  EXPECT_EQ(frame.SetVoxelsZ(3, 1, 0xA5), utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(1, 0), 0x08);
  EXPECT_EQ(frame.GetVoxelsXFast(1, 1), 0x00);
  EXPECT_EQ(frame.GetVoxelsXFast(1, 7), 0x08);
}

TEST(FrameTest, RefusesToSetVoxelsAlongZBeyondTheCube) {
  Frame frame;

  EXPECT_EQ(frame.SetVoxelsZ(8, 0, 0xA5), Error::kOutOfRange);
}

TEST(FrameTest, GetsTheVoxelsAlongZ) {
  Frame frame;
  frame.SetVoxelsXFast(1, 0, 0x08);
  frame.SetVoxelsXFast(1, 7, 0x08);

  utl::Result<uint8_t> const voxels{frame.GetVoxelsZ(3, 1)};

  ASSERT_TRUE(voxels.IsOk());
  EXPECT_EQ(voxels.value(), 0x81);
}

TEST(FrameTest, RefusesToGetVoxelsAlongZBeyondTheCube) {
  Frame const frame{};

  utl::Result<uint8_t> const voxels{frame.GetVoxelsZ(0, 8)};

  EXPECT_EQ(voxels.status(), Error::kOutOfRange);
}

TEST(FrameTest, SetsAVoxelWithoutACheck) {
  Frame frame;

  frame.SetVoxelFast(3, 1, 0);

  EXPECT_EQ(frame.GetVoxelsXFast(1, 0), 0x08);
}

TEST(FrameTest, ClearsAVoxelWithoutACheck) {
  Frame frame;
  frame.SetVoxels();

  frame.ClearVoxelFast(3, 1, 0);

  EXPECT_EQ(frame.GetVoxelsXFast(1, 0), 0xF7);
}

TEST(FrameTest, WritesAVoxelWithoutACheck) {
  Frame frame;

  frame.WriteVoxelFast(3, 1, 0, true);

  EXPECT_EQ(frame.GetVoxelsXFast(1, 0), 0x08);
}

TEST(FrameTest, GetsAVoxelWithoutACheck) {
  Frame frame;
  frame.SetVoxelsXFast(1, 0, 0x08);

  EXPECT_EQ(frame.GetVoxelFast(3, 1, 0), 1);
  EXPECT_EQ(frame.GetVoxelFast(2, 1, 0), 0);
}

TEST(FrameTest, SetsTheVoxelsAlongYWithoutACheck) {
  Frame frame;

  frame.SetVoxelsYFast(3, 0, 0x81);

  EXPECT_EQ(frame.GetVoxelsYFast(3, 0), 0x81);
}

TEST(FrameTest, SetsTheVoxelsAlongZWithoutACheck) {
  Frame frame;

  frame.SetVoxelsZFast(3, 1, 0x81);

  EXPECT_EQ(frame.GetVoxelsZFast(3, 1), 0x81);
}

TEST(FrameTest, SetsEveryVoxel) {
  Frame frame;

  frame.SetVoxels();

  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0xFF);
  EXPECT_EQ(frame.GetVoxelsXFast(7, 7), 0xFF);
}

TEST(FrameTest, ClearsEveryVoxel) {
  Frame frame;
  frame.SetVoxels();

  frame.ClearVoxels();

  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0x00);
  EXPECT_EQ(frame.GetVoxelsXFast(7, 7), 0x00);
}

TEST(FrameTest, SetsAPlaneAcrossX) {
  Frame frame;

  EXPECT_EQ(frame.SetPlane(Plane{Axis::kX, 7}), utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0x80);
  EXPECT_EQ(frame.GetVoxelsXFast(7, 7), 0x80);
}

TEST(FrameTest, SetsAPlaneAcrossY) {
  Frame frame;

  EXPECT_EQ(frame.SetPlane(Plane{Axis::kY, 2}), utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(2, 0), 0xFF);
  EXPECT_EQ(frame.GetVoxelsXFast(2, 7), 0xFF);
  EXPECT_EQ(frame.GetVoxelsXFast(1, 0), 0x00);
  EXPECT_EQ(frame.GetVoxelsXFast(3, 7), 0x00);
}

TEST(FrameTest, SetsAPlaneAcrossZ) {
  Frame frame;

  EXPECT_EQ(frame.SetPlane(Plane{Axis::kZ, 0}), utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0xFF);
  EXPECT_EQ(frame.GetVoxelsXFast(7, 0), 0xFF);
  EXPECT_EQ(frame.GetVoxelsXFast(0, 1), 0x00);
}

TEST(FrameTest, ClearsAPlaneAcrossX) {
  Frame frame;
  frame.SetVoxels();

  EXPECT_EQ(frame.ClearPlane(Plane{Axis::kX, 0}), utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0xFE);
  EXPECT_EQ(frame.GetVoxelsXFast(7, 7), 0xFE);
}

TEST(FrameTest, ClearsAPlaneAcrossY) {
  Frame frame;
  frame.SetVoxels();

  EXPECT_EQ(frame.ClearPlane(Plane{Axis::kY, 7}), utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(7, 0), 0x00);
  EXPECT_EQ(frame.GetVoxelsXFast(7, 7), 0x00);
  EXPECT_EQ(frame.GetVoxelsXFast(6, 0), 0xFF);
}

TEST(FrameTest, ClearsAPlaneAcrossZ) {
  Frame frame;
  frame.SetVoxels();

  EXPECT_EQ(frame.ClearPlane(Plane{Axis::kZ, 4}), utl::Status::Ok());

  EXPECT_EQ(frame.GetVoxelsXFast(0, 4), 0x00);
  EXPECT_EQ(frame.GetVoxelsXFast(7, 4), 0x00);
  EXPECT_EQ(frame.GetVoxelsXFast(0, 3), 0xFF);
  EXPECT_EQ(frame.GetVoxelsXFast(0, 5), 0xFF);
}

TEST(FrameTest, RefusesToSetAPlaneBeyondTheCube) {
  Frame frame;

  EXPECT_EQ(frame.SetPlane(Plane{Axis::kZ, 8}), Error::kOutOfRange);
  EXPECT_EQ(frame.GetVoxelsXFast(0, 7), 0x00);
}

TEST(FrameTest, RefusesToClearAPlaneBeyondTheCube) {
  Frame frame;
  frame.SetVoxels();

  EXPECT_EQ(frame.ClearPlane(Plane{Axis::kX, 8}), Error::kOutOfRange);
  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0xFF);
}

TEST(FrameTest, RefusesToSetAPlaneAcrossAnAxisItDoesNotName) {
  Frame frame;
  // A value no enumerator names, which SetPlane() refuses (CodingStyle T-15).
  Axis const unnamed{static_cast<Axis>(3)};

  EXPECT_EQ(frame.SetPlane(Plane{unnamed, 0}), Error::kOutOfRange);

  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0x00);
}

TEST(FrameTest, RefusesToClearAPlaneAcrossAnAxisItDoesNotName) {
  Frame frame;
  frame.SetVoxels();
  // A value no enumerator names, which ClearPlane() refuses (CodingStyle T-15).
  Axis const unnamed{static_cast<Axis>(3)};

  EXPECT_EQ(frame.ClearPlane(Plane{unnamed, 0}), Error::kOutOfRange);

  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0xFF);
}

}  // namespace
}  // namespace ledcube

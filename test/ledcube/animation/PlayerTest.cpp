// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/animation/Player.h"

#include <gtest/gtest.h>
#include <stdint.h>
#include <utl/bit.h>
#include <utl/variant.h>

#include "ledcube/Error.h"
#include "ledcube/Frame.h"
#include "test/ledcube/FakeCube.h"

namespace ledcube {
namespace {

// Draws the time it was last ticked with, a byte a row at z 0, the least
// significant at y 0.
class Clock {
 public:
  void Tick(uint32_t elapsed) { elapsed_ = elapsed; }
  void Draw(Frame& frame) const {
    frame.SetVoxelsXFast(0, 0, ByteAt(0u));
    frame.SetVoxelsXFast(1, 0, ByteAt(8u));
    frame.SetVoxelsXFast(2, 0, ByteAt(16u));
    frame.SetVoxelsXFast(3, 0, ByteAt(24u));
  }

 private:
  [[nodiscard]] uint8_t ByteAt(uint8_t lowest_bit) const {
    return static_cast<uint8_t>(
        utl::Bit<uint32_t>::ShiftDown(elapsed_, lowest_bit));
  }

  uint32_t elapsed_{0u};
};

// Draws how often it was ticked, as the row at y 0 and z 0.
class Ticks {
 public:
  void Tick(uint32_t /*elapsed*/) { ++ticks_; }
  void Draw(Frame& frame) const { frame.SetVoxelsXFast(0, 0, ticks_); }

 private:
  uint8_t ticks_{0u};
};

// Draws the row it is made with, at y 0 and z 0, whatever the time.
class Row {
 public:
  explicit Row(uint8_t voxels) : voxels_{voxels} {}
  void Tick(uint32_t /*elapsed*/) {}
  void Draw(Frame& frame) const { frame.SetVoxelsXFast(0, 0, voxels_); }

 private:
  uint8_t voxels_;
};

using TestPlayer = Player<Clock, Ticks, Row>;

TEST(PlayerTest, DrawsNothingBeforeAnAnimationStarts) {
  TestPlayer player;
  FakeCube cube;

  EXPECT_EQ(player.Update(cube, 100u), Error::kNone);

  EXPECT_EQ(cube.frames_marked, 0u);
}

TEST(PlayerTest, DrawsTheAnimationItStarted) {
  TestPlayer player;
  FakeCube cube;
  player.Start<Row>(uint8_t{0x81u});

  EXPECT_EQ(player.Update(cube, 100u), Error::kNone);

  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 0x81u);
  EXPECT_EQ(cube.frames_marked, 1u);
}

TEST(PlayerTest, TicksWithNoTimeOnTheFirstUpdate) {
  TestPlayer player;
  FakeCube cube;
  player.Start<Clock>();

  EXPECT_EQ(player.Update(cube, 1000u), Error::kNone);

  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 0u);
}

TEST(PlayerTest, TicksWithTheTimeSinceTheFirstUpdate) {
  TestPlayer player;
  FakeCube cube;
  player.Start<Clock>();
  ASSERT_EQ(player.Update(cube, 1000u), Error::kNone);
  cube.waiting = false;

  EXPECT_EQ(player.Update(cube, 1042u), Error::kNone);

  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 42u);
}

TEST(PlayerTest, CountsTheTimeAcrossTheOverflowOfTheClock) {
  TestPlayer player;
  FakeCube cube;
  player.Start<Clock>();
  ASSERT_EQ(player.Update(cube, 0xFFFFFFF0u), Error::kNone);
  cube.waiting = false;

  EXPECT_EQ(player.Update(cube, 0x0000000Au), Error::kNone);

  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 0x1Au);
}

TEST(PlayerTest, TicksWithTheTimeInEachOfItsBytes) {
  TestPlayer player;
  FakeCube cube;
  player.Start<Clock>();
  ASSERT_EQ(player.Update(cube, 0x00001000u), Error::kNone);
  cube.waiting = false;

  EXPECT_EQ(player.Update(cube, 0x12346000u), Error::kNone);

  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 0x00u);
  EXPECT_EQ(cube.frame.GetVoxelsXFast(1, 0), 0x50u);
  EXPECT_EQ(cube.frame.GetVoxelsXFast(2, 0), 0x34u);
  EXPECT_EQ(cube.frame.GetVoxelsXFast(3, 0), 0x12u);
}

TEST(PlayerTest, CountsALongTimeAcrossTheOverflowOfTheClock) {
  TestPlayer player;
  FakeCube cube;
  player.Start<Clock>();
  ASSERT_EQ(player.Update(cube, 0xFFFF0000u), Error::kNone);
  cube.waiting = false;

  EXPECT_EQ(player.Update(cube, 0x00010000u), Error::kNone);

  EXPECT_EQ(cube.frame.GetVoxelsXFast(1, 0), 0x00u);
  EXPECT_EQ(cube.frame.GetVoxelsXFast(2, 0), 0x02u);
  EXPECT_EQ(cube.frame.GetVoxelsXFast(3, 0), 0x00u);
}

TEST(PlayerTest, StartsTheTimeAgainOnAStart) {
  TestPlayer player;
  FakeCube cube;
  player.Start<Clock>();
  ASSERT_EQ(player.Update(cube, 1000u), Error::kNone);
  cube.waiting = false;
  player.Start<Clock>();

  EXPECT_EQ(player.Update(cube, 1050u), Error::kNone);

  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 0u);
}

TEST(PlayerTest, MakesTheAnimationAnewOnAStart) {
  TestPlayer player;
  FakeCube cube;
  player.Start<Ticks>();
  ASSERT_EQ(player.Update(cube, 100u), Error::kNone);
  cube.waiting = false;
  player.Start<Ticks>();

  EXPECT_EQ(player.Update(cube, 110u), Error::kNone);

  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 1u);
}

TEST(PlayerTest, SwitchesToTheAnimationStartedNext) {
  TestPlayer player;
  FakeCube cube;
  player.Start<Clock>();
  ASSERT_EQ(player.Update(cube, 1005u), Error::kNone);
  cube.waiting = false;
  player.Start<Row>(uint8_t{0xFFu});

  EXPECT_EQ(player.Update(cube, 1010u), Error::kNone);

  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 0xFFu);
}

TEST(PlayerTest, DrawsNothingAfterAStop) {
  TestPlayer player;
  FakeCube cube;
  player.Start<Row>(uint8_t{0x81u});
  ASSERT_EQ(player.Update(cube, 100u), Error::kNone);
  cube.waiting = false;
  player.Stop();

  EXPECT_EQ(player.Update(cube, 110u), Error::kNone);

  EXPECT_EQ(cube.frames_marked, 1u);
}

TEST(PlayerTest, DrawsAgainOnAStartAfterAStop) {
  TestPlayer player;
  FakeCube cube;
  player.Start<Row>(uint8_t{0x81u});
  ASSERT_EQ(player.Update(cube, 100u), Error::kNone);
  cube.waiting = false;
  player.Stop();
  player.Start<Row>(uint8_t{0x18u});

  EXPECT_EQ(player.Update(cube, 110u), Error::kNone);

  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 0x18u);
}

TEST(PlayerTest, DrawsNothingOnAStopBeforeAStart) {
  TestPlayer player;
  FakeCube cube;
  player.Stop();

  EXPECT_EQ(player.Update(cube, 100u), Error::kNone);

  EXPECT_EQ(cube.frames_marked, 0u);
}

TEST(PlayerTest, ReportsAFrameThatWaitsToBeShown) {
  TestPlayer player;
  FakeCube cube;
  cube.waiting = true;
  player.Start<Row>(uint8_t{0x81u});

  EXPECT_EQ(player.Update(cube, 100u), Error::kWrongState);

  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 0u);
  EXPECT_EQ(cube.frames_marked, 0u);
}

TEST(PlayerTest, TicksWhileAFrameWaitsToBeShown) {
  TestPlayer player;
  FakeCube cube;
  player.Start<Ticks>();
  ASSERT_EQ(player.Update(cube, 100u), Error::kNone);
  ASSERT_EQ(player.Update(cube, 110u), Error::kWrongState);
  cube.waiting = false;

  EXPECT_EQ(player.Update(cube, 120u), Error::kNone);

  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 3u);
}

TEST(PlayerTest, ReportsACubeThatDoesNotRun) {
  TestPlayer player;
  FakeCube cube;
  cube.running = false;
  player.Start<Row>(uint8_t{0x81u});

  EXPECT_EQ(player.Update(cube, 100u), Error::kWrongState);
}

// For StartAt(), which makes each animation by its default constructor.
using DefaultPlayer = Player<Clock, Ticks>;

TEST(PlayerTest, StartsTheAnimationAtAnIndex) {
  DefaultPlayer player;
  FakeCube cube;

  EXPECT_EQ(player.StartAt(1u), Error::kNone);

  ASSERT_EQ(player.Update(cube, 100u), Error::kNone);
  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 1u);
}

TEST(PlayerTest, StartsTheFirstAnimationAtIndexZero) {
  DefaultPlayer player;
  FakeCube cube;
  ASSERT_EQ(player.StartAt(0u), Error::kNone);
  ASSERT_EQ(player.Update(cube, 1000u), Error::kNone);
  cube.waiting = false;

  EXPECT_EQ(player.Update(cube, 1042u), Error::kNone);

  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 42u);
}

TEST(PlayerTest, MakesTheAnimationAnewAtAnIndex) {
  DefaultPlayer player;
  FakeCube cube;
  ASSERT_EQ(player.StartAt(1u), Error::kNone);
  ASSERT_EQ(player.Update(cube, 100u), Error::kNone);
  cube.waiting = false;
  ASSERT_EQ(player.StartAt(1u), Error::kNone);

  EXPECT_EQ(player.Update(cube, 110u), Error::kNone);

  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 1u);
}

TEST(PlayerTest, RefusesAnIndexBeyondItsAnimations) {
  DefaultPlayer player;
  FakeCube cube;
  ASSERT_EQ(player.StartAt(1u), Error::kNone);
  ASSERT_EQ(player.Update(cube, 100u), Error::kNone);
  cube.waiting = false;

  EXPECT_EQ(player.StartAt(2u), Error::kOutOfRange);

  ASSERT_EQ(player.Update(cube, 110u), Error::kNone);
  EXPECT_EQ(cube.frame.GetVoxelsXFast(0, 0), 2u);
}

// The visitors take no animation as well, as a variant's visit asks, though
// the Player draws nothing then.
TEST(DrawAnimationTest, DrawsNothingForNoAnimation) {
  Frame frame;
  frame.SetVoxels();

  internal::DrawAnimation{frame}(utl::monostate{});

  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0xFFu);
}

}  // namespace
}  // namespace ledcube

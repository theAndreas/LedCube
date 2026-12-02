// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/LedCube.h"

#include <gtest/gtest.h>
#include <stddef.h>
#include <stdint.h>
#include <utl/bit.h>

#include <map>
#include <vector>

#include "Arduino.h"
#include "ledcube/Error.h"

namespace ledcube {

// Every member, not only those a test calls: gcov counts a member of a
// template only where it is instantiated, so one no test calls would be
// missing from the coverage, not shown as a gap (ROADMAP T-12).
template class LedCube<13, 11, 12>;

namespace {

constexpr uint8_t kDataPin{13};
constexpr uint8_t kClockPin{11};
constexpr uint8_t kStoragePin{12};

using Cube = LedCube<kDataPin, kClockPin, kStoragePin>;
using Bytes = std::vector<uint8_t>;

// A chain of 74HC595 on the pins above, fed the writes the mock recorded: on
// each rising edge of the clock it shifts in the level of the data pin, and on
// each rising edge of the storage pin it takes over the bytes shifted in since
// the edge before. Each byte is assembled from its most significant bit, in the
// order the bytes were shifted in. A write to a pin that is not an output
// switches its pull-up on the AVR and drives no edge, so the chain ignores it.
class ShiftRegisterChain {
 public:
  explicit ShiftRegisterChain(std::vector<PinWrite> const& writes) {
    for (PinWrite const& write : writes) {
      Apply(write);
    }
  }

  [[nodiscard]] std::vector<Bytes> const& latched() const { return latched_; }

 private:
  void Apply(PinWrite write) {
    if (write.mode != OUTPUT) {
      return;
    }
    bool const rising{(write.level == HIGH) && (levels_[write.pin] == LOW)};
    levels_[write.pin] = write.level;
    if (rising && (write.pin == kClockPin)) {
      ShiftIn(levels_[kDataPin]);
    }
    if (rising && (write.pin == kStoragePin)) {
      latched_.push_back(shifted_);
      shifted_.clear();
      bit_count_ = 0;
    }
  }

  void ShiftIn(uint8_t level) {
    if ((bit_count_ % 8) == 0) {
      shifted_.push_back(0);
    }
    uint8_t const moved{utl::Bit<uint8_t>::ShiftUp(shifted_.back(), 1u)};
    shifted_.back() = utl::Bit<uint8_t>::WriteBit(moved, 0u, level == HIGH);
    ++bit_count_;
  }

  std::map<uint8_t, uint8_t> levels_;
  Bytes shifted_;
  size_t bit_count_{0};
  std::vector<Bytes> latched_;
};

class LedCubeTest : public ::testing::Test {
 protected:
  void TearDown() override { mock_pins = MockPins{}; }

  // What the shift registers took over since the last ForgetWrites().
  static std::vector<Bytes> Latched() {
    return ShiftRegisterChain{mock_pins.writes}.latched();
  }

  static void ForgetWrites() { mock_pins.writes.clear(); }

  static void RunTasks(Cube& cube, uint8_t count) {
    for (uint8_t i{0}; i < count; ++i) {
      cube.Update();
    }
  }

  // Runs `count` times the eight tasks of a frame.
  static void RunFrames(Cube& cube, uint16_t count) {
    for (uint16_t i{0}; i < count; ++i) {
      RunTasks(cube, 8);
    }
  }

  static void Start(Cube& cube) {
    cube.Begin();
    ASSERT_EQ(cube.Start(), Error::kNone);
  }

  // Shows the frame drawn since Start(): marks it ready, and runs the tasks of
  // the eight layers and the one that swaps the frames.
  static void ShowNextFrame(Cube& cube) {
    ASSERT_EQ(cube.SetNextFrameReady(), Error::kNone);
    RunTasks(cube, 9);
  }

  // Starts the cube and marks its next frame ready, which Update() has not
  // shown yet: until it does, it may copy into the next frame at any time.
  static void MarkTheNextFrameReady(Cube& cube) {
    Start(cube);
    ASSERT_EQ(cube.SetNextFrameReady(), Error::kNone);
  }
};

TEST_F(LedCubeTest, SetsItsPinsAsOutputsOnBegin) {
  Cube cube;

  cube.Begin();

  EXPECT_EQ(mock_pins.modes[kDataPin], OUTPUT);
  EXPECT_EQ(mock_pins.modes[kClockPin], OUTPUT);
  EXPECT_EQ(mock_pins.modes[kStoragePin], OUTPUT);
}

TEST_F(LedCubeTest, ClearsTheShiftRegistersOnBegin) {
  Cube cube;

  cube.Begin();

  EXPECT_EQ(Latched(), (std::vector<Bytes>{{0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                                            0x00, 0x00, 0x00}}));
}

TEST_F(LedCubeTest, StartsAfterBegin) {
  Cube cube;
  cube.Begin();

  EXPECT_EQ(cube.Start(), Error::kNone);
}

TEST_F(LedCubeTest, RefusesToStartBeforeBegin) {
  Cube cube;

  EXPECT_EQ(cube.Start(), Error::kWrongState);
}

TEST_F(LedCubeTest, RefusesToStartWhileRunning) {
  Cube cube;
  cube.Begin();
  ASSERT_EQ(cube.Start(), Error::kNone);

  EXPECT_EQ(cube.Start(), Error::kWrongState);
}

TEST_F(LedCubeTest, HasNoStateBeforeBegin) {
  Cube cube;

  EXPECT_EQ(cube.state(), CubeState::kNone);
}

TEST_F(LedCubeTest, IsReadyAfterBegin) {
  Cube cube;

  cube.Begin();

  EXPECT_EQ(cube.state(), CubeState::kReady);
}

TEST_F(LedCubeTest, IsRunningAfterStart) {
  Cube cube;
  cube.Begin();

  ASSERT_EQ(cube.Start(), Error::kNone);

  EXPECT_EQ(cube.state(), CubeState::kRunning);
}

TEST_F(LedCubeTest, IsStoppedAfterStop) {
  Cube cube;
  Start(cube);

  ASSERT_EQ(cube.Stop(), Error::kNone);

  EXPECT_EQ(cube.state(), CubeState::kStopped);
}

TEST_F(LedCubeTest, StartsAtTheFirstLayer) {
  Cube cube;

  Start(cube);

  EXPECT_EQ(cube.current_layer(), 0);
}

TEST_F(LedCubeTest, CountsTheLayerOnEachTask) {
  Cube cube;
  Start(cube);

  cube.Update();

  EXPECT_EQ(cube.current_layer(), 1);
}

TEST_F(LedCubeTest, HasTheNextFrameNotReadyAtStart) {
  Cube cube;

  Start(cube);

  EXPECT_FALSE(cube.next_frame_ready());
}

TEST_F(LedCubeTest, MarksTheNextFrameReady) {
  Cube cube;
  Start(cube);

  ASSERT_EQ(cube.SetNextFrameReady(), Error::kNone);

  EXPECT_TRUE(cube.next_frame_ready());
}

TEST_F(LedCubeTest, ClearsTheMarkWhenItShowsTheNextFrame) {
  Cube cube;
  Start(cube);

  ShowNextFrame(cube);

  EXPECT_FALSE(cube.next_frame_ready());
}

TEST_F(LedCubeTest, DrawsTheNextFrameOnTheShownOne) {
  Cube cube;
  Start(cube);
  ASSERT_EQ(cube.SetVoxel(3, 1, 0), Error::kNone);
  ShowNextFrame(cube);
  ASSERT_EQ(cube.SetVoxel(5, 1, 0), Error::kNone);

  ShowNextFrame(cube);

  EXPECT_EQ(cube.GetVoxelsXFast(1, 0), 0x28);
}

TEST_F(LedCubeTest, StartsAgainAfterStop) {
  Cube cube;
  cube.Begin();
  ASSERT_EQ(cube.Start(), Error::kNone);
  ASSERT_EQ(cube.Stop(), Error::kNone);

  EXPECT_EQ(cube.Start(), Error::kNone);
}

TEST_F(LedCubeTest, RefusesAVoxelBeyondTheCube) {
  Cube cube;

  EXPECT_EQ(cube.SetVoxel(8, 0, 0), Error::kOutOfRange);
}

TEST_F(LedCubeTest, ShiftsNothingBeforeStart) {
  Cube cube;
  cube.Begin();
  ForgetWrites();

  cube.Update();

  EXPECT_TRUE(mock_pins.writes.empty());
}

TEST_F(LedCubeTest, ShowsTheFirstLayerOnTheFirstTask) {
  Cube cube;
  cube.Begin();
  ASSERT_EQ(cube.Start(), Error::kNone);
  ForgetWrites();

  cube.Update();

  EXPECT_EQ(Latched(), (std::vector<Bytes>{{0x01, 0x00, 0x00, 0x00, 0x00, 0x00,
                                            0x00, 0x00, 0x00}}));
}

TEST_F(LedCubeTest, ShowsTheNextLayerOnEachTask) {
  Cube cube;
  cube.Begin();
  ASSERT_EQ(cube.Start(), Error::kNone);
  cube.Update();
  ForgetWrites();

  cube.Update();

  EXPECT_EQ(Latched(), (std::vector<Bytes>{{0x02, 0x00, 0x00, 0x00, 0x00, 0x00,
                                            0x00, 0x00, 0x00}}));
}

TEST_F(LedCubeTest, ShowsTheNextFrameAfterTheLastLayer) {
  Cube cube;
  cube.Begin();
  ASSERT_EQ(cube.Start(), Error::kNone);
  ASSERT_EQ(cube.SetVoxel(3, 1, 0), Error::kNone);
  ASSERT_EQ(cube.SetNextFrameReady(), Error::kNone);
  RunTasks(cube, 8);
  ForgetWrites();

  cube.Update();

  EXPECT_EQ(Latched(), (std::vector<Bytes>{{0x01, 0x00, 0x08, 0x00, 0x00, 0x00,
                                            0x00, 0x00, 0x00}}));
}

TEST_F(LedCubeTest, KeepsTheFrameWhileTheNextIsNotReady) {
  Cube cube;
  cube.Begin();
  ASSERT_EQ(cube.Start(), Error::kNone);
  ASSERT_EQ(cube.SetVoxel(3, 1, 0), Error::kNone);
  RunTasks(cube, 8);
  ForgetWrites();

  cube.Update();

  EXPECT_EQ(Latched(), (std::vector<Bytes>{{0x01, 0x00, 0x00, 0x00, 0x00, 0x00,
                                            0x00, 0x00, 0x00}}));
}

TEST_F(LedCubeTest, KeepsTheFrameForItsDuration) {
  Cube cube;
  cube.SetFrameDuration(2);
  cube.Begin();
  ASSERT_EQ(cube.Start(), Error::kNone);
  ASSERT_EQ(cube.SetVoxel(3, 1, 0), Error::kNone);
  ASSERT_EQ(cube.SetNextFrameReady(), Error::kNone);
  RunTasks(cube, 8);
  ForgetWrites();

  cube.Update();

  EXPECT_EQ(Latched(), (std::vector<Bytes>{{0x01, 0x00, 0x00, 0x00, 0x00, 0x00,
                                            0x00, 0x00, 0x00}}));
}

TEST_F(LedCubeTest, RefusesToStopBeforeStart) {
  Cube cube;
  cube.Begin();

  EXPECT_EQ(cube.Stop(), Error::kWrongState);
}

TEST_F(LedCubeTest, DarkensTheCubeOnStop) {
  Cube cube;
  Start(cube);
  ASSERT_EQ(cube.SetVoxels(), Error::kNone);
  ShowNextFrame(cube);
  ForgetWrites();

  ASSERT_EQ(cube.Stop(), Error::kNone);

  EXPECT_EQ(Latched(), (std::vector<Bytes>{{0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                                            0x00, 0x00, 0x00}}));
}

TEST_F(LedCubeTest, ShiftsNothingWhenItRefusesToStop) {
  Cube cube;
  cube.Begin();
  ForgetWrites();

  ASSERT_EQ(cube.Stop(), Error::kWrongState);

  EXPECT_TRUE(mock_pins.writes.empty());
}

TEST_F(LedCubeTest, RefusesToMarkTheNextFrameReadyBeforeStart) {
  Cube cube;
  cube.Begin();

  EXPECT_EQ(cube.SetNextFrameReady(), Error::kWrongState);
}

TEST_F(LedCubeTest, ClearsAVoxel) {
  Cube cube;
  Start(cube);
  ASSERT_EQ(cube.SetVoxels(), Error::kNone);

  EXPECT_EQ(cube.ClearVoxel(3, 1, 0), Error::kNone);

  ShowNextFrame(cube);
  EXPECT_EQ(cube.GetVoxelsXFast(1, 0), 0xF7);
}

TEST_F(LedCubeTest, RefusesToClearAVoxelBeyondTheCube) {
  Cube cube;

  EXPECT_EQ(cube.ClearVoxel(0, 8, 0), Error::kOutOfRange);
}

TEST_F(LedCubeTest, WritesAVoxelOn) {
  Cube cube;
  Start(cube);

  EXPECT_EQ(cube.WriteVoxel(3, 1, 0, true), Error::kNone);

  ShowNextFrame(cube);
  EXPECT_EQ(cube.GetVoxelsXFast(1, 0), 0x08);
}

TEST_F(LedCubeTest, WritesAVoxelOff) {
  Cube cube;
  Start(cube);
  ASSERT_EQ(cube.SetVoxels(), Error::kNone);

  EXPECT_EQ(cube.WriteVoxel(3, 1, 0, false), Error::kNone);

  ShowNextFrame(cube);
  EXPECT_EQ(cube.GetVoxelsXFast(1, 0), 0xF7);
}

TEST_F(LedCubeTest, RefusesToWriteAVoxelBeyondTheCube) {
  Cube cube;

  EXPECT_EQ(cube.WriteVoxel(0, 0, 8, true), Error::kOutOfRange);
}

TEST_F(LedCubeTest, GetsAVoxelItDrew) {
  Cube cube;
  ASSERT_EQ(cube.SetVoxel(3, 1, 0), Error::kNone);
  bool on{false};

  EXPECT_EQ(cube.GetVoxel(3, 1, 0, &on), Error::kNone);

  EXPECT_TRUE(on);
}

TEST_F(LedCubeTest, GetsAVoxelThatIsOff) {
  Cube cube;
  ASSERT_EQ(cube.SetVoxel(3, 1, 0), Error::kNone);
  bool on{true};

  EXPECT_EQ(cube.GetVoxel(2, 1, 0, &on), Error::kNone);

  EXPECT_FALSE(on);
}

TEST_F(LedCubeTest, RefusesToGetAVoxelBeyondTheCube) {
  Cube cube;
  bool on{false};

  EXPECT_EQ(cube.GetVoxel(8, 0, 0, &on), Error::kOutOfRange);
}

TEST_F(LedCubeTest, SetsTheVoxelsAlongX) {
  Cube cube;
  Start(cube);

  EXPECT_EQ(cube.SetVoxelsX(1, 0, 0xA5), Error::kNone);

  ShowNextFrame(cube);
  EXPECT_EQ(cube.GetVoxelsXFast(1, 0), 0xA5);
}

TEST_F(LedCubeTest, RefusesToSetVoxelsAlongXBeyondTheCube) {
  Cube cube;

  EXPECT_EQ(cube.SetVoxelsX(8, 0, 0xA5), Error::kOutOfRange);
}

TEST_F(LedCubeTest, GetsTheVoxelsAlongX) {
  Cube cube;
  cube.SetVoxelsXFast(1, 0, 0xA5);
  uint8_t voxels{0};

  EXPECT_EQ(cube.GetVoxelsX(1, 0, &voxels), Error::kNone);

  EXPECT_EQ(voxels, 0xA5);
}

TEST_F(LedCubeTest, RefusesToGetVoxelsAlongXBeyondTheCube) {
  Cube cube;
  uint8_t voxels{0};

  EXPECT_EQ(cube.GetVoxelsX(0, 8, &voxels), Error::kOutOfRange);
}

TEST_F(LedCubeTest, SetsTheVoxelsAlongY) {
  Cube cube;
  Start(cube);

  EXPECT_EQ(cube.SetVoxelsY(3, 0, 0xA5), Error::kNone);

  ShowNextFrame(cube);
  EXPECT_EQ(cube.GetVoxelsXFast(0, 0), 0x08);
  EXPECT_EQ(cube.GetVoxelsXFast(1, 0), 0x00);
  EXPECT_EQ(cube.GetVoxelsXFast(7, 0), 0x08);
}

TEST_F(LedCubeTest, RefusesToSetVoxelsAlongYBeyondTheCube) {
  Cube cube;

  EXPECT_EQ(cube.SetVoxelsY(0, 8, 0xA5), Error::kOutOfRange);
}

TEST_F(LedCubeTest, GetsTheVoxelsAlongY) {
  Cube cube;
  cube.SetVoxelsXFast(0, 0, 0x08);
  cube.SetVoxelsXFast(7, 0, 0x08);
  uint8_t voxels{0};

  EXPECT_EQ(cube.GetVoxelsY(3, 0, &voxels), Error::kNone);

  EXPECT_EQ(voxels, 0x81);
}

TEST_F(LedCubeTest, RefusesToGetVoxelsAlongYBeyondTheCube) {
  Cube cube;
  uint8_t voxels{0};

  EXPECT_EQ(cube.GetVoxelsY(8, 0, &voxels), Error::kOutOfRange);
}

TEST_F(LedCubeTest, SetsTheVoxelsAlongZ) {
  Cube cube;
  Start(cube);

  EXPECT_EQ(cube.SetVoxelsZ(3, 1, 0xA5), Error::kNone);

  ShowNextFrame(cube);
  EXPECT_EQ(cube.GetVoxelsXFast(1, 0), 0x08);
  EXPECT_EQ(cube.GetVoxelsXFast(1, 1), 0x00);
  EXPECT_EQ(cube.GetVoxelsXFast(1, 7), 0x08);
}

TEST_F(LedCubeTest, RefusesToSetVoxelsAlongZBeyondTheCube) {
  Cube cube;

  EXPECT_EQ(cube.SetVoxelsZ(8, 0, 0xA5), Error::kOutOfRange);
}

TEST_F(LedCubeTest, GetsTheVoxelsAlongZ) {
  Cube cube;
  cube.SetVoxelsXFast(1, 0, 0x08);
  cube.SetVoxelsXFast(1, 7, 0x08);
  uint8_t voxels{0};

  EXPECT_EQ(cube.GetVoxelsZ(3, 1, &voxels), Error::kNone);

  EXPECT_EQ(voxels, 0x81);
}

TEST_F(LedCubeTest, RefusesToGetVoxelsAlongZBeyondTheCube) {
  Cube cube;
  uint8_t voxels{0};

  EXPECT_EQ(cube.GetVoxelsZ(0, 8, &voxels), Error::kOutOfRange);
}

TEST_F(LedCubeTest, SetsAVoxelWithoutACheck) {
  Cube cube;
  Start(cube);

  cube.SetVoxelFast(3, 1, 0);

  ShowNextFrame(cube);
  EXPECT_EQ(cube.GetVoxelsXFast(1, 0), 0x08);
}

TEST_F(LedCubeTest, ClearsAVoxelWithoutACheck) {
  Cube cube;
  Start(cube);
  ASSERT_EQ(cube.SetVoxels(), Error::kNone);

  cube.ClearVoxelFast(3, 1, 0);

  ShowNextFrame(cube);
  EXPECT_EQ(cube.GetVoxelsXFast(1, 0), 0xF7);
}

TEST_F(LedCubeTest, WritesAVoxelWithoutACheck) {
  Cube cube;
  Start(cube);

  cube.WriteVoxelFast(3, 1, 0, true);

  ShowNextFrame(cube);
  EXPECT_EQ(cube.GetVoxelsXFast(1, 0), 0x08);
}

TEST_F(LedCubeTest, GetsAVoxelWithoutACheck) {
  Cube cube;
  cube.SetVoxelsXFast(1, 0, 0x08);

  EXPECT_EQ(cube.GetVoxelFast(3, 1, 0), 1);
  EXPECT_EQ(cube.GetVoxelFast(2, 1, 0), 0);
}

TEST_F(LedCubeTest, SetsTheVoxelsAlongYWithoutACheck) {
  Cube cube;
  Start(cube);

  cube.SetVoxelsYFast(3, 0, 0x81);

  ShowNextFrame(cube);
  EXPECT_EQ(cube.GetVoxelsYFast(3, 0), 0x81);
}

TEST_F(LedCubeTest, SetsTheVoxelsAlongZWithoutACheck) {
  Cube cube;
  Start(cube);

  cube.SetVoxelsZFast(3, 1, 0x81);

  ShowNextFrame(cube);
  EXPECT_EQ(cube.GetVoxelsZFast(3, 1), 0x81);
}

TEST_F(LedCubeTest, SetsEveryVoxel) {
  Cube cube;
  Start(cube);

  EXPECT_EQ(cube.SetVoxels(), Error::kNone);

  ShowNextFrame(cube);
  EXPECT_EQ(cube.GetVoxelsXFast(0, 0), 0xFF);
  EXPECT_EQ(cube.GetVoxelsXFast(7, 7), 0xFF);
}

TEST_F(LedCubeTest, ClearsEveryVoxel) {
  Cube cube;
  Start(cube);
  ASSERT_EQ(cube.SetVoxels(), Error::kNone);

  EXPECT_EQ(cube.ClearVoxels(), Error::kNone);

  ShowNextFrame(cube);
  EXPECT_EQ(cube.GetVoxelsXFast(0, 0), 0x00);
  EXPECT_EQ(cube.GetVoxelsXFast(7, 7), 0x00);
}

TEST_F(LedCubeTest, RefusesToSetAVoxelWhileTheNextFrameIsReady) {
  Cube cube;
  MarkTheNextFrameReady(cube);

  EXPECT_EQ(cube.SetVoxel(3, 1, 0), Error::kWrongState);

  EXPECT_EQ(cube.GetVoxelsXFast(1, 0), 0x00);
}

TEST_F(LedCubeTest, RefusesToClearAVoxelWhileTheNextFrameIsReady) {
  Cube cube;
  cube.SetVoxelsXFast(1, 0, 0xFF);
  MarkTheNextFrameReady(cube);

  EXPECT_EQ(cube.ClearVoxel(3, 1, 0), Error::kWrongState);

  EXPECT_EQ(cube.GetVoxelsXFast(1, 0), 0xFF);
}

TEST_F(LedCubeTest, RefusesToWriteAVoxelWhileTheNextFrameIsReady) {
  Cube cube;
  MarkTheNextFrameReady(cube);

  EXPECT_EQ(cube.WriteVoxel(3, 1, 0, true), Error::kWrongState);

  EXPECT_EQ(cube.GetVoxelsXFast(1, 0), 0x00);
}

TEST_F(LedCubeTest, RefusesToGetAVoxelWhileTheNextFrameIsReady) {
  Cube cube;
  cube.SetVoxelFast(3, 1, 0);
  MarkTheNextFrameReady(cube);
  bool on{false};

  EXPECT_EQ(cube.GetVoxel(3, 1, 0, &on), Error::kWrongState);

  EXPECT_FALSE(on);
}

TEST_F(LedCubeTest, RefusesToSetVoxelsAlongXWhileTheNextFrameIsReady) {
  Cube cube;
  MarkTheNextFrameReady(cube);

  EXPECT_EQ(cube.SetVoxelsX(1, 0, 0xA5), Error::kWrongState);

  EXPECT_EQ(cube.GetVoxelsXFast(1, 0), 0x00);
}

TEST_F(LedCubeTest, RefusesToSetVoxelsAlongYWhileTheNextFrameIsReady) {
  Cube cube;
  MarkTheNextFrameReady(cube);

  EXPECT_EQ(cube.SetVoxelsY(3, 0, 0x81), Error::kWrongState);

  EXPECT_EQ(cube.GetVoxelsYFast(3, 0), 0x00);
}

TEST_F(LedCubeTest, RefusesToSetVoxelsAlongZWhileTheNextFrameIsReady) {
  Cube cube;
  MarkTheNextFrameReady(cube);

  EXPECT_EQ(cube.SetVoxelsZ(3, 1, 0x81), Error::kWrongState);

  EXPECT_EQ(cube.GetVoxelsZFast(3, 1), 0x00);
}

TEST_F(LedCubeTest, RefusesToGetVoxelsAlongXWhileTheNextFrameIsReady) {
  Cube cube;
  cube.SetVoxelsXFast(1, 0, 0xA5);
  MarkTheNextFrameReady(cube);
  uint8_t voxels{0};

  EXPECT_EQ(cube.GetVoxelsX(1, 0, &voxels), Error::kWrongState);

  EXPECT_EQ(voxels, 0x00);
}

TEST_F(LedCubeTest, RefusesToGetVoxelsAlongYWhileTheNextFrameIsReady) {
  Cube cube;
  cube.SetVoxelsYFast(3, 0, 0x81);
  MarkTheNextFrameReady(cube);
  uint8_t voxels{0};

  EXPECT_EQ(cube.GetVoxelsY(3, 0, &voxels), Error::kWrongState);

  EXPECT_EQ(voxels, 0x00);
}

TEST_F(LedCubeTest, RefusesToGetVoxelsAlongZWhileTheNextFrameIsReady) {
  Cube cube;
  cube.SetVoxelsZFast(3, 1, 0x81);
  MarkTheNextFrameReady(cube);
  uint8_t voxels{0};

  EXPECT_EQ(cube.GetVoxelsZ(3, 1, &voxels), Error::kWrongState);

  EXPECT_EQ(voxels, 0x00);
}

TEST_F(LedCubeTest, RefusesToSetEveryVoxelWhileTheNextFrameIsReady) {
  Cube cube;
  MarkTheNextFrameReady(cube);

  EXPECT_EQ(cube.SetVoxels(), Error::kWrongState);

  EXPECT_EQ(cube.GetVoxelsXFast(0, 0), 0x00);
}

TEST_F(LedCubeTest, RefusesToClearEveryVoxelWhileTheNextFrameIsReady) {
  Cube cube;
  cube.SetVoxelsXFast(0, 0, 0xFF);
  MarkTheNextFrameReady(cube);

  EXPECT_EQ(cube.ClearVoxels(), Error::kWrongState);

  EXPECT_EQ(cube.GetVoxelsXFast(0, 0), 0xFF);
}

TEST_F(LedCubeTest, DrawsAgainOnceTheNextFrameIsShown) {
  Cube cube;
  MarkTheNextFrameReady(cube);
  RunTasks(cube, 9);

  EXPECT_EQ(cube.SetVoxel(3, 1, 0), Error::kNone);
}

TEST_F(LedCubeTest, ShowsTheNextFrameOnceItsDurationIsOver) {
  Cube cube;
  cube.SetFrameDuration(2);
  Start(cube);
  ASSERT_EQ(cube.SetVoxel(3, 1, 0), Error::kNone);
  ASSERT_EQ(cube.SetNextFrameReady(), Error::kNone);
  RunFrames(cube, 2);
  ForgetWrites();

  cube.Update();

  EXPECT_EQ(Latched(), (std::vector<Bytes>{{0x01, 0x00, 0x08, 0x00, 0x00, 0x00,
                                            0x00, 0x00, 0x00}}));
}

TEST_F(LedCubeTest, ShowsAFrameMarkedAfterItsDurationAtTheNextRefresh) {
  Cube cube;
  cube.SetFrameDuration(2);
  Start(cube);
  RunFrames(cube, 3);
  ASSERT_EQ(cube.SetVoxel(3, 1, 0), Error::kNone);
  ASSERT_EQ(cube.SetNextFrameReady(), Error::kNone);
  ForgetWrites();

  cube.Update();

  EXPECT_EQ(Latched(), (std::vector<Bytes>{{0x01, 0x00, 0x08, 0x00, 0x00, 0x00,
                                            0x00, 0x00, 0x00}}));
}

TEST_F(LedCubeTest, KeepsTheFrameItShowedForItsDurationAsWell) {
  Cube cube;
  cube.SetFrameDuration(2);
  Start(cube);
  ASSERT_EQ(cube.SetNextFrameReady(), Error::kNone);
  RunFrames(cube, 2);
  cube.Update();
  ASSERT_FALSE(cube.next_frame_ready());
  ASSERT_EQ(cube.SetVoxel(3, 1, 0), Error::kNone);
  ASSERT_EQ(cube.SetNextFrameReady(), Error::kNone);
  RunTasks(cube, 7);
  ForgetWrites();

  cube.Update();

  EXPECT_EQ(Latched(), (std::vector<Bytes>{{0x01, 0x00, 0x00, 0x00, 0x00, 0x00,
                                            0x00, 0x00, 0x00}}));
}

TEST_F(LedCubeTest, CountsTheRefreshesBeyondTheLongestDuration) {
  Cube cube;
  cube.SetFrameDuration(255);
  Start(cube);
  RunFrames(cube, 300);
  ASSERT_EQ(cube.SetVoxel(3, 1, 0), Error::kNone);
  ASSERT_EQ(cube.SetNextFrameReady(), Error::kNone);
  ForgetWrites();

  cube.Update();

  EXPECT_EQ(Latched(), (std::vector<Bytes>{{0x01, 0x00, 0x08, 0x00, 0x00, 0x00,
                                            0x00, 0x00, 0x00}}));
}

TEST_F(LedCubeTest, SetsAPlaneAcrossX) {
  Cube cube;

  EXPECT_EQ(cube.SetPlane(Axis::kX, 7), Error::kNone);

  EXPECT_EQ(cube.GetVoxelsXFast(0, 0), 0x80);
  EXPECT_EQ(cube.GetVoxelsXFast(7, 7), 0x80);
}

TEST_F(LedCubeTest, SetsAPlaneAcrossY) {
  Cube cube;

  EXPECT_EQ(cube.SetPlane(Axis::kY, 2), Error::kNone);

  EXPECT_EQ(cube.GetVoxelsXFast(2, 0), 0xFF);
  EXPECT_EQ(cube.GetVoxelsXFast(2, 7), 0xFF);
  EXPECT_EQ(cube.GetVoxelsXFast(1, 0), 0x00);
  EXPECT_EQ(cube.GetVoxelsXFast(3, 7), 0x00);
}

TEST_F(LedCubeTest, SetsAPlaneAcrossZ) {
  Cube cube;

  EXPECT_EQ(cube.SetPlane(Axis::kZ, 0), Error::kNone);

  EXPECT_EQ(cube.GetVoxelsXFast(0, 0), 0xFF);
  EXPECT_EQ(cube.GetVoxelsXFast(7, 0), 0xFF);
  EXPECT_EQ(cube.GetVoxelsXFast(0, 1), 0x00);
}

TEST_F(LedCubeTest, ClearsAPlaneAcrossX) {
  Cube cube;
  ASSERT_EQ(cube.SetVoxels(), Error::kNone);

  EXPECT_EQ(cube.ClearPlane(Axis::kX, 0), Error::kNone);

  EXPECT_EQ(cube.GetVoxelsXFast(0, 0), 0xFE);
  EXPECT_EQ(cube.GetVoxelsXFast(7, 7), 0xFE);
}

TEST_F(LedCubeTest, ClearsAPlaneAcrossY) {
  Cube cube;
  ASSERT_EQ(cube.SetVoxels(), Error::kNone);

  EXPECT_EQ(cube.ClearPlane(Axis::kY, 7), Error::kNone);

  EXPECT_EQ(cube.GetVoxelsXFast(7, 0), 0x00);
  EXPECT_EQ(cube.GetVoxelsXFast(7, 7), 0x00);
  EXPECT_EQ(cube.GetVoxelsXFast(6, 0), 0xFF);
}

TEST_F(LedCubeTest, ClearsAPlaneAcrossZ) {
  Cube cube;
  ASSERT_EQ(cube.SetVoxels(), Error::kNone);

  EXPECT_EQ(cube.ClearPlane(Axis::kZ, 4), Error::kNone);

  EXPECT_EQ(cube.GetVoxelsXFast(0, 4), 0x00);
  EXPECT_EQ(cube.GetVoxelsXFast(7, 4), 0x00);
  EXPECT_EQ(cube.GetVoxelsXFast(0, 3), 0xFF);
  EXPECT_EQ(cube.GetVoxelsXFast(0, 5), 0xFF);
}

TEST_F(LedCubeTest, RefusesToSetAPlaneBeyondTheCube) {
  Cube cube;

  EXPECT_EQ(cube.SetPlane(Axis::kZ, 8), Error::kOutOfRange);
}

TEST_F(LedCubeTest, RefusesToClearAPlaneBeyondTheCube) {
  Cube cube;

  EXPECT_EQ(cube.ClearPlane(Axis::kX, 8), Error::kOutOfRange);
}

TEST_F(LedCubeTest, RefusesAPlaneAcrossAnAxisItDoesNotName) {
  Cube cube;
  // A value no enumerator names, which SetPlane() refuses (CodingStyle T-15).
  Axis const unnamed{static_cast<Axis>(3)};

  EXPECT_EQ(cube.SetPlane(unnamed, 0), Error::kOutOfRange);

  EXPECT_EQ(cube.GetVoxelsXFast(0, 0), 0x00);
}

TEST_F(LedCubeTest, RefusesToSetAPlaneWhileTheNextFrameIsReady) {
  Cube cube;
  MarkTheNextFrameReady(cube);

  EXPECT_EQ(cube.SetPlane(Axis::kZ, 0), Error::kWrongState);

  EXPECT_EQ(cube.GetVoxelsXFast(0, 0), 0x00);
}

TEST_F(LedCubeTest, RefusesToClearAPlaneWhileTheNextFrameIsReady) {
  Cube cube;
  cube.SetVoxelsXFast(0, 0, 0xFF);
  MarkTheNextFrameReady(cube);

  EXPECT_EQ(cube.ClearPlane(Axis::kZ, 0), Error::kWrongState);

  EXPECT_EQ(cube.GetVoxelsXFast(0, 0), 0xFF);
}

}  // namespace
}  // namespace ledcube

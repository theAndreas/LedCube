// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/LedCube.h"

#include <Utl.h>
#include <gtest/gtest.h>
#include <stdint.h>
#include <utl/status.h>

#include <vector>

#include "Arduino.h"
#include "avr/io.h"
#include "ledcube/Error.h"
#include "sim/Hc595Chain.h"

namespace ledcube {

// Every member, not only those a test calls: gcov counts a member of a
// template only where it is instantiated, so one no test calls would be
// missing from the coverage, not shown as a gap (ROADMAP T-12).
template class LedCube<11, 13, 10>;

namespace {

constexpr uint8_t kDataPin{11};
constexpr uint8_t kClockPin{13};
constexpr uint8_t kStoragePin{10};

using Cube = LedCube<kDataPin, kClockPin, kStoragePin>;
using sim::Bytes;

class LedCubeTest : public ::testing::Test {
 protected:
  void TearDown() override {
    mock_pins = MockPins{};
    ResetMockSpi();
  }

  // What the shift registers took over since the last ForgetWrites().
  static std::vector<Bytes> Latched() {
    return sim::Hc595Chain<kDataPin, kClockPin, kStoragePin>{mock_pins.writes}
        .latched();
  }

  static void ForgetWrites() { mock_pins.writes.clear(); }

  // What the chain's outputs show after the last latch; none before the
  // first. The latches before it are the chain's
  // concern, as the one that darkens the cube before each layer.
  static Bytes Shown() {
    std::vector<Bytes> const latched{Latched()};
    return latched.empty() ? Bytes{} : latched.back();
  }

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
    ASSERT_EQ(cube.Start(), utl::Status::Ok());
  }

  // Shows the frame drawn since Start(): marks it ready, and runs the tasks of
  // the eight layers and the one that swaps the frames.
  static void ShowNextFrame(Cube& cube) {
    ASSERT_EQ(cube.SetNextFrameReady(), utl::Status::Ok());
    RunTasks(cube, 9);
  }

  // Draws with `drawing`, which no frame waiting to be shown refuses.
  template <typename Drawing>
  static void Draw(Cube& cube, Drawing const& drawing) {
    ASSERT_EQ(cube.Draw(drawing), utl::Status::Ok());
  }

  // Starts the cube and marks its next frame ready, which Update() has not
  // shown yet: until it does, it may copy into the next frame at any time.
  static void MarkTheNextFrameReady(Cube& cube) {
    Start(cube);
    ASSERT_EQ(cube.SetNextFrameReady(), utl::Status::Ok());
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

  EXPECT_EQ(cube.Start(), utl::Status::Ok());
}

TEST_F(LedCubeTest, RefusesToStartBeforeBegin) {
  Cube cube;

  EXPECT_EQ(cube.Start(), Error::kWrongState);
}

TEST_F(LedCubeTest, RefusesToStartWhileRunning) {
  Cube cube;
  cube.Begin();
  ASSERT_EQ(cube.Start(), utl::Status::Ok());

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

  ASSERT_EQ(cube.Start(), utl::Status::Ok());

  EXPECT_EQ(cube.state(), CubeState::kRunning);
}

TEST_F(LedCubeTest, IsStoppedAfterStop) {
  Cube cube;
  Start(cube);

  ASSERT_EQ(cube.Stop(), utl::Status::Ok());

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

  ASSERT_EQ(cube.SetNextFrameReady(), utl::Status::Ok());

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
  Draw(cube, [](Frame& frame) { frame.SetVoxelFast(3, 1, 0); });
  ShowNextFrame(cube);
  Draw(cube, [](Frame& frame) { frame.SetVoxelFast(5, 1, 0); });

  ShowNextFrame(cube);

  uint8_t voxels{0};
  Draw(cube, [&voxels](Frame& frame) { voxels = frame.GetVoxelsXFast(1, 0); });
  EXPECT_EQ(voxels, 0x28);
}

TEST_F(LedCubeTest, StartsAgainAfterStop) {
  Cube cube;
  cube.Begin();
  ASSERT_EQ(cube.Start(), utl::Status::Ok());
  ASSERT_EQ(cube.Stop(), utl::Status::Ok());

  EXPECT_EQ(cube.Start(), utl::Status::Ok());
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
  ASSERT_EQ(cube.Start(), utl::Status::Ok());
  ForgetWrites();

  cube.Update();

  EXPECT_EQ(Shown(),
            (Bytes{0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}));
}

TEST_F(LedCubeTest, ShowsTheNextLayerOnEachTask) {
  Cube cube;
  cube.Begin();
  ASSERT_EQ(cube.Start(), utl::Status::Ok());
  cube.Update();
  ForgetWrites();

  cube.Update();

  EXPECT_EQ(Shown(),
            (Bytes{0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}));
}

TEST_F(LedCubeTest, ShowsTheNextFrameAfterTheLastLayer) {
  Cube cube;
  cube.Begin();
  ASSERT_EQ(cube.Start(), utl::Status::Ok());
  Draw(cube, [](Frame& frame) { frame.SetVoxelFast(3, 1, 0); });
  ASSERT_EQ(cube.SetNextFrameReady(), utl::Status::Ok());
  RunTasks(cube, 8);
  ForgetWrites();

  cube.Update();

  EXPECT_EQ(Shown(),
            (Bytes{0x01, 0x00, 0x08, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}));
}

TEST_F(LedCubeTest, KeepsTheFrameWhileTheNextIsNotReady) {
  Cube cube;
  cube.Begin();
  ASSERT_EQ(cube.Start(), utl::Status::Ok());
  Draw(cube, [](Frame& frame) { frame.SetVoxelFast(3, 1, 0); });
  RunTasks(cube, 8);
  ForgetWrites();

  cube.Update();

  EXPECT_EQ(Shown(),
            (Bytes{0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}));
}

TEST_F(LedCubeTest, KeepsTheFrameForItsDuration) {
  Cube cube;
  cube.SetFrameDuration(2);
  cube.Begin();
  ASSERT_EQ(cube.Start(), utl::Status::Ok());
  Draw(cube, [](Frame& frame) { frame.SetVoxelFast(3, 1, 0); });
  ASSERT_EQ(cube.SetNextFrameReady(), utl::Status::Ok());
  RunTasks(cube, 8);
  ForgetWrites();

  cube.Update();

  EXPECT_EQ(Shown(),
            (Bytes{0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}));
}

TEST_F(LedCubeTest, RefusesToStopBeforeStart) {
  Cube cube;
  cube.Begin();

  EXPECT_EQ(cube.Stop(), Error::kWrongState);
}

TEST_F(LedCubeTest, DarkensTheCubeOnStop) {
  Cube cube;
  Start(cube);
  Draw(cube, [](Frame& frame) { frame.SetVoxels(); });
  ShowNextFrame(cube);
  ForgetWrites();

  ASSERT_EQ(cube.Stop(), utl::Status::Ok());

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

TEST_F(LedCubeTest, ShowsTheNextFrameOnceItsDurationIsOver) {
  Cube cube;
  cube.SetFrameDuration(2);
  Start(cube);
  Draw(cube, [](Frame& frame) { frame.SetVoxelFast(3, 1, 0); });
  ASSERT_EQ(cube.SetNextFrameReady(), utl::Status::Ok());
  RunFrames(cube, 2);
  ForgetWrites();

  cube.Update();

  EXPECT_EQ(Shown(),
            (Bytes{0x01, 0x00, 0x08, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}));
}

TEST_F(LedCubeTest, ShowsAFrameMarkedAfterItsDurationAtTheNextRefresh) {
  Cube cube;
  cube.SetFrameDuration(2);
  Start(cube);
  RunFrames(cube, 3);
  Draw(cube, [](Frame& frame) { frame.SetVoxelFast(3, 1, 0); });
  ASSERT_EQ(cube.SetNextFrameReady(), utl::Status::Ok());
  ForgetWrites();

  cube.Update();

  EXPECT_EQ(Shown(),
            (Bytes{0x01, 0x00, 0x08, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}));
}

TEST_F(LedCubeTest, KeepsTheFrameItShowedForItsDurationAsWell) {
  Cube cube;
  cube.SetFrameDuration(2);
  Start(cube);
  ASSERT_EQ(cube.SetNextFrameReady(), utl::Status::Ok());
  RunFrames(cube, 2);
  cube.Update();
  ASSERT_FALSE(cube.next_frame_ready());
  Draw(cube, [](Frame& frame) { frame.SetVoxelFast(3, 1, 0); });
  ASSERT_EQ(cube.SetNextFrameReady(), utl::Status::Ok());
  RunTasks(cube, 7);
  ForgetWrites();

  cube.Update();

  EXPECT_EQ(Shown(),
            (Bytes{0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}));
}

TEST_F(LedCubeTest, CountsTheRefreshesBeyondTheLongestDuration) {
  Cube cube;
  cube.SetFrameDuration(255);
  Start(cube);
  RunFrames(cube, 300);
  Draw(cube, [](Frame& frame) { frame.SetVoxelFast(3, 1, 0); });
  ASSERT_EQ(cube.SetNextFrameReady(), utl::Status::Ok());
  ForgetWrites();

  cube.Update();

  EXPECT_EQ(Shown(),
            (Bytes{0x01, 0x00, 0x08, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}));
}

TEST_F(LedCubeTest, DrawsIntoTheNextFrame) {
  Cube cube;
  Start(cube);

  EXPECT_EQ(cube.Draw([](Frame& frame) { frame.SetVoxelFast(3, 1, 0); }),
            utl::Status::Ok());

  ASSERT_EQ(cube.SetNextFrameReady(), utl::Status::Ok());
  RunTasks(cube, 8);
  ForgetWrites();
  cube.Update();
  EXPECT_EQ(Shown(),
            (Bytes{0x01, 0x00, 0x08, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}));
}

TEST_F(LedCubeTest, DrawsOnACopyOfTheShownFrame) {
  Cube cube;
  Start(cube);
  ASSERT_EQ(cube.Draw([](Frame& frame) { frame.SetVoxelFast(3, 1, 0); }),
            utl::Status::Ok());
  ShowNextFrame(cube);
  uint8_t voxels{0};

  EXPECT_EQ(cube.Draw([&voxels](Frame& frame) {
    voxels = frame.GetVoxelsXFast(1, 0);
  }),
            utl::Status::Ok());

  EXPECT_EQ(voxels, 0x08);
}

TEST_F(LedCubeTest, DrawsAgainOnceTheNextFrameIsShown) {
  Cube cube;
  MarkTheNextFrameReady(cube);
  RunTasks(cube, 9);

  EXPECT_EQ(cube.Draw([](Frame&) {}), utl::Status::Ok());
}

TEST_F(LedCubeTest, RefusesToDrawWhileTheNextFrameIsReady) {
  Cube cube;
  MarkTheNextFrameReady(cube);
  bool drawn{false};

  EXPECT_EQ(cube.Draw([&drawn](Frame&) { drawn = true; }), Error::kWrongState);

  EXPECT_FALSE(drawn);
}

}  // namespace
}  // namespace ledcube

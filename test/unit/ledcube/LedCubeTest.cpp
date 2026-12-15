// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/LedCube.h"

#include <Utl.h>
#include <gtest/gtest.h>
#include <stddef.h>
#include <stdint.h>
#include <utl/status.h>

#include <vector>

#include "Arduino.h"
#include "avr/io.h"
#include "ledcube/Error.h"
#include "ledcube/hardware/brightness.h"
#include "test/support/fixtures/unit/ledcube/LedCubeFixture.h"

namespace ledcube {
namespace {

// Tests each pin of the chain: data, shift clock and storage clock.
TEST_F(LedCubeTest, SetsItsPinsAsOutputsOnBegin) {
  Cube cube;

  cube.Begin();

  EXPECT_EQ(mock_pins.modes[kDataPin], OUTPUT);
  EXPECT_EQ(mock_pins.modes[kClockPin], OUTPUT);
  EXPECT_EQ(mock_pins.modes[kStoragePin], OUTPUT);
}

// Tests the one latch of Begin(), zeros in all nine 74HC595, as they show
// what they held at power-up until then.
TEST_F(LedCubeTest, ClearsTheShiftRegistersOnBegin) {
  Cube cube;

  cube.Begin();

  EXPECT_EQ(Latched(), (std::vector<Bytes>{{0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                                            0x00, 0x00, 0x00}}));
}

// Tests the order of calls a sketch makes in setup(): Begin(), then Start().
TEST_F(LedCubeTest, StartsAfterBegin) {
  Cube cube;
  cube.Begin();

  EXPECT_EQ(cube.Start(), utl::Status::Ok());
}

// Tests Start() on a cube whose pins are not outputs yet.
TEST_F(LedCubeTest, RefusesToStartBeforeBegin) {
  Cube cube;

  EXPECT_EQ(cube.Start(), Error::kWrongState);
}

// Tests a second Start() right after the first, without Stop() between.
TEST_F(LedCubeTest, RefusesToStartWhileRunning) {
  Cube cube;
  cube.Begin();
  ASSERT_EQ(cube.Start(), utl::Status::Ok());

  EXPECT_EQ(cube.Start(), Error::kWrongState);
}

// Tests a cube just made, before the setup() of a sketch calls Begin().
TEST_F(LedCubeTest, HasNoStateBeforeBegin) {
  Cube cube;

  EXPECT_EQ(cube.state(), CubeState::kNone);
}

// Tests the state between Begin() and Start(), in which Update() does
// nothing.
TEST_F(LedCubeTest, IsReadyAfterBegin) {
  Cube cube;

  cube.Begin();

  EXPECT_EQ(cube.state(), CubeState::kReady);
}

// Tests the state in which each Update() shows a layer.
TEST_F(LedCubeTest, IsRunningAfterStart) {
  Cube cube;
  cube.Begin();

  ASSERT_EQ(cube.Start(), utl::Status::Ok());

  EXPECT_EQ(cube.state(), CubeState::kRunning);
}

// Tests the state after Stop(), which tells a stopped cube from one never
// started.
TEST_F(LedCubeTest, IsStoppedAfterStop) {
  Cube cube;
  Start(cube);

  ASSERT_EQ(cube.Stop(), utl::Status::Ok());

  EXPECT_EQ(cube.state(), CubeState::kStopped);
}

// Tests the layer that the first Update() after Start() shows.
TEST_F(LedCubeTest, StartsAtTheFirstLayer) {
  Cube cube;

  Start(cube);

  EXPECT_EQ(cube.current_layer(), 0);
}

// Tests one Update(), which moves on from layer 0 to layer 1.
TEST_F(LedCubeTest, CountsTheLayerOnEachTask) {
  Cube cube;
  Start(cube);

  cube.Update();

  EXPECT_EQ(cube.current_layer(), 1);
}

// Tests a cube just started, whose next frame nothing has drawn yet.
TEST_F(LedCubeTest, HasTheNextFrameNotReadyAtStart) {
  Cube cube;

  Start(cube);

  EXPECT_FALSE(cube.next_frame_ready());
}

// Tests the mark before an Update() shows the frame and clears it.
TEST_F(LedCubeTest, MarksTheNextFrameReady) {
  Cube cube;
  Start(cube);

  ASSERT_EQ(cube.SetNextFrameReady(), utl::Status::Ok());

  EXPECT_TRUE(cube.next_frame_ready());
}

// Tests the mark after the eight layers and the swap of the frames, so that
// the sketch may draw again.
TEST_F(LedCubeTest, ClearsTheMarkWhenItShowsTheNextFrame) {
  Cube cube;
  Start(cube);

  ShowNextFrame(cube);

  EXPECT_FALSE(cube.next_frame_ready());
}

/*
 * Tests that a frame drawn after a swap starts from the one shown:
 * - draws voxel 3 of row 1 and shows it;
 * - draws voxel 5 of the same row and shows it;
 * - the next frame then holds both, 0x28, not voxel 5 alone.
 */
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

// Tests Start() after Begin(), Start() and Stop(), as a sketch resumes a cube
// it paused.
TEST_F(LedCubeTest, StartsAgainAfterStop) {
  Cube cube;
  cube.Begin();
  ASSERT_EQ(cube.Start(), utl::Status::Ok());
  ASSERT_EQ(cube.Stop(), utl::Status::Ok());

  EXPECT_EQ(cube.Start(), utl::Status::Ok());
}

// Tests an Update() between Begin() and Start(), as the timer's interrupt may
// come before the sketch starts the cube.
TEST_F(LedCubeTest, ShiftsNothingBeforeStart) {
  Cube cube;
  cube.Begin();
  ForgetWrites();

  cube.Update();

  EXPECT_TRUE(mock_pins.writes.empty());
}

// Tests the latch of the first Update(): the byte of the layers selects layer
// 0, and the rows of the empty frame are dark.
TEST_F(LedCubeTest, ShowsTheFirstLayerOnTheFirstTask) {
  Cube cube;
  cube.Begin();
  ASSERT_EQ(cube.Start(), utl::Status::Ok());
  ForgetWrites();

  cube.Update();

  EXPECT_EQ(Shown(),
            (Bytes{0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}));
}

// Tests the second Update(), whose byte of the layers selects layer 1.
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

/*
 * Tests the swap of the frames at the end of a refresh:
 * - draws voxel 3 of row 1 in layer 0 and marks the frame ready;
 * - runs the eight layers of the frame shown;
 * - the ninth Update() shows layer 0 of the new frame, the voxel lit.
 */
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

// Tests a frame drawn but not marked ready, which the ninth Update() does not
// show: layer 0 stays dark.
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

// Tests a duration of 2 refreshes: after one, the frame marked ready waits,
// and layer 0 of the shown frame stays dark.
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

// Tests Stop() on a cube that is ready but has not started.
TEST_F(LedCubeTest, RefusesToStopBeforeStart) {
  Cube cube;
  cube.Begin();

  EXPECT_EQ(cube.Stop(), Error::kWrongState);
}

// Tests a cube that shows every voxel lit, which Stop() darkens by one latch
// of zeros, as the layer shown last would stay lit.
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

// Tests a Stop() refused before Start(), which leaves the pins alone.
TEST_F(LedCubeTest, ShiftsNothingWhenItRefusesToStop) {
  Cube cube;
  cube.Begin();
  ForgetWrites();

  ASSERT_EQ(cube.Stop(), Error::kWrongState);

  EXPECT_TRUE(mock_pins.writes.empty());
}

// Tests SetNextFrameReady() between Begin() and Start(), when no Update()
// would show the frame.
TEST_F(LedCubeTest, RefusesToMarkTheNextFrameReadyBeforeStart) {
  Cube cube;
  cube.Begin();

  EXPECT_EQ(cube.SetNextFrameReady(), Error::kWrongState);
}

// Tests a duration of 2 refreshes on a frame marked ready at once: the
// Update() after the second refresh shows it.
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

/*
 * Tests a frame marked ready after the shown one has had its duration:
 * - a duration of 2, and three refreshes run before the frame is drawn;
 * - the next Update() starts a refresh and shows the new frame at once.
 */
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

/*
 * Tests that the duration counts again from a swap:
 * - a duration of 2, and an empty frame shown after two refreshes;
 * - a frame drawn and marked ready right after it;
 * - the Update() after one more refresh still shows the empty frame.
 */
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

/*
 * Tests a frame shown for 300 refreshes, beyond the 255 of the longest
 * duration, which the count holds at 255 rather than wrap to 0: a frame
 * marked ready then is shown by the next Update().
 */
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

// Tests that Draw() calls the drawing with the next frame: once marked ready
// and shown, layer 0 shows the voxel it drew.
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

// Tests the frame that Draw() hands over after a swap, which holds the voxel
// of the frame shown.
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

// Tests Draw() after the nine Update() that show the frame marked ready and
// hand the next one back to the sketch.
TEST_F(LedCubeTest, DrawsAgainOnceTheNextFrameIsShown) {
  Cube cube;
  MarkTheNextFrameReady(cube);
  RunTasks(cube, 9);

  EXPECT_EQ(cube.Draw([](Frame&) {}), utl::Status::Ok());
}

// Tests Draw() on a frame marked ready that Update() may copy into at any
// time; the drawing is not called.
TEST_F(LedCubeTest, RefusesToDrawWhileTheNextFrameIsReady) {
  Cube cube;
  MarkTheNextFrameReady(cube);
  bool drawn{false};

  EXPECT_EQ(cube.Draw([&drawn](Frame&) { drawn = true; }), Error::kWrongState);

  EXPECT_FALSE(drawn);
}

// Tests the full level on a cube that dims: Update() latches layer 1 of the
// lit frame itself, without Light().
TEST_F(LedCubeTest, ShowsALayerAtOnceAtTheFullBrightness) {
  DimmedCube cube;
  StartLitAt(cube, kMaxBrightness);
  size_t const before{Latched().size()};

  cube.Update();

  EXPECT_EQ(LatchedFrom(before).back(),
            (Bytes{0x02, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF}));
}

// Tests level 8: Update() latches only the zeros that darken the layer
// before, and leaves layer 1 waiting for Light().
TEST_F(LedCubeTest, LeavesALayerDarkUntilLightBelowTheFullBrightness) {
  DimmedCube cube;
  StartLitAt(cube, 8u);
  size_t const before{Latched().size()};

  cube.Update();

  EXPECT_EQ(LatchedFrom(before),
            (std::vector<Bytes>{
                {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}}));
}

// Tests level 8: Light() latches layer 1, which the Update() before shifted
// out.
TEST_F(LedCubeTest, LightsTheLayerOnLightBelowTheFullBrightness) {
  DimmedCube cube;
  StartLitAt(cube, 8u);
  cube.Update();
  size_t const before{Latched().size()};

  cube.Light();

  EXPECT_EQ(LatchedFrom(before),
            (std::vector<Bytes>{
                {0x02, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF}}));
}

// Tests level 8: the Update() after Light() latches zeros first, so that the
// lit time of a layer ends at the same point for each.
TEST_F(LedCubeTest, DarkensTheLayerItLitOnTheNextTask) {
  DimmedCube cube;
  StartLitAt(cube, 8u);
  cube.Update();
  cube.Light();
  size_t const before{Latched().size()};

  cube.Update();

  EXPECT_EQ(LatchedFrom(before),
            (std::vector<Bytes>{
                {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}}));
}

// Tests level 0, at which Update() latches only the zeros and shifts no
// layer, so that Light() has none to light.
TEST_F(LedCubeTest, ShowsNothingAtBrightnessZero) {
  DimmedCube cube;
  StartLitAt(cube, 0u);
  size_t const before{Latched().size()};

  cube.Update();
  cube.Light();

  EXPECT_EQ(LatchedFrom(before),
            (std::vector<Bytes>{
                {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}}));
}

// Tests Light() at the full level, where Update() showed the layer itself:
// an interrupt that still comes writes no pin.
TEST_F(LedCubeTest, IgnoresLightAtTheFullBrightness) {
  DimmedCube cube;
  StartLitAt(cube, kMaxBrightness);
  cube.Update();
  ForgetWrites();

  cube.Light();

  EXPECT_TRUE(mock_pins.writes.empty());
}

// Tests Light() on a cube set to level 8 but not started, with no layer that
// Update() left waiting.
TEST_F(LedCubeTest, IgnoresLightWhileItDoesNotRun) {
  DimmedCube cube;
  cube.Begin();
  ASSERT_EQ(cube.SetBrightness(8u), utl::Status::Ok());
  ForgetWrites();

  cube.Light();

  EXPECT_TRUE(mock_pins.writes.empty());
}

// Tests 16, one above the kMaxBrightness of Atmega328pTimer1.
TEST_F(LedCubeTest, RefusesABrightnessAboveTheFull) {
  DimmedCube cube;

  EXPECT_EQ(cube.SetBrightness(16u), Error::kOutOfRange);
}

// Tests 16 refused on a cube at level 8, which still leaves the next layer to
// Light(), where the full level would show it at once.
TEST_F(LedCubeTest, KeepsItsBrightnessWhenItRefusesOne) {
  DimmedCube cube;
  StartLitAt(cube, 8u);
  ASSERT_EQ(cube.SetBrightness(16u), Error::kOutOfRange);
  size_t const before{Latched().size()};

  cube.Update();

  EXPECT_EQ(LatchedFrom(before),
            (std::vector<Bytes>{
                {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}}));
}

// Tests level 8, which moves compare match B, the interrupt of Light(), to
// as long before the next layer as the level lights one.
TEST_F(LedCubeTest, SetsTheTimerToLightTheLayerAtTheBrightness) {
  DimmedCube cube;

  ASSERT_EQ(cube.SetBrightness(8u), utl::Status::Ok());

  EXPECT_EQ(OCR1B, 1966u);
}

// Tests a second Light() after the first lit the waiting layer, which finds
// none left to light.
TEST_F(LedCubeTest, IgnoresLightWithNoLayerWaiting) {
  DimmedCube cube;
  StartLitAt(cube, 8u);
  cube.Update();
  cube.Light();
  size_t const before{Latched().size()};

  cube.Light();

  EXPECT_TRUE(LatchedFrom(before).empty());
}

/*
 * Tests a level dropped from 1 to 0 while a layer waits for Light(). That
 * layer, which the new level never lights, would be latched by the next dark
 * edge, and at 0 by every one after it: two tasks with their Light() latch
 * only zeros.
 */
TEST_F(LedCubeTest, StaysDarkWhenTheLevelDropsToZeroBeforeLight) {
  DimmedCube cube;
  StartLitAt(cube, 1u);
  cube.Update();
  ASSERT_EQ(cube.SetBrightness(0u), utl::Status::Ok());
  size_t const before{Latched().size()};

  cube.Update();
  cube.Light();
  cube.Update();
  cube.Light();

  EXPECT_EQ(LatchedFrom(before),
            (std::vector<Bytes>{
                {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
                {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}}));
}

// Tests a level raised from 1 to the full while a layer waits for Light():
// the next Update() latches zeros over it first, then layer 2 at once.
TEST_F(LedCubeTest, DarkensBeforeTheNextLayerWhenTheLevelRisesToTheFull) {
  DimmedCube cube;
  StartLitAt(cube, 1u);
  cube.Update();
  ASSERT_EQ(cube.SetBrightness(kMaxBrightness), utl::Status::Ok());
  size_t const before{Latched().size()};

  cube.Update();

  EXPECT_EQ(LatchedFrom(before),
            (std::vector<Bytes>{
                {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
                {0x04, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF}}));
}

// Tests a level changed from 1 to 8 while a layer waits for Light(): the
// next Update() latches zeros over it, and leaves the next layer waiting.
TEST_F(LedCubeTest, DarkensALayerLeftUnlitWhenTheLevelChangesBelowTheFull) {
  DimmedCube cube;
  StartLitAt(cube, 1u);
  cube.Update();
  ASSERT_EQ(cube.SetBrightness(8u), utl::Status::Ok());
  size_t const before{Latched().size()};

  cube.Update();

  EXPECT_EQ(LatchedFrom(before),
            (std::vector<Bytes>{
                {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}}));
}

// Tests Stop() and Start() while a layer waits for Light(), so that a late
// interrupt after the restart lights nothing.
TEST_F(LedCubeTest, LeavesNoLayerWaitingOnStop) {
  DimmedCube cube;
  StartLitAt(cube, 8u);
  cube.Update();
  ASSERT_EQ(cube.Stop(), utl::Status::Ok());
  ASSERT_EQ(cube.Start(), utl::Status::Ok());
  size_t const before{Latched().size()};

  cube.Light();

  EXPECT_TRUE(LatchedFrom(before).empty());
}

// Tests Update() between Begin() and Start() on a cube set to level 8, as the
// timer's interrupt may come before the sketch starts the cube.
TEST_F(LedCubeTest, ShiftsNothingBeforeStartThoughItDims) {
  DimmedCube cube;
  cube.Begin();
  ASSERT_EQ(cube.SetBrightness(8u), utl::Status::Ok());
  ForgetWrites();

  cube.Update();

  EXPECT_TRUE(mock_pins.writes.empty());
}

/*
 * Tests the first two writes of an Update() at level 8, a pulse of the
 * storage pin. The lit time of every dimmed level ends at this edge: a shift
 * before the latch would lengthen each by the time of 72 bits.
 */
TEST_F(LedCubeTest, DarkensByALatchAloneAtTheStartOfATask) {
  DimmedCube cube;
  StartLitAt(cube, 8u);
  ForgetWrites();

  cube.Update();

  ASSERT_GE(mock_pins.writes.size(), size_t{2});
  EXPECT_EQ(mock_pins.writes[0].pin, kStoragePin);
  EXPECT_EQ(mock_pins.writes[0].level, HIGH);
  EXPECT_EQ(mock_pins.writes[1].pin, kStoragePin);
  EXPECT_EQ(mock_pins.writes[1].level, LOW);
}

// Tests Begin() again while a layer waits for Light(), so that a late
// interrupt lights nothing.
TEST_F(LedCubeTest, LeavesNoLayerWaitingOnBeginAgain) {
  DimmedCube cube;
  StartLitAt(cube, 8u);
  cube.Update();
  cube.Begin();
  size_t const before{Latched().size()};

  cube.Light();

  EXPECT_TRUE(LatchedFrom(before).empty());
}

}  // namespace
}  // namespace ledcube

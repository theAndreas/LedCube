// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/LedCube.h"

#include <AtmegaTimer.h>
#include <Utl.h>
#include <avr/interrupt.h>
#include <gtest/gtest.h>
#include <stddef.h>
#include <stdint.h>
#include <utl/status.h>

#include <vector>

#include "Arduino.h"
#include "avr/io.h"
#include "ledcube/Error.h"
#include "ledcube/Frame.h"
#include "ledcube/hardware/BamTimer.h"
#include "ledcube/hardware/Timer.h"
#include "ledcube/hardware/brightness.h"
#include "ledcube/picture/Pen.h"
#include "ledcube/picture/Picture.h"
#include "ledcube/picture/level.h"
#include "ledcube/platform/avr/OeBamTimer.h"
#include "test/support/chain.h"
#include "test/support/fixtures/unit/ledcube/LedCubeFixture.h"
#include "test/support/lit_cube.h"
#include "test/support/timer1.h"

namespace ledcube {
namespace {

/*!
 * Test that Begin() makes each pin of the chain an output: data, shift clock
 * and storage clock.
 */
TEST_F(LedCubeTest, SetsItsPinsAsOutputsOnBegin) {
  Cube cube;

  cube.Begin();

  EXPECT_EQ(mock_pins.modes[kDataPin], OUTPUT);
  EXPECT_EQ(mock_pins.modes[kClockPin], OUTPUT);
  EXPECT_EQ(mock_pins.modes[kStoragePin], OUTPUT);
}

/*!
 * Test that Begin() latches zeros in all nine 74HC595, once, as they show what
 * they held at power-up until then.
 */
TEST_F(LedCubeTest, ClearsTheShiftRegistersOnBegin) {
  Cube cube;

  cube.Begin();

  EXPECT_EQ(Latched(), (std::vector<Bytes>{{0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                                            0x00, 0x00, 0x00}}));
}

/*!
 * Test that Start() after Begin(), the order of calls a sketch makes in
 * setup(), succeeds.
 */
TEST_F(LedCubeTest, StartsAfterBegin) {
  Cube cube;
  cube.Begin();

  EXPECT_EQ(cube.Start(), utl::Status::Ok());
}

/*!
 * Test that Start() on a cube whose pins are not outputs yet is refused.
 */
TEST_F(LedCubeTest, RefusesToStartBeforeBegin) {
  Cube cube;

  EXPECT_EQ(cube.Start(), Error::kWrongState);
}

/*!
 * Test that a second Start() right after the first, without Stop() between, is
 * refused.
 */
TEST_F(LedCubeTest, RefusesToStartWhileRunning) {
  Cube cube;
  cube.Begin();
  ASSERT_EQ(cube.Start(), utl::Status::Ok());

  EXPECT_EQ(cube.Start(), Error::kWrongState);
}

/*!
 * Test that a cube just made, before the setup() of a sketch calls Begin(), has
 * no state.
 */
TEST_F(LedCubeTest, HasNoStateBeforeBegin) {
  Cube cube;

  EXPECT_EQ(cube.state(), CubeState::kNone);
}

/*!
 * Test that Begin() makes the cube ready, the state between Begin() and
 * Start(), in which Update() does nothing.
 */
TEST_F(LedCubeTest, IsReadyAfterBegin) {
  Cube cube;

  cube.Begin();

  EXPECT_EQ(cube.state(), CubeState::kReady);
}

/*!
 * Test that Start() makes the cube run, the state in which each Update() shows
 * a layer.
 */
TEST_F(LedCubeTest, IsRunningAfterStart) {
  Cube cube;
  cube.Begin();

  ASSERT_EQ(cube.Start(), utl::Status::Ok());

  EXPECT_EQ(cube.state(), CubeState::kRunning);
}

/*!
 * Test that Stop() leaves the cube stopped, a state that tells a stopped cube
 * from one never started.
 */
TEST_F(LedCubeTest, IsStoppedAfterStop) {
  Cube cube;
  Start(cube);

  ASSERT_EQ(cube.Stop(), utl::Status::Ok());

  EXPECT_EQ(cube.state(), CubeState::kStopped);
}

/*!
 * Test that Begin() sets the timer up but leaves it stopped: no layer is shown
 * before Start().
 */
TEST_F(LedCubeTest, LeavesItsTimerStoppedUntilStart) {
  DimmedCube cube;

  cube.Begin();

  EXPECT_EQ(ClockSelect(), 0u);
}

/*!
 * Test that Start() starts the timer, whose interrupt at the top of its count
 * calls Update(): the cube moves on to layer 1.
 */
TEST_F(LedCubeTest, ShowsALayerAtEachInterruptOfItsTimerFromStartOn) {
  DimmedCube cube;
  cube.Begin();
  ASSERT_EQ(cube.Start(), utl::Status::Ok());

  TIMER1_CAPT_vect();

  EXPECT_EQ(cube.current_layer(), 1);
}

/*!
 * Test that at level 8 the interrupt of compare match B calls Light(), which
 * latches the layer the interrupt at the top shifted out.
 */
TEST_F(LedCubeTest, LightsALayerAtTheSecondInterruptOfItsTimer) {
  DimmedCube cube;
  StartLitAt(cube, 8u);
  TIMER1_CAPT_vect();
  size_t const before{Latched().size()};

  TIMER1_COMPB_vect();

  EXPECT_EQ(LatchedFrom(before).size(), 1u);
}

/*!
 * Test that Stop() stops the timer, so that no interrupt comes after it.
 */
TEST_F(LedCubeTest, StopsItsTimerOnStop) {
  DimmedCube cube;
  cube.Begin();
  ASSERT_EQ(cube.Start(), utl::Status::Ok());

  ASSERT_EQ(cube.Stop(), utl::Status::Ok());

  EXPECT_EQ(ClockSelect(), 0u);
}

/*!
 * Test that Start() is refused, and the cube stays ready, where its timer runs
 * already, started by another than the cube.
 */
TEST_F(LedCubeTest, RefusesToStartWhileItsTimerRunsForAnother) {
  DimmedCube cube;
  cube.Begin();
  ASSERT_EQ(atmega_timer::timer1_ctc.Start(), atmega_timer::Error::kOk);

  utl::Status const started{cube.Start()};

  EXPECT_EQ(started, Error::kWrongState);
  EXPECT_EQ(cube.state(), CubeState::kReady);
}

/*!
 * Test that the timer drives the cube Begin() was called on last: the one
 * before keeps its layer.
 */
TEST_F(LedCubeTest, DrivesTheCubeBegunLast) {
  DimmedCube first;
  first.Begin();
  ASSERT_EQ(first.Start(), utl::Status::Ok());
  DimmedCube second;
  second.Begin();
  ASSERT_EQ(second.Start(), utl::Status::Ok());

  TIMER1_CAPT_vect();

  EXPECT_EQ(first.current_layer(), 0);
  EXPECT_EQ(second.current_layer(), 1);
}

/*!
 * Test that a cube just started is at layer 0, the one the first Update() after
 * Start() shows.
 */
TEST_F(LedCubeTest, StartsAtTheFirstLayer) {
  Cube cube;

  Start(cube);

  EXPECT_EQ(cube.current_layer(), 0);
}

/*!
 * Test that one Update() moves on from layer 0 to layer 1.
 */
TEST_F(LedCubeTest, CountsTheLayerOnEachTask) {
  Cube cube;
  Start(cube);

  cube.Update();

  EXPECT_EQ(cube.current_layer(), 1);
}

/*!
 * Test that a cube just started, whose next frame nothing has drawn yet, has it
 * not marked ready.
 */
TEST_F(LedCubeTest, HasTheNextFrameNotReadyAtStart) {
  Cube cube;

  Start(cube);

  EXPECT_FALSE(cube.next_frame_ready());
}

/*!
 * Test that SetNextFrameReady() sets the mark, which stays until an Update()
 * shows the frame and clears it.
 */
TEST_F(LedCubeTest, MarksTheNextFrameReady) {
  Cube cube;
  Start(cube);

  ASSERT_EQ(cube.SetNextFrameReady(), utl::Status::Ok());

  EXPECT_TRUE(cube.next_frame_ready());
}

/*!
 * Test that the mark is cleared after the eight layers and the swap of the
 * frames, so that the sketch may draw again.
 */
TEST_F(LedCubeTest, ClearsTheMarkWhenItShowsTheNextFrame) {
  Cube cube;
  Start(cube);

  ShowNextFrame(cube);

  EXPECT_FALSE(cube.next_frame_ready());
}

/*!
 * Test that a frame drawn after a swap starts from the one shown.
 *
 * - Draws voxel 3 of row 1 and shows it.
 * - Draws voxel 5 of the same row and shows it.
 * - The next frame then holds both, 0x28, not voxel 5 alone.
 */
TEST_F(LedCubeTest, DrawsTheNextFrameOnTheShownOne) {
  Cube cube;
  Start(cube);
  Draw(cube, [](Frame& frame) { frame.SetVoxel(3, 1, 0); });
  ShowNextFrame(cube);
  Draw(cube, [](Frame& frame) { frame.SetVoxel(5, 1, 0); });

  ShowNextFrame(cube);

  uint8_t voxels{0};
  Draw(cube, [&voxels](Frame& frame) { voxels = frame.GetVoxelsX(1, 0); });
  EXPECT_EQ(voxels, 0x28);
}

/*!
 * Test that Start() after Begin(), Start() and Stop() succeeds, as a sketch
 * resumes a cube it paused.
 */
TEST_F(LedCubeTest, StartsAgainAfterStop) {
  Cube cube;
  cube.Begin();
  ASSERT_EQ(cube.Start(), utl::Status::Ok());
  ASSERT_EQ(cube.Stop(), utl::Status::Ok());

  EXPECT_EQ(cube.Start(), utl::Status::Ok());
}

/*!
 * Test that an Update() between Begin() and Start() writes no pin, as the
 * timer's interrupt may come before the sketch starts the cube.
 */
TEST_F(LedCubeTest, ShiftsNothingBeforeStart) {
  Cube cube;
  cube.Begin();
  ForgetWrites();

  cube.Update();

  EXPECT_TRUE(mock_pins.writes.empty());
}

/*!
 * Test that in the latch of the first Update() the byte of the layers selects
 * layer 0, and the rows of the empty frame are dark.
 */
TEST_F(LedCubeTest, ShowsTheFirstLayerOnTheFirstTask) {
  Cube cube;
  cube.Begin();
  ASSERT_EQ(cube.Start(), utl::Status::Ok());
  ForgetWrites();

  cube.Update();

  EXPECT_EQ(Shown(),
            (Bytes{0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}));
}

/*!
 * Test that the byte of the layers of the second Update() selects layer 1.
 */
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

/*!
 * Test that the frames are swapped at the end of a refresh.
 *
 * - Draws voxel 3 of row 1 in layer 0 and marks the frame ready.
 * - Runs the eight layers of the frame shown.
 * - The ninth Update() shows layer 0 of the new frame, the voxel lit.
 */
TEST_F(LedCubeTest, ShowsTheNextFrameAfterTheLastLayer) {
  Cube cube;
  cube.Begin();
  ASSERT_EQ(cube.Start(), utl::Status::Ok());
  Draw(cube, [](Frame& frame) { frame.SetVoxel(3, 1, 0); });
  ASSERT_EQ(cube.SetNextFrameReady(), utl::Status::Ok());
  RunTasks(cube, 8);
  ForgetWrites();

  cube.Update();

  EXPECT_EQ(Shown(),
            (Bytes{0x01, 0x00, 0x08, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}));
}

/*!
 * Test that a frame drawn but not marked ready is not shown by the ninth
 * Update(): layer 0 stays dark.
 */
TEST_F(LedCubeTest, KeepsTheFrameWhileTheNextIsNotReady) {
  Cube cube;
  cube.Begin();
  ASSERT_EQ(cube.Start(), utl::Status::Ok());
  Draw(cube, [](Frame& frame) { frame.SetVoxel(3, 1, 0); });
  RunTasks(cube, 8);
  ForgetWrites();

  cube.Update();

  EXPECT_EQ(Shown(),
            (Bytes{0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}));
}

/*!
 * Test that at a duration of 2 refreshes, the frame marked ready still waits
 * after one, and layer 0 of the shown frame stays dark.
 */
TEST_F(LedCubeTest, KeepsTheFrameForItsDuration) {
  Cube cube;
  cube.SetFrameDuration(2);
  cube.Begin();
  ASSERT_EQ(cube.Start(), utl::Status::Ok());
  Draw(cube, [](Frame& frame) { frame.SetVoxel(3, 1, 0); });
  ASSERT_EQ(cube.SetNextFrameReady(), utl::Status::Ok());
  RunTasks(cube, 8);
  ForgetWrites();

  cube.Update();

  EXPECT_EQ(Shown(),
            (Bytes{0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}));
}

/*!
 * Test that Stop() on a cube that is ready but has not started is refused.
 */
TEST_F(LedCubeTest, RefusesToStopBeforeStart) {
  Cube cube;
  cube.Begin();

  EXPECT_EQ(cube.Stop(), Error::kWrongState);
}

/*!
 * Test that Stop() darkens a cube that shows every voxel lit by one latch of
 * zeros, as the layer shown last would stay lit.
 */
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

/*!
 * Test that a Stop() refused before Start() leaves the pins alone.
 */
TEST_F(LedCubeTest, ShiftsNothingWhenItRefusesToStop) {
  Cube cube;
  cube.Begin();
  ForgetWrites();

  ASSERT_EQ(cube.Stop(), Error::kWrongState);

  EXPECT_TRUE(mock_pins.writes.empty());
}

/*!
 * Test that SetNextFrameReady() between Begin() and Start(), when no Update()
 * would show the frame, is refused.
 */
TEST_F(LedCubeTest, RefusesToMarkTheNextFrameReadyBeforeStart) {
  Cube cube;
  cube.Begin();

  EXPECT_EQ(cube.SetNextFrameReady(), Error::kWrongState);
}

/*!
 * Test that at a duration of 2 refreshes, a frame marked ready at once is shown
 * by the Update() after the second refresh.
 */
TEST_F(LedCubeTest, ShowsTheNextFrameOnceItsDurationIsOver) {
  Cube cube;
  cube.SetFrameDuration(2);
  Start(cube);
  Draw(cube, [](Frame& frame) { frame.SetVoxel(3, 1, 0); });
  ASSERT_EQ(cube.SetNextFrameReady(), utl::Status::Ok());
  RunFrames(cube, 2);
  ForgetWrites();

  cube.Update();

  EXPECT_EQ(Shown(),
            (Bytes{0x01, 0x00, 0x08, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}));
}

/*!
 * Test that a frame marked ready after the shown one has had its duration is
 * shown at the next refresh.
 *
 * - A duration of 2, and three refreshes run before the frame is drawn.
 * - The next Update() starts a refresh and shows the new frame at once.
 */
TEST_F(LedCubeTest, ShowsAFrameMarkedAfterItsDurationAtTheNextRefresh) {
  Cube cube;
  cube.SetFrameDuration(2);
  Start(cube);
  RunFrames(cube, 3);
  Draw(cube, [](Frame& frame) { frame.SetVoxel(3, 1, 0); });
  ASSERT_EQ(cube.SetNextFrameReady(), utl::Status::Ok());
  ForgetWrites();

  cube.Update();

  EXPECT_EQ(Shown(),
            (Bytes{0x01, 0x00, 0x08, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}));
}

/*!
 * Test that the duration counts again from a swap.
 *
 * - A duration of 2, and an empty frame shown after two refreshes.
 * - A frame drawn and marked ready right after it.
 * - The Update() after one more refresh still shows the empty frame.
 */
TEST_F(LedCubeTest, KeepsTheFrameItShowedForItsDurationAsWell) {
  Cube cube;
  cube.SetFrameDuration(2);
  Start(cube);
  ASSERT_EQ(cube.SetNextFrameReady(), utl::Status::Ok());
  RunFrames(cube, 2);
  cube.Update();
  ASSERT_FALSE(cube.next_frame_ready());
  Draw(cube, [](Frame& frame) { frame.SetVoxel(3, 1, 0); });
  ASSERT_EQ(cube.SetNextFrameReady(), utl::Status::Ok());
  RunTasks(cube, 7);
  ForgetWrites();

  cube.Update();

  EXPECT_EQ(Shown(),
            (Bytes{0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}));
}

/*!
 * Test that a frame shown for 300 refreshes, beyond the 255 of the longest
 * duration, has its count held at 255 rather than wrapped to 0: a frame marked
 * ready then is shown by the next Update().
 */
TEST_F(LedCubeTest, CountsTheRefreshesBeyondTheLongestDuration) {
  Cube cube;
  cube.SetFrameDuration(255);
  Start(cube);
  RunFrames(cube, 300);
  Draw(cube, [](Frame& frame) { frame.SetVoxel(3, 1, 0); });
  ASSERT_EQ(cube.SetNextFrameReady(), utl::Status::Ok());
  ForgetWrites();

  cube.Update();

  EXPECT_EQ(Shown(),
            (Bytes{0x01, 0x00, 0x08, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}));
}

/*!
 * Test that Draw() calls the drawing with the next frame: once marked ready and
 * shown, layer 0 shows the voxel it drew.
 */
TEST_F(LedCubeTest, DrawsIntoTheNextFrame) {
  Cube cube;
  Start(cube);

  EXPECT_EQ(cube.Draw([](Frame& frame) { frame.SetVoxel(3, 1, 0); }),
            utl::Status::Ok());

  ASSERT_EQ(cube.SetNextFrameReady(), utl::Status::Ok());
  RunTasks(cube, 8);
  ForgetWrites();
  cube.Update();
  EXPECT_EQ(Shown(),
            (Bytes{0x01, 0x00, 0x08, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}));
}

/*!
 * Test that the frame Draw() hands over after a swap holds the voxel of the
 * frame shown.
 */
TEST_F(LedCubeTest, DrawsOnACopyOfTheShownFrame) {
  Cube cube;
  Start(cube);
  ASSERT_EQ(cube.Draw([](Frame& frame) { frame.SetVoxel(3, 1, 0); }),
            utl::Status::Ok());
  ShowNextFrame(cube);
  uint8_t voxels{0};

  EXPECT_EQ(
      cube.Draw([&voxels](Frame& frame) { voxels = frame.GetVoxelsX(1, 0); }),
      utl::Status::Ok());

  EXPECT_EQ(voxels, 0x08);
}

/*!
 * Test that Draw() succeeds after the nine Update() that show the frame marked
 * ready and hand the next one back to the sketch.
 */
TEST_F(LedCubeTest, DrawsAgainOnceTheNextFrameIsShown) {
  Cube cube;
  MarkTheNextFrameReady(cube);
  RunTasks(cube, 9);

  EXPECT_EQ(cube.Draw([](Frame&) {}), utl::Status::Ok());
}

/*!
 * Test that Draw() on a frame marked ready, which Update() may copy into at any
 * time, is refused, and the drawing is not called.
 */
TEST_F(LedCubeTest, RefusesToDrawWhileTheNextFrameIsReady) {
  Cube cube;
  MarkTheNextFrameReady(cube);
  bool drawn{false};

  EXPECT_EQ(cube.Draw([&drawn](Frame&) { drawn = true; }), Error::kWrongState);

  EXPECT_FALSE(drawn);
}

/*!
 * Test that on a cube that dims, at the full level, Update() latches layer 1 of
 * the lit frame itself, without Light().
 */
TEST_F(LedCubeTest, ShowsALayerAtOnceAtTheFullBrightness) {
  DimmedCube cube;
  StartLitAt(cube, kMaxBrightness);
  size_t const before{Latched().size()};

  cube.Update();

  EXPECT_EQ(LatchedFrom(before).back(),
            (Bytes{0x02, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF}));
}

/*!
 * Test that at level 8, Update() latches only the zeros that darken the layer
 * before, and leaves layer 1 waiting for Light().
 */
TEST_F(LedCubeTest, LeavesALayerDarkUntilLightBelowTheFullBrightness) {
  DimmedCube cube;
  StartLitAt(cube, 8u);
  size_t const before{Latched().size()};

  cube.Update();

  EXPECT_EQ(LatchedFrom(before),
            (std::vector<Bytes>{
                {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}}));
}

/*!
 * Test that at level 8, Light() latches layer 1, which the Update() before
 * shifted out.
 */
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

/*!
 * Test that at level 8, the Update() after Light() latches zeros first, so that
 * the lit time of a layer ends at the same point for each.
 */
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

/*!
 * Test that at level 0, Update() latches only the zeros and shifts no layer, so
 * that Light() has none to light.
 */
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

/*!
 * Test that at the full level, where Update() showed the layer itself, a
 * Light() of an interrupt that still comes writes no pin.
 */
TEST_F(LedCubeTest, IgnoresLightAtTheFullBrightness) {
  DimmedCube cube;
  StartLitAt(cube, kMaxBrightness);
  cube.Update();
  ForgetWrites();

  cube.Light();

  EXPECT_TRUE(mock_pins.writes.empty());
}

/*!
 * Test that Light() on a cube set to level 8 but not started, with no layer
 * that Update() left waiting, writes no pin.
 */
TEST_F(LedCubeTest, IgnoresLightWhileItDoesNotRun) {
  DimmedCube cube;
  cube.Begin();
  ASSERT_EQ(cube.SetBrightness(8u), utl::Status::Ok());
  ForgetWrites();

  cube.Light();

  EXPECT_TRUE(mock_pins.writes.empty());
}

/*!
 * Test that 16, one above the kMaxBrightness of Timer<1>, is refused as
 * out of range.
 */
TEST_F(LedCubeTest, RefusesABrightnessAboveTheFull) {
  DimmedCube cube;
  cube.Begin();

  EXPECT_EQ(cube.SetBrightness(16u), Error::kOutOfRange);
}

/*!
 * Test that a level before Begin() is refused, as the timer takes it only once
 * Begin() has set it up, and the level stays the full.
 */
TEST_F(LedCubeTest, RefusesABrightnessBeforeBegin) {
  DimmedCube cube;

  utl::Status const set{cube.SetBrightness(8u)};

  EXPECT_EQ(set, Error::kWrongState);
  EXPECT_EQ(Timer<1>::Brightness(), kMaxBrightness);
}

/*!
 * Test that 16 refused on a cube at level 8 leaves it at 8: the next Update()
 * still leaves the layer to Light(), where the full level would show it at
 * once.
 */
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

/*!
 * Test that level 8 moves compare match B, the interrupt of Light(), to as long
 * before the next layer as the level lights one.
 */
TEST_F(LedCubeTest, SetsTheTimerToLightTheLayerAtTheBrightness) {
  DimmedCube cube;
  cube.Begin();

  ASSERT_EQ(cube.SetBrightness(8u), utl::Status::Ok());

  EXPECT_EQ(OCR1B, 15729u);
}

/*!
 * Test that a second Light() after the first lit the waiting layer finds none
 * left to light.
 */
TEST_F(LedCubeTest, IgnoresLightWithNoLayerWaiting) {
  DimmedCube cube;
  StartLitAt(cube, 8u);
  cube.Update();
  cube.Light();
  size_t const before{Latched().size()};

  cube.Light();

  EXPECT_TRUE(LatchedFrom(before).empty());
}

/*!
 * Test that a level dropped from 1 to 0 while a layer waits for Light() keeps
 * the cube dark. That layer, which the new level never lights, would be latched
 * by the next dark edge, and at 0 by every one after it.
 *
 * - Starts at level 1, and Update() leaves a layer waiting.
 * - SetBrightness(0).
 * - Two tasks with their Light() latch only zeros.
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

/*!
 * Test that after a level raised from 1 to the full while a layer waits for
 * Light(), the next Update() latches zeros over it first, then layer 2 at once.
 */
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

/*!
 * Test that after a level changed from 1 to 8 while a layer waits for Light(),
 * the next Update() latches zeros over it, and leaves the next layer waiting.
 */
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

/*!
 * Test that Stop() and Start() while a layer waits for Light() leave none
 * waiting, so that a late interrupt after the restart lights nothing.
 */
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

/*!
 * Test that an Update() between Begin() and Start() on a cube set to level 8
 * writes no pin, as the timer's interrupt may come before the sketch starts the
 * cube.
 */
TEST_F(LedCubeTest, ShiftsNothingBeforeStartThoughItDims) {
  DimmedCube cube;
  cube.Begin();
  ASSERT_EQ(cube.SetBrightness(8u), utl::Status::Ok());
  ForgetWrites();

  cube.Update();

  EXPECT_TRUE(mock_pins.writes.empty());
}

/*!
 * Test that the first two writes of an Update() at level 8 are a pulse of the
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

/*!
 * Test that Begin() again while a layer waits for Light() leaves none waiting,
 * so that a late interrupt lights nothing.
 */
TEST_F(LedCubeTest, LeavesNoLayerWaitingOnBeginAgain) {
  DimmedCube cube;
  StartLitAt(cube, 8u);
  cube.Update();
  cube.Begin();
  size_t const before{Latched().size()};

  cube.Light();

  EXPECT_TRUE(LatchedFrom(before).empty());
}

/*!
 * Test that a cube given BamTimer<1> lends its next picture to a
 * drawing on a Picture, and shows what it draws at its level.
 */
TEST_F(LedCubeTest, DrawsAtALevelOnThePictureOfACubeWithBam) {
  PictureCube cube;
  Start(cube);

  Show(cube, [](Picture& picture) { picture.SetVoxel(4u, 5u, 6u, Pen{3u}); });

  EXPECT_EQ(LevelOfNext(cube, 4u, 5u, 6u), 3u);
}

/*!
 * Test that a cube of pictures, as one of frames, does not call a drawing
 * while the picture drawn before waits to be shown.
 */
TEST_F(LedCubeTest, RefusesToDrawAPictureWhileOneWaits) {
  PictureCube cube;
  Start(cube);
  ASSERT_EQ(cube.SetNextFrameReady(), utl::Status::Ok());
  bool called{false};

  utl::Status const drawn{
      cube.Draw([&called](Picture& /*picture*/) { called = true; })};

  EXPECT_EQ(drawn, Error::kWrongState);
  EXPECT_FALSE(called);
}

/*!
 * Test that a cube of pictures does not call a drawing of one bit either while
 * the picture drawn before waits to be shown.
 */
TEST_F(LedCubeTest, RefusesADrawingOfOneBitWhileAPictureWaits) {
  PictureCube cube;
  Start(cube);
  ASSERT_EQ(cube.SetNextFrameReady(), utl::Status::Ok());
  bool called{false};

  utl::Status const drawn{
      cube.Draw([&called](Frame& /*frame*/) { called = true; })};

  EXPECT_EQ(drawn, Error::kWrongState);
  EXPECT_FALSE(called);
}

/*!
 * Test that a drawing of one bit on a cube of pictures is given the voxels
 * lit at any level, so that one that draws only what moves draws on what the
 * cube shows.
 */
TEST_F(LedCubeTest, GivesADrawingOfOneBitTheVoxelsLitAtAnyLevel) {
  PictureCube cube;
  Start(cube);
  Show(cube, [](Picture& picture) {
    picture.SetVoxel(1u, 1u, 1u, Pen{1u});
    picture.SetVoxel(7u, 7u, 7u, Pen{kMaxLevel});
  });
  Frame seen{};

  utl::Status const drawn{
      cube.Draw([&seen](Frame const& frame) { seen = frame; })};

  EXPECT_EQ(drawn, utl::Status::Ok());
  EXPECT_EQ(seen.GetVoxel(1u, 1u, 1u), 1u);
  EXPECT_EQ(seen.GetVoxel(7u, 7u, 7u), 1u);
  EXPECT_EQ(seen.GetVoxel(2u, 1u, 1u), 0u);
}

/*!
 * Test that what a drawing of one bit leaves lit goes to the full level, and
 * what it clears goes dark, whatever their levels were.
 */
TEST_F(LedCubeTest, LaysADrawingOfOneBitAtTheFullLevel) {
  PictureCube cube;
  Start(cube);
  Show(cube, [](Picture& picture) {
    picture.SetVoxel(1u, 2u, 3u, Pen{2u});
    picture.SetVoxel(5u, 6u, 7u, Pen{3u});
  });

  Show(cube, [](Frame& frame) { frame.ClearVoxel(5u, 6u, 7u); });

  EXPECT_EQ(LevelOfNext(cube, 1u, 2u, 3u), kMaxLevel);
  EXPECT_EQ(LevelOfNext(cube, 5u, 6u, 7u), 0u);
}

/*!
 * Test that the Update() that swaps the pictures leaves the next one to the
 * interrupt of plane 3 to copy: it is handed back to the sketch only then, a
 * copy of the one shown.
 */
TEST_F(LedCubeTest, HandsTheNextPictureBackOncePlane3HasCopiedIt) {
  PictureCube cube;
  Start(cube);
  ASSERT_EQ(cube.Draw([](Picture& picture) {
    picture.SetVoxel(0u, 0u, 0u, Pen{6u});
  }),
            utl::Status::Ok());
  ASSERT_EQ(cube.SetNextFrameReady(), utl::Status::Ok());
  RunToTheEndOfTheRefresh(cube);

  cube.Update();
  bool const ready_after_the_swap{cube.next_frame_ready()};
  cube.Light();

  EXPECT_TRUE(ready_after_the_swap);
  EXPECT_FALSE(cube.next_frame_ready());
  EXPECT_EQ(LevelOfNext(cube, 0u, 0u, 0u), 6u);
}

/*!
 * Test that where no interrupt of compare match B comes after the swap, as at
 * level 0, the next Update() copies the picture and hands it back.
 */
TEST_F(LedCubeTest, CopiesThePictureInTheNextUpdateWhereNoPlaneCame) {
  PictureCube cube;
  Start(cube);
  ASSERT_EQ(cube.SetBrightness(0u), utl::Status::Ok());
  ASSERT_EQ(cube.Draw([](Picture& picture) {
    picture.SetVoxel(0u, 0u, 0u, Pen{6u});
  }),
            utl::Status::Ok());
  ASSERT_EQ(cube.SetNextFrameReady(), utl::Status::Ok());
  RunToTheEndOfTheRefresh(cube);

  cube.Update();
  bool const ready_after_the_swap{cube.next_frame_ready()};
  cube.Update();

  EXPECT_TRUE(ready_after_the_swap);
  EXPECT_FALSE(cube.next_frame_ready());
  EXPECT_EQ(LevelOfNext(cube, 0u, 0u, 0u), 6u);
}

/*!
 * Test that a layer whose planes the change of the level cut off, plane 2
 * still waiting in the shift registers, is darkened by zeros at the next
 * Update(), not by a latch of that plane.
 */
TEST_F(LedCubeTest, DarkensALayerTheLevelCutOffByZeros) {
  PictureCube cube;
  Start(cube);
  Show(cube, [](Frame& frame) { frame.SetVoxels(); });
  cube.Update();
  cube.Light();
  ASSERT_EQ(cube.SetBrightness(14u), utl::Status::Ok());
  size_t const before{Latched().size()};

  cube.Update();

  std::vector<Bytes> const latched{LatchedFrom(before)};
  ASSERT_FALSE(latched.empty());
  EXPECT_EQ(latched.front(), Bytes(kShiftRegisters, 0u));
}

/*!
 * Test that a Light() that cuts into the zeros Stop() clears the chain with
 * shifts no plane among them, as what it left in the chain would stay lit until
 * Start().
 */
TEST_F(LedCubeTest, DarkensACubeWithBamThoughLightCutsIntoStop) {
  PictureCube cube;
  Start(cube);
  Show(cube, [](Frame& frame) { frame.SetVoxels(); });
  cube.Update();
  size_t const before{Latched().size()};
  mock_pins.interrupt = [&cube] { cube.Light(); };
  mock_pins.interrupt_after = mock_pins.writes.size() + 1u;

  ASSERT_EQ(cube.Stop(), utl::Status::Ok());

  std::vector<Bytes> const latched{LatchedFrom(before)};
  ASSERT_FALSE(latched.empty());
  EXPECT_EQ(latched.back(), Bytes(kShiftRegisters, 0u));
}

/*!
 * Test that SetBrightness() of a cube with BamTimer<1> refuses a level
 * below the least its timer takes, and leaves the brightness as it was.
 */
TEST_F(LedCubeTest, RefusesALevelBelowTheLeastOfItsTimer) {
  PictureCube cube;
  Start(cube);

  utl::Status const set{cube.SetBrightness(1u)};

  EXPECT_EQ(set, Error::kOutOfRange);
  EXPECT_EQ(BamTimer<1>::Brightness(), kMaxBrightness);
}

/*!
 * Test that a cube with OeBamTimer takes level 1, the darkest, which
 * a cube with BamTimer<1> refuses.
 */
TEST_F(LedCubeTest, TakesTheDarkestLevelWithAPinAtOe) {
  OePictureCube cube;
  Start(cube);

  EXPECT_EQ(cube.SetBrightness(1u), utl::Status::Ok());
  EXPECT_EQ((OeBamTimer<1, 9>::Brightness()), 1u);
}

/*!
 * Test that at the darkest level, where every plane is a pulse, plane 3's the
 * last, the next picture is copied after that pulse, and handed back to the
 * sketch only then.
 */
TEST_F(LedCubeTest, HandsTheNextPictureBackAfterTheLastPulse) {
  OePictureCube cube;
  Start(cube);
  ASSERT_EQ(cube.SetBrightness(1u), utl::Status::Ok());
  ASSERT_EQ(cube.Draw([](Picture& picture) {
    picture.SetVoxel(0u, 0u, 0u, Pen{6u});
  }),
            utl::Status::Ok());
  ASSERT_EQ(cube.SetNextFrameReady(), utl::Status::Ok());
  RunToTheEndOfTheRefresh(cube);
  cube.Update();
  cube.Light();
  cube.Light();
  cube.Light();
  bool const ready_before_the_last{cube.next_frame_ready()};

  cube.Light();

  EXPECT_TRUE(ready_before_the_last);
  EXPECT_FALSE(cube.next_frame_ready());
  EXPECT_EQ(LevelOfNext(cube, 0u, 0u, 0u), 6u);
}

}  // namespace
}  // namespace ledcube

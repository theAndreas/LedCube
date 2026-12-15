// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Hourglass.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/HourglassFixture.h"

namespace ledcube {
namespace {

// Tests, where the compiler checks it, that it has the members a Player calls,
// of the types Animation.h names.
TEST(HourglassTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<Hourglass>::kValue,
                "Hourglass is an animation a Player can play");
}

// Tests the sand before a step: a square of 8 x 8 voxels in layer 7, 6 x 6 in
// layer 6, 4 x 4 in layer 5 and 2 x 2 in layer 4, the neck.
TEST(HourglassTest, StartsWithTheSandInTheTopHalf) {
  Hourglass const hourglass;
  Frame frame;

  hourglass.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(0, 7), 0xFFu);
  EXPECT_EQ(frame.GetVoxelsXFast(0, 6), 0x00u);
  EXPECT_EQ(frame.GetVoxelsXFast(1, 6), 0x7Eu);
  EXPECT_EQ(frame.GetVoxelsXFast(3, 4), 0x18u);
  EXPECT_EQ(frame.GetVoxelsXFast(3, 3), 0x00u);
}

// Tests a frame lit in full, of which only the sand may stay lit.
TEST(HourglassTest, DarkensWhatItFindsFirst) {
  Hourglass const hourglass;
  Frame frame;
  frame.SetVoxels();

  hourglass.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0x00u);
}

/*
 * Tests the first step: a grain leaves the middle of the top layer and lands in
 * the middle of the bottom one, while a stream falls through the bottom half's
 * middle.
 */
TEST(HourglassTest, LetsTheFirstGrainTrickleThroughTheMiddle) {
  Hourglass hourglass;
  StepBy(hourglass, 1u);
  Frame frame;

  hourglass.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(3, 7), 0xF7u);
  EXPECT_EQ(frame.GetVoxelsXFast(3, 2), 0x18u);
  EXPECT_EQ(frame.GetVoxelsXFast(3, 0), 0x18u);
}

// Tests 20 grains, which fill the pile's shells 0 and 1 and hollow the top half
// out about its middle.
TEST(HourglassTest, HollowsTheTopAsThePileGrows) {
  Hourglass hourglass;
  StepBy(hourglass, 20u);
  Frame frame;

  hourglass.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(3, 7), 0xC3u);
  EXPECT_EQ(frame.GetVoxelsXFast(3, 6), 0x66u);
  EXPECT_EQ(frame.GetVoxelsXFast(3, 0), 0x3Cu);
}

// Tests the 21st grain, the first of the next shell, at (1, 1) of the bottom
// layer.
TEST(HourglassTest, StartsTheNextShellOfThePileGrainByGrain) {
  Hourglass hourglass;
  StepBy(hourglass, 21u);
  Frame frame;

  hourglass.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(1, 0), 0x02u);
  EXPECT_EQ(frame.GetVoxelsXFast(1, 7), 0xFDu);
}

// Tests 56 grains, which fill the shells 0 to 2 and leave (0, 0) of the bottom
// layer, in the last shell, dark.
TEST(HourglassTest, FillsTheFirstThreeShellsWith56Grains) {
  Hourglass hourglass;
  StepBy(hourglass, 56u);
  Frame frame;

  hourglass.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0x00u);
  EXPECT_EQ(frame.GetVoxelsXFast(0, 7), 0xFFu);
}

// Tests the 57th grain, the first of the last shell, at (0, 0) of the bottom
// layer.
TEST(HourglassTest, StartsTheLastShellWithThe57thGrain) {
  Hourglass hourglass;
  StepBy(hourglass, 57u);
  Frame frame;

  hourglass.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0x01u);
  EXPECT_EQ(frame.GetVoxelsXFast(0, 7), 0xFEu);
}

// Tests step 119: the last grain still in the neck, at (4, 4, 4); its place in
// the pile, (4, 4, 3), lit by the stream.
TEST(HourglassTest, KeepsTheLastGrainInTheNeckAfter119Steps) {
  Hourglass hourglass;
  StepBy(hourglass, 119u);
  Frame frame;

  hourglass.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(4, 4), 0x10u);
  EXPECT_EQ(frame.GetVoxelsXFast(3, 4), 0x00u);
  EXPECT_EQ(frame.GetVoxelsXFast(4, 3), 0x18u);
}

// Tests step 120, at which the last of the 120 grains has fallen.
TEST(HourglassTest, HasAllTheSandInTheBottomHalfAfter120Steps) {
  Hourglass hourglass;
  StepBy(hourglass, 120u);
  Frame frame;

  hourglass.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(0, 7), 0x00u);
  EXPECT_EQ(frame.GetVoxelsXFast(3, 4), 0x00u);
  EXPECT_EQ(frame.GetVoxelsXFast(3, 3), 0x18u);
  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0xFFu);
}

// Tests step 130, the last of the ten the sand rests before it turns.
TEST(HourglassTest, RestsAtTheBottomUntilStep130) {
  Hourglass hourglass;
  StepBy(hourglass, 130u);
  Frame frame;

  hourglass.Draw(frame);

  EXPECT_FALSE(hourglass.IsDone());
  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0xFFu);
}

// Tests step 131, a quarter turn about the x axis: the bottom layer becomes the
// side at y 0, the pile's tip the voxels at (3, 3, 4) and (4, 3, 4).
TEST(HourglassTest, TurnsAQuarterAtStep131) {
  Hourglass hourglass;
  StepBy(hourglass, 131u);
  Frame frame;

  hourglass.Draw(frame);

  EXPECT_FALSE(hourglass.IsDone());
  EXPECT_EQ(frame.GetVoxelsXFast(0, 5), 0xFFu);
  EXPECT_EQ(frame.GetVoxelsXFast(1, 7), 0x00u);
  EXPECT_EQ(frame.GetVoxelsXFast(3, 4), 0x18u);
  EXPECT_EQ(frame.GetVoxelsXFast(4, 4), 0x00u);
  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0xFFu);
  EXPECT_EQ(frame.GetVoxelsXFast(1, 0), 0x00u);
}

// Tests step 132, the second quarter turn: the sand in the top half, and the
// hourglass done.
TEST(HourglassTest, IsDoneTurnedOverAfter132Steps) {
  Hourglass hourglass;
  StepBy(hourglass, 132u);
  Frame frame;

  hourglass.Draw(frame);

  EXPECT_TRUE(hourglass.IsDone());
  EXPECT_EQ(frame.GetVoxelsXFast(0, 7), 0xFFu);
  EXPECT_EQ(frame.GetVoxelsXFast(3, 4), 0x18u);
  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0x00u);
}

// Tests steps past its end, which leave the sand at the top.
TEST(HourglassTest, StaysWithTheSandAtTheTopOnceDone) {
  Hourglass hourglass;
  StepBy(hourglass, 200u);
  Frame frame;

  hourglass.Draw(frame);

  EXPECT_TRUE(hourglass.IsDone());
  EXPECT_EQ(frame.GetVoxelsXFast(0, 7), 0xFFu);
  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0x00u);
}

// Tests the time of a step, also where the compiler computes it.
TEST(HourglassTest, StepsEach50Milliseconds) {
  static_assert(Hourglass::GetMillisecondsPerStep() == 50u, "50 ms");
  EXPECT_EQ(Hourglass::GetMillisecondsPerStep(), 50u);
}

}  // namespace
}  // namespace ledcube

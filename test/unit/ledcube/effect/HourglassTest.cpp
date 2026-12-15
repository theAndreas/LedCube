// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Hourglass.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"

namespace ledcube {
namespace {

static_assert(internal::IsAnimation<Hourglass>::kValue,
              "Hourglass is an animation a Player can play");

void StepBy(Hourglass& hourglass, uint8_t steps) {
  for (uint8_t i{0u}; i < steps; i++) {
    hourglass.Step();
  }
}

// The sand fills a square of 8 x 8 voxels in layer 7, 6 x 6 in layer 6,
// 4 x 4 in layer 5 and 2 x 2 in layer 4, the neck.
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

TEST(HourglassTest, DarkensWhatItFindsFirst) {
  Hourglass const hourglass;
  Frame frame;
  frame.SetVoxels();

  hourglass.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0x00u);
}

// The first grain leaves the middle of the top layer and lands in the middle
// of the bottom one, while a stream falls through the bottom half's middle.
TEST(HourglassTest, LetsTheFirstGrainTrickleThroughTheMiddle) {
  Hourglass hourglass;
  StepBy(hourglass, 1u);
  Frame frame;

  hourglass.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(3, 7), 0xF7u);
  EXPECT_EQ(frame.GetVoxelsXFast(3, 2), 0x18u);
  EXPECT_EQ(frame.GetVoxelsXFast(3, 0), 0x18u);
}

TEST(HourglassTest, HollowsTheTopAsThePileGrows) {
  Hourglass hourglass;
  StepBy(hourglass, 20u);
  Frame frame;

  hourglass.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(3, 7), 0xC3u);
  EXPECT_EQ(frame.GetVoxelsXFast(3, 6), 0x66u);
  EXPECT_EQ(frame.GetVoxelsXFast(3, 0), 0x3Cu);
}

// The 21st grain is the first of the next shell, at (1, 1) of the bottom
// layer.
TEST(HourglassTest, StartsTheNextShellOfThePileGrainByGrain) {
  Hourglass hourglass;
  StepBy(hourglass, 21u);
  Frame frame;

  hourglass.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(1, 0), 0x02u);
  EXPECT_EQ(frame.GetVoxelsXFast(1, 7), 0xFDu);
}

// The first 56 grains fill the shells 0 to 2; the 57th is the first of the
// last, at (0, 0) of the bottom layer.
TEST(HourglassTest, FillsTheFirstThreeShellsWith56Grains) {
  Hourglass hourglass;
  StepBy(hourglass, 56u);
  Frame frame;

  hourglass.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0x00u);
  EXPECT_EQ(frame.GetVoxelsXFast(0, 7), 0xFFu);
}

TEST(HourglassTest, StartsTheLastShellWithThe57thGrain) {
  Hourglass hourglass;
  StepBy(hourglass, 57u);
  Frame frame;

  hourglass.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0x01u);
  EXPECT_EQ(frame.GetVoxelsXFast(0, 7), 0xFEu);
}

// The last grain still in the neck, at (4, 4, 4); its place in the pile,
// (4, 4, 3), lit by the stream.
TEST(HourglassTest, KeepsTheLastGrainInTheNeckAfter119Steps) {
  Hourglass hourglass;
  StepBy(hourglass, 119u);
  Frame frame;

  hourglass.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsXFast(4, 4), 0x10u);
  EXPECT_EQ(frame.GetVoxelsXFast(3, 4), 0x00u);
  EXPECT_EQ(frame.GetVoxelsXFast(4, 3), 0x18u);
}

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

TEST(HourglassTest, RestsAtTheBottomUntilStep130) {
  Hourglass hourglass;
  StepBy(hourglass, 130u);
  Frame frame;

  hourglass.Draw(frame);

  EXPECT_FALSE(hourglass.IsDone());
  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0xFFu);
}

// A quarter turn about the x axis: the bottom layer becomes the side at y 0,
// the pile's tip the voxels at (3, 3, 4) and (4, 3, 4).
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

TEST(HourglassTest, StaysWithTheSandAtTheTopOnceDone) {
  Hourglass hourglass;
  StepBy(hourglass, 200u);
  Frame frame;

  hourglass.Draw(frame);

  EXPECT_TRUE(hourglass.IsDone());
  EXPECT_EQ(frame.GetVoxelsXFast(0, 7), 0xFFu);
  EXPECT_EQ(frame.GetVoxelsXFast(0, 0), 0x00u);
}

TEST(HourglassTest, StepsEach50Milliseconds) {
  static_assert(Hourglass::GetMillisecondsPerStep() == 50u, "50 ms");
  EXPECT_EQ(Hourglass::GetMillisecondsPerStep(), 50u);
}

}  // namespace
}  // namespace ledcube

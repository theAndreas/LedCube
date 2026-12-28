// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Tesseract.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "ledcube/graphics/draw.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that Tesseract has the members a Player calls, of the types Animation.h
 * names, as the compiler checks.
 */
TEST(TesseractTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<Tesseract>::value,
                "Tesseract is an animation a Player can play");
}

/*!
 * Test that at rest it is a cube of the whole cube's edges about one of 4
 * voxels, their corners joined.
 */
TEST(TesseractTest, ShowsACubeWithinACube) {
  Tesseract const effect;
  Frame frame;
  Frame cubes;
  ASSERT_TRUE(
      DrawBox(cubes, Voxel{0u, 0u, 0u}, Voxel{7u, 7u, 7u}, BoxStyle::kEdges)
          .IsOk());
  ASSERT_TRUE(
      DrawBox(cubes, Voxel{2u, 2u, 2u}, Voxel{5u, 5u, 5u}, BoxStyle::kEdges)
          .IsOk());

  effect.Draw(frame);

  EXPECT_EQ(frame.GetVoxel(1u, 1u, 1u), 1u);
  EXPECT_EQ(frame.GetVoxel(6u, 1u, 6u), 1u);
  // The eight voxels between the corners, and no other.
  EXPECT_EQ(CountDiffering(frame, cubes), 8u);
}

/*!
 * Test that after a quarter turn along each axis it looks as before it.
 */
TEST(TesseractTest, LooksTheSameAfterAQuarterTurn) {
  for (uint8_t axis{0u}; axis < 3u; axis++) {
    Frame before;
    Frame after;
    internal::DrawTesseract(before, internal::TesseractTurn{axis, 0u});
    internal::DrawTesseract(after, internal::TesseractTurn{axis, 64u});
    EXPECT_EQ(CountDiffering(before, after), 0u) << "axis " << int{axis};
  }
}

/*!
 * Test that it turns along the axis it is told: halfway through a quarter turn
 * along z the outer cube has left the top or the bottom layer, and along x it
 * is another picture.
 */
TEST(TesseractTest, TurnsAlongTheAxisItIsTold) {
  Frame along_x;
  Frame along_z;

  internal::DrawTesseract(along_x, internal::TesseractTurn{0u, 32u});
  internal::DrawTesseract(along_z, internal::TesseractTurn{2u, 32u});

  EXPECT_NE(LitPlanesAlongX(along_x), 0xFFu);
  EXPECT_EQ(LitPlanesAlongX(along_z), 0xFFu);
  EXPECT_NE(LitLayers(along_z), 0xFFu);
  EXPECT_EQ(LitLayers(along_x), 0xFFu);
}

/*!
 * Test that it rests for 12 steps after the 64 of a quarter turn, and then
 * turns on.
 */
TEST(TesseractTest, RestsAfterAQuarterTurn) {
  Tesseract effect;
  Frame reached;
  Frame rested;
  Frame turned;

  StepBy(effect, 64u);
  effect.Draw(reached);
  StepBy(effect, 12u);
  effect.Draw(rested);
  StepBy(effect, 20u);
  effect.Draw(turned);

  EXPECT_EQ(CountDiffering(reached, rested), 0u);
  EXPECT_NE(CountDiffering(rested, turned), 0u);
}

/*!
 * Test that it turns along x, y and z one after the other, then along x again:
 * 32 steps into each it shows what the turn along that axis does.
 */
TEST(TesseractTest, TurnsAlongOneAxisAfterTheOther) {
  Tesseract effect;
  StepBy(effect, 32u);

  for (uint8_t turn{0u}; turn < 4u; turn++) {
    Frame frame;
    Frame expected;
    effect.Draw(frame);
    internal::DrawTesseract(
        expected,
        internal::TesseractTurn{static_cast<uint8_t>(turn % 3u), 32u});
    EXPECT_EQ(CountDiffering(frame, expected), 0u) << "turn " << int{turn};
    StepBy(effect, 76u);
  }
}

/*!
 * Test that its edges are seen in each step of a round: 96 to 120 voxels.
 */
TEST(TesseractTest, ShowsItsEdgesInEachStep) {
  Tesseract effect;

  for (uint16_t step{0u}; step < 228u; step++) {
    Frame frame;
    effect.Draw(frame);
    EXPECT_GE(CountLit(frame), 96u) << "step " << step;
    EXPECT_LE(CountLit(frame), 120u) << "step " << step;
    effect.Step();
  }
}

/*!
 * Test that it is not done after 1000 steps: it runs on and on.
 */
TEST(TesseractTest, IsNeverDone) {
  Tesseract effect;

  StepBy(effect, 1000u);

  EXPECT_FALSE(effect.IsDone());
}

/*!
 * Test that 50 steps in it draws the same on a frame with every voxel lit as on
 * a dark one.
 */
TEST(TesseractTest, DarkensWhatTheFrameHeld) {
  Tesseract effect;
  StepBy(effect, 50u);
  Frame dark;
  Frame lit;
  lit.SetVoxels();

  effect.Draw(dark);
  effect.Draw(lit);

  EXPECT_NE(CountLit(dark), 0u);
  EXPECT_EQ(CountDiffering(dark, lit), 0u);
}

/*!
 * Test that a step takes 40 ms where it is made with no time of its own.
 */
TEST(TesseractTest, StepsEach40Milliseconds) {
  Tesseract const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 40u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST(TesseractTest, StepsEachTimeItIsMadeWith) {
  Tesseract const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube

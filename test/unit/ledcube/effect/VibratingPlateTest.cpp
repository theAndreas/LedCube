// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/VibratingPlate.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/VibratingPlateFixture.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that VibratingPlate has the members a Player calls, of the types
 * Animation.h names, as the compiler checks.
 */
TEST_F(VibratingPlateTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<VibratingPlate>::value,
                "VibratingPlate is an animation a Player can play");
}

/*!
 * Test that it lights a voxel a column at each step of its five figures of 128
 * steps: a plate without a hole.
 */
TEST_F(VibratingPlateTest, LightsAVoxelAColumn) {
  VibratingPlate effect;

  for (uint16_t step{0u}; step < 640u; step++) {
    Frame frame;
    effect.Draw(frame);
    EXPECT_EQ(CountColumnsLighting(frame, 1u, 1u), 64u) << "step " << step;
    effect.Step();
  }
}

/*!
 * Test that the plate is flat, in the layer 4, where a figure starts, so that
 * none follows another with a jump.
 */
TEST_F(VibratingPlateTest, IsFlatBetweenTwoFigures) {
  for (uint16_t figure{0u}; figure <= 5u; figure++) {
    auto const step{static_cast<uint16_t>(figure * 128u)};
    EXPECT_EQ(LitLayers(SeenAfter<VibratingPlate>(step)), 0x10u)
        << "figure " << figure;
  }
}

/*!
 * Test that the first figure is a saddle: swung out farthest, about step 68,
 * two corners opposite each other are up and the two others down, and half a
 * swing of 16 steps on the other way round.
 */
TEST_F(VibratingPlateTest, StartsWithASaddle) {
  Frame const out{SeenAfter<VibratingPlate>(68u)};
  Frame const back{SeenAfter<VibratingPlate>(84u)};

  EXPECT_EQ(out.GetVoxelsZ(0u, 0u), out.GetVoxelsZ(7u, 7u));
  EXPECT_EQ(out.GetVoxelsZ(0u, 7u), out.GetVoxelsZ(7u, 0u));
  EXPECT_GE(out.GetVoxelsZ(0u, 0u), 0x40u);
  EXPECT_LE(out.GetVoxelsZ(0u, 7u), 0x02u);
  EXPECT_LE(back.GetVoxelsZ(0u, 0u), 0x02u);
  EXPECT_GE(back.GetVoxelsZ(0u, 7u), 0x40u);
}

/*!
 * Test that the second figure swings about the two diagonals, whose 16 columns
 * stay still all the time.
 */
TEST_F(VibratingPlateTest, LeavesTheDiagonalsStill) {
  Frame const out{SeenAfter<VibratingPlate>(128u + 68u)};

  EXPECT_GE(CountStillColumns(128u, 128u), 16u);
  for (uint8_t i{0u}; i < kLedsPerSide; i++) {
    auto const mirrored{static_cast<uint8_t>(kLastCoordinate - i)};
    EXPECT_EQ(out.GetVoxelsZ(i, i), 0x10u) << "x " << int{i};
    EXPECT_EQ(out.GetVoxelsZ(i, mirrored), 0x10u) << "x " << int{i};
  }
}

/*!
 * Test that the five figures differ, each swung out farthest, and that the
 * first follows the last again.
 */
TEST_F(VibratingPlateTest, ShowsFiveFigures) {
  for (uint16_t a{0u}; a < 5u; a++) {
    Frame const one{
        SeenAfter<VibratingPlate>(static_cast<uint16_t>((a * 128u) + 68u))};
    for (uint16_t b{0u}; b < a; b++) {
      Frame const other{
          SeenAfter<VibratingPlate>(static_cast<uint16_t>((b * 128u) + 68u))};
      EXPECT_GT(CountDiffering(one, other), 32u) << a << " and " << b;
    }
  }
  EXPECT_EQ(CountDiffering(SeenAfter<VibratingPlate>(68u),
                           SeenAfter<VibratingPlate>(708u)),
            0u);
}

/*!
 * Test that it is not done after 1000 steps: it runs on and on.
 */
TEST_F(VibratingPlateTest, IsNeverDone) {
  VibratingPlate effect;

  StepBy(effect, 1000u);

  EXPECT_FALSE(effect.IsDone());
}

/*!
 * Test that 30 steps in it draws the same on a frame with every voxel lit as on
 * a dark one.
 */
TEST_F(VibratingPlateTest, DarkensWhatTheFrameHeld) {
  VibratingPlate effect;
  StepBy(effect, 30u);
  Frame dark;
  Frame lit;
  lit.SetVoxels();

  effect.Draw(dark);
  effect.Draw(lit);

  EXPECT_NE(CountLit(dark), 0u);
  EXPECT_EQ(CountDiffering(dark, lit), 0u);
}

/*!
 * Test that a step takes 30 ms where it is made with no time of its own.
 */
TEST_F(VibratingPlateTest, StepsEach30Milliseconds) {
  VibratingPlate const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 30u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST_F(VibratingPlateTest, StepsEachTimeItIsMadeWith) {
  VibratingPlate const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube

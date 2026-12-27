// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/MorphingSolids.h"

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
 * Test that MorphingSolids has the members a Player calls, of the types
 * Animation.h names, as the compiler checks.
 */
TEST(MorphingSolidsTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<MorphingSolids>::value,
                "MorphingSolids is an animation a Player can play");
}

/*!
 * Test that the first solid is a hollow sphere: it touches the middle of each
 * face, and neither a corner nor the middle of the cube is lit.
 */
TEST(MorphingSolidsTest, ShowsASphere) {
  MorphingSolids const effect;
  Frame frame;

  effect.Draw(frame);

  EXPECT_EQ(frame.GetVoxel(3u, 4u, 0u), 1u);
  EXPECT_EQ(frame.GetVoxel(7u, 3u, 3u), 1u);
  EXPECT_EQ(frame.GetVoxel(0u, 0u, 0u), 0u);
  EXPECT_EQ(frame.GetVoxel(3u, 3u, 3u), 0u);
}

/*!
 * Test that the cube is the walls of a box from 1 to 6.
 */
TEST(MorphingSolidsTest, ShowsACube) {
  Frame frame;
  Frame box;
  ASSERT_TRUE(
      DrawBox(box, Voxel{1u, 1u, 1u}, Voxel{6u, 6u, 6u}, BoxStyle::kWalls)
          .IsOk());

  internal::DrawMorphed(frame, internal::Solid::kCube, 0u);

  EXPECT_EQ(CountDiffering(frame, box), 0u);
}

/*!
 * Test that the octahedron has its tips in the middle of the faces and is dark
 * toward the edges and in its middle.
 */
TEST(MorphingSolidsTest, ShowsAnOctahedron) {
  Frame frame;

  internal::DrawMorphed(frame, internal::Solid::kOctahedron, 0u);

  EXPECT_EQ(CountLitInLayer(frame, 7u), 4u);
  EXPECT_EQ(CountLitInLayer(frame, 0u), 4u);
  EXPECT_EQ(frame.GetVoxel(7u, 4u, 4u), 1u);
  EXPECT_EQ(frame.GetVoxel(1u, 1u, 4u), 0u);
  EXPECT_EQ(frame.GetVoxel(3u, 3u, 3u), 0u);
}

/*!
 * Test that the ring lies flat about the central axis, in the layers 2 to 5,
 * with a hole in its middle.
 */
TEST(MorphingSolidsTest, ShowsARing) {
  Frame frame;

  internal::DrawMorphed(frame, internal::Solid::kRing, 0u);

  EXPECT_EQ(LitLayers(frame), 0x3Cu);
  EXPECT_EQ(GlyphColumnAt(frame, 3u, 4u), 0u);
  EXPECT_EQ(frame.GetVoxel(6u, 4u, 4u), 1u);
  EXPECT_EQ(frame.GetVoxel(0u, 0u, 3u), 0u);
}

/*!
 * Test that a solid no enumerator names draws nothing.
 */
TEST(MorphingSolidsTest, DrawsNothingOfASolidWithNoName) {
  Frame frame;
  frame.SetVoxels();

  internal::DrawMorphed(frame, static_cast<internal::Solid>(9u), 0u);

  EXPECT_EQ(CountLit(frame), 0u);
}

/*!
 * Test that a solid stays for 20 steps and is the next one after 24 more; the
 * sphere, the cube, the octahedron, the ring, and the sphere again.
 */
TEST(MorphingSolidsTest, BecomesOneSolidAfterTheOther) {
  MorphingSolids effect;

  for (uint8_t turn{0u}; turn < 5u; turn++) {
    auto const solid{static_cast<internal::Solid>(turn % 4u)};
    Frame expected;
    internal::DrawMorphed(expected, solid, 0u);
    Frame reached;
    effect.Draw(reached);
    StepBy(effect, 20u);
    Frame stayed;
    effect.Draw(stayed);
    EXPECT_EQ(CountDiffering(reached, expected), 0u) << "turn " << int{turn};
    EXPECT_EQ(CountDiffering(stayed, expected), 0u) << "turn " << int{turn};
    StepBy(effect, 24u);
  }
}

/*!
 * Test that it flows: in no step of a round do more than 72 of the 512 voxels
 * change, and there is always something to see.
 */
TEST(MorphingSolidsTest, FlowsFromStepToStep) {
  MorphingSolids effect;
  Frame before;
  effect.Draw(before);

  for (uint16_t step{0u}; step < 176u; step++) {
    effect.Step();
    Frame frame;
    effect.Draw(frame);
    EXPECT_LE(CountDiffering(before, frame), 72u) << "step " << step;
    EXPECT_GE(CountLit(frame), 80u) << "step " << step;
    before = frame;
  }
}

/*!
 * Test that it is not done after 1000 steps: it runs on and on.
 */
TEST(MorphingSolidsTest, IsNeverDone) {
  MorphingSolids effect;

  StepBy(effect, 1000u);

  EXPECT_FALSE(effect.IsDone());
}

/*!
 * Test that 50 steps in it draws the same on a frame with every voxel lit as on
 * a dark one.
 */
TEST(MorphingSolidsTest, DarkensWhatTheFrameHeld) {
  MorphingSolids effect;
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
 * Test that a step takes 50 ms where it is made with no time of its own.
 */
TEST(MorphingSolidsTest, StepsEach50Milliseconds) {
  MorphingSolids const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 50u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST(MorphingSolidsTest, StepsEachTimeItIsMadeWith) {
  MorphingSolids const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube

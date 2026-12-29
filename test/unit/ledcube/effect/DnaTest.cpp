// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Dna.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/DnaFixture.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that Dna has the members a Player calls, of the types Animation.h
 * names, as the compiler checks.
 */
TEST_F(DnaTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<Dna>::value,
                "Dna is an animation a Player can play");
}

/*!
 * Test that for the first 96 steps each second layer from the bottom holds a
 * rung through the axis, and those between the two strands alone.
 */
TEST_F(DnaTest, IsADoubleHelixWithRungs) {
  Dna effect;

  for (uint8_t step{0u}; step <= 96u; step++) {
    Frame frame;
    effect.Draw(frame);
    for (uint8_t z{0u}; z < kLedsPerSide; z += 2u) {
      EXPECT_NE(CountLitAboutTheAxis(frame, z), 0u) << "step " << int{step};
      EXPECT_EQ(CountLitInLayer(frame, static_cast<uint8_t>(z + 1u)), 2u);
    }
    effect.Step();
  }
}

/*!
 * Test that it opens from the top: at step 128, half way, the rungs of the
 * lower half are whole and those of the upper half torn in two.
 */
TEST_F(DnaTest, OpensFromTheTop) {
  Frame const half{SeenAfter<Dna>(128u)};

  EXPECT_NE(CountLitAboutTheAxis(half, 0u), 0u);
  EXPECT_NE(CountLitAboutTheAxis(half, 2u), 0u);
  EXPECT_EQ(CountLitAboutTheAxis(half, 4u), 0u);
  EXPECT_EQ(CountLitAboutTheAxis(half, 6u), 0u);
}

/*!
 * Test that from step 160 to 192 it is open: no rung reaches the axis, each
 * half of one still hangs on its strand, and the strands stand upright, 2
 * columns lit from the bottom to the top.
 */
TEST_F(DnaTest, StandsOpenWithUprightStrands) {
  Dna effect;
  StepBy(effect, 160u);

  for (uint8_t step{160u}; step <= 192u; step++) {
    Frame frame;
    effect.Draw(frame);
    for (uint8_t z{0u}; z < kLedsPerSide; z += 2u) {
      EXPECT_EQ(CountLitAboutTheAxis(frame, z), 0u) << "step " << int{step};
      EXPECT_GE(CountLitInLayer(frame, z), 4u) << "step " << int{step};
    }
    EXPECT_EQ(CountColumnsLighting(frame, 8u, 8u), 2u) << "step " << int{step};
    effect.Step();
  }
}

/*!
 * Test that it closes from the bottom: at step 224, half way, it is closed in
 * the lower half and open in the upper one.
 */
TEST_F(DnaTest, ClosesFromTheBottom) {
  Frame const half{SeenAfter<Dna>(224u)};

  EXPECT_NE(CountLitAboutTheAxis(half, 2u), 0u);
  EXPECT_EQ(CountLitAboutTheAxis(half, 4u), 0u);
}

/*!
 * Test that it turns, and after a round of 256 steps shows its start again.
 */
TEST_F(DnaTest, TurnsAndStartsAnew) {
  Frame const start{SeenAfter<Dna>(0u)};

  EXPECT_NE(CountDiffering(start, SeenAfter<Dna>(16u)), 0u);
  EXPECT_EQ(CountDiffering(start, SeenAfter<Dna>(256u)), 0u);
}

/*!
 * Test that it is not done after 1000 steps: it runs on and on.
 */
TEST_F(DnaTest, IsNeverDone) {
  Dna effect;

  StepBy(effect, 1000u);

  EXPECT_FALSE(effect.IsDone());
}

/*!
 * Test that 130 steps in it draws the same on a frame with every voxel lit as
 * on a dark one.
 */
TEST_F(DnaTest, DarkensWhatTheFrameHeld) {
  Dna effect;
  StepBy(effect, 130u);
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
TEST_F(DnaTest, StepsEach40Milliseconds) {
  Dna const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 40u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST_F(DnaTest, StepsEachTimeItIsMadeWith) {
  Dna const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube

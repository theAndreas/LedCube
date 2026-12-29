// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/IsingModel.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/IsingModelFixture.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that IsingModel has the members a Player calls, of the types Animation.h
 * names, as the compiler checks.
 */
TEST_F(IsingModelTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<IsingModel>::value,
                "IsingModel is an animation a Player can play");
}

/*!
 * Test that the cube is dark before the first step, which spreads the voxels.
 */
TEST_F(IsingModelTest, StartsDark) {
  EXPECT_EQ(CountLit(SeenAfter<IsingModel>(0u)), 0u);
}

/*!
 * Test that 90 voxels are lit after each step of more than a round of 460: they
 * move, and none is lost or added.
 */
TEST_F(IsingModelTest, KeepsItsVoxels) {
  IsingModel effect;

  for (uint16_t step{1u}; step <= 500u; step++) {
    effect.Step();
    Frame frame;
    effect.Draw(frame);
    EXPECT_EQ(CountLit(frame), 90u) << "step " << step;
  }
}

/*!
 * Test that the voxels stick together in the cold and fall apart in the heat,
 * whatever the seed.
 *
 * - At the end of the cold, step 400, they have half as many neighbours again
 *   as after the first step at least.
 * - At the end of the heat, step 460, they have lost a third of them at least.
 * - At the end of the next cold, step 860, they stick together again.
 */
TEST_P(IsingModelSeedTest, CondensesAndEvaporates) {
  IsingModel effect;
  Frame fog;
  Frame drop;
  Frame heated;
  Frame drop_again;

  effect.Step();
  effect.Draw(fog);
  StepBy(effect, 399u);
  effect.Draw(drop);
  StepBy(effect, 60u);
  effect.Draw(heated);
  StepBy(effect, 400u);
  effect.Draw(drop_again);

  EXPECT_GE(CountNeighbours(drop) * 2u, CountNeighbours(fog) * 3u);
  EXPECT_LE(CountNeighbours(heated) * 3u, CountNeighbours(drop) * 2u);
  EXPECT_GE(CountNeighbours(drop_again) * 2u, CountNeighbours(heated) * 3u);
}

INSTANTIATE_TEST_SUITE_P(Seeds, IsingModelSeedTest, ::testing::Range(1u, 51u));

/*!
 * Test that it is not done after 1000 steps: it runs on and on.
 */
TEST_F(IsingModelTest, IsNeverDone) {
  IsingModel effect;

  StepBy(effect, 1000u);

  EXPECT_FALSE(effect.IsDone());
}

/*!
 * Test that 30 steps in it draws the same on a frame with every voxel lit as on
 * a dark one.
 */
TEST_F(IsingModelTest, DarkensWhatTheFrameHeld) {
  IsingModel effect;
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
TEST_F(IsingModelTest, StepsEach30Milliseconds) {
  IsingModel const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 30u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST_F(IsingModelTest, StepsEachTimeItIsMadeWith) {
  IsingModel const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube

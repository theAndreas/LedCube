// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/WindTurbine.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/WindTurbineFixture.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that WindTurbine has the members a Player calls, of the types
 * Animation.h names, as the compiler checks.
 */
TEST_F(WindTurbineTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<WindTurbine>::value,
                "WindTurbine is an animation a Player can play");
}

/*!
 * Test that at the start one of its three blades points to the side and the
 * others up and down on the opposite one, all in front of the tower.
 */
TEST_F(WindTurbineTest, HasThreeBlades) {
  Frame const start{SeenAfter<WindTurbine>(0u)};

  EXPECT_EQ(start.GetVoxel(7u, 2u, 4u), 1u);
  EXPECT_EQ(start.GetVoxel(2u, 2u, 7u), 1u);
  EXPECT_EQ(start.GetVoxel(2u, 2u, 1u), 1u);
}

/*!
 * Test that the tower stands, 2 x 2 voxels wide and 4 high, through 1000 steps
 * of any wind.
 */
TEST_F(WindTurbineTest, StandsOnItsTower) {
  WindTurbine effect;

  for (uint16_t step{0u}; step < 1000u; step++) {
    Frame frame;
    effect.Draw(frame);
    EXPECT_EQ(CountLitOfTheTower(frame), 16u) << "step " << step;
    effect.Step();
  }
}

/*!
 * Test that the rotor turns in one plane in front of the tower while the wind
 * stays: over the first 160 steps all beside the tower lies at y 2.
 */
TEST_F(WindTurbineTest, TurnsItsRotorInFrontOfTheTower) {
  WindTurbine effect;

  for (uint8_t step{0u}; step < 160u; step++) {
    Frame frame;
    effect.Draw(frame);
    EXPECT_EQ(CountLit(frame), CountLitAtY(frame, 2u) + 16u)
        << "step " << int{step};
    effect.Step();
  }
}

/*!
 * Test that the rotor gathers speed: it moves on fewer of the first 20 steps
 * than of the 20 from step 100 on.
 */
TEST_F(WindTurbineTest, GathersSpeed) {
  WindTurbine effect;
  uint8_t const at_first{StepsThatMove(effect, 20u)};
  StepBy(effect, 80u);

  EXPECT_LT(at_first, StepsThatMove(effect, 20u));
}

/*!
 * Test that within 100 winds there is a calm, in which it stands still for 30
 * steps on end, and that it moves on after it.
 */
TEST_F(WindTurbineTest, StandsStillInACalm) {
  WindTurbine effect;
  uint8_t still{0u};
  uint16_t steps{0u};

  while ((still < 30u) && (steps < 16000u)) {
    bool const moves{StepsThatMove(effect, 1u) != 0u};
    still = moves ? uint8_t{0u} : static_cast<uint8_t>(still + 1u);
    steps++;
  }

  EXPECT_EQ(still, 30u);
  EXPECT_NE(StepsThatMove(effect, 3200u), 0u);
}

/*!
 * Test that the head turns to the wind from every side: within 100 winds its
 * hub is seen in front of each side of the tower.
 */
TEST_F(WindTurbineTest, TurnsIntoTheWindFromEverySide) {
  WindTurbine effect;
  Frame seen;

  for (uint16_t step{0u}; step < 16000u; step++) {
    Frame frame;
    effect.Draw(frame);
    AddLit(seen, frame);
    effect.Step();
  }

  EXPECT_EQ(seen.GetVoxel(4u, 2u, 4u), 1u);
  EXPECT_EQ(seen.GetVoxel(5u, 4u, 4u), 1u);
  EXPECT_EQ(seen.GetVoxel(4u, 5u, 4u), 1u);
  EXPECT_EQ(seen.GetVoxel(2u, 4u, 4u), 1u);
}

/*!
 * Test that the head turns the shorter way: to a wind a quarter of a turn to
 * either side, which comes after 160 steps, it has turned in 64 more.
 */
TEST_F(WindTurbineTest, TurnsTheShorterWayIntoTheWind) {
  ASSERT_TRUE(SeedForAWindFrom(64u));
  Frame const to_the_right{SeenAfter<WindTurbine>(224u)};
  ASSERT_TRUE(SeedForAWindFrom(192u));
  Frame const to_the_left{SeenAfter<WindTurbine>(224u)};

  EXPECT_EQ(to_the_right.GetVoxel(5u, 4u, 4u), 1u);
  EXPECT_EQ(CountLitAtX(to_the_right, 2u), 0u);
  EXPECT_EQ(to_the_left.GetVoxel(2u, 4u, 4u), 1u);
  EXPECT_EQ(CountLitAtX(to_the_left, 5u), 0u);
}

/*!
 * Test that it is not done after 1000 steps: it runs on and on.
 */
TEST_F(WindTurbineTest, IsNeverDone) {
  WindTurbine effect;

  StepBy(effect, 1000u);

  EXPECT_FALSE(effect.IsDone());
}

/*!
 * Test that 300 steps in it draws the same on a frame with every voxel lit as
 * on a dark one.
 */
TEST_F(WindTurbineTest, DarkensWhatTheFrameHeld) {
  WindTurbine effect;
  StepBy(effect, 300u);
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
TEST_F(WindTurbineTest, StepsEach30Milliseconds) {
  WindTurbine const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 30u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST_F(WindTurbineTest, StepsEachTimeItIsMadeWith) {
  WindTurbine const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube

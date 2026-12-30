// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/KnightsTour.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include <cstdlib>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/KnightsTourFixture.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that KnightsTour has the members a Player calls, of the types
 * Animation.h names, as the compiler checks.
 */
TEST_F(KnightsTourTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<KnightsTour>::value,
                "KnightsTour is an animation a Player can play");
}

/*!
 * Test that the knight leaps as a chess knight does, by one field along the one
 * axis and two along the other, and with the 64th leap back to the first field.
 */
TEST_F(KnightsTourTest, LeapsAsAKnightDoes) {
  KnightsTour effect;
  Voxel from{KnightIn(effect)};

  for (uint8_t leap{0u}; leap < 64u; leap++) {
    StepLeap(effect);
    Voxel const to{KnightIn(effect)};
    int const across{std::abs(int{to.x} - int{from.x})};
    int const along{std::abs(int{to.y} - int{from.y})};
    EXPECT_EQ(across * along, 2) << "leap " << int{leap};
    from = to;
  }
  EXPECT_EQ(from.x, 0u);
  EXPECT_EQ(from.y, 0u);
}

/*!
 * Test that one field more is lit with each leap of 8 steps, the whole floor
 * after 63 leaps, and one less with each from then on, until none is after 127
 * and it begins anew after 128.
 */
TEST_F(KnightsTourTest, VisitsEachFieldOnce) {
  EXPECT_EQ(CountLitInLayer(SeenAfter<KnightsTour>(0u), 0u), 1u);
  EXPECT_EQ(CountLitInLayer(SeenAfter<KnightsTour>(8u), 0u), 2u);
  EXPECT_EQ(CountLitInLayer(SeenAfter<KnightsTour>(248u), 0u), 32u);
  EXPECT_EQ(CountLitInLayer(SeenAfter<KnightsTour>(504u), 0u), 64u);
  EXPECT_EQ(CountLitInLayer(SeenAfter<KnightsTour>(512u), 0u), 63u);
  EXPECT_EQ(CountLitInLayer(SeenAfter<KnightsTour>(1008u), 0u), 1u);
  EXPECT_EQ(CountLitInLayer(SeenAfter<KnightsTour>(1016u), 0u), 0u);
  EXPECT_EQ(
      CountDiffering(SeenAfter<KnightsTour>(1024u), SeenAfter<KnightsTour>(0u)),
      0u);
}

/*!
 * Test that a field is lit once the knight stands on it, and dark once it
 * stands there again: that at x 2, y 1 after the first leap and after the 65th.
 */
TEST_F(KnightsTourTest, LightsTheFieldItStandsOn) {
  EXPECT_EQ(SeenAfter<KnightsTour>(7u).GetVoxel(2u, 1u, 0u), 0u);
  EXPECT_NE(SeenAfter<KnightsTour>(8u).GetVoxel(2u, 1u, 0u), 0u);
  EXPECT_NE(SeenAfter<KnightsTour>(519u).GetVoxel(2u, 1u, 0u), 0u);
  EXPECT_EQ(SeenAfter<KnightsTour>(520u).GetVoxel(2u, 1u, 0u), 0u);
}

/*!
 * Test that the knight, 3 voxels high, stands on its field for 5 steps and is a
 * layer higher in the 3 of its leap, on its way from x 0, y 0 to x 2, y 1.
 */
TEST_F(KnightsTourTest, LeapsFromFieldToField) {
  EXPECT_EQ(SeenAfter<KnightsTour>(4u).GetVoxelsZ(0u, 0u), 0x0Fu);
  EXPECT_EQ(SeenAfter<KnightsTour>(5u).GetVoxelsZ(1u, 0u), 0x1Cu);
  EXPECT_EQ(SeenAfter<KnightsTour>(6u).GetVoxelsZ(1u, 1u), 0x1Cu);
  EXPECT_EQ(SeenAfter<KnightsTour>(7u).GetVoxelsZ(2u, 1u), 0x1Cu);
  EXPECT_EQ(SeenAfter<KnightsTour>(7u).GetVoxelsZ(0u, 0u), 0x01u);
  EXPECT_EQ(SeenAfter<KnightsTour>(8u).GetVoxelsZ(2u, 1u), 0x0Fu);
}

/*!
 * Test that it is not done after 1000 steps: it runs on and on.
 */
TEST_F(KnightsTourTest, IsNeverDone) {
  KnightsTour effect;

  StepBy(effect, 1000u);

  EXPECT_FALSE(effect.IsDone());
}

/*!
 * Test that 200 steps in it draws the same on a frame with every voxel lit as
 * on a dark one.
 */
TEST_F(KnightsTourTest, DarkensWhatTheFrameHeld) {
  KnightsTour effect;
  StepBy(effect, 200u);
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
TEST_F(KnightsTourTest, StepsEach50Milliseconds) {
  KnightsTour const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 50u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST_F(KnightsTourTest, StepsEachTimeItIsMadeWith) {
  KnightsTour const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube

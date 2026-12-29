// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Frog.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/FrogFixture.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that Frog has the members a Player calls, of the types Animation.h
 * names, as the compiler checks.
 */
TEST_F(FrogTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<Frog>::value,
                "Frog is an animation a Player can play");
}

/*!
 * Test that it leaps from leaf to leaf round the pond: it sits on the one at x
 * and y 0, and 32, 64 and 96 steps later on the next, counterclockwise, and
 * after 128 on the first again.
 */
TEST_F(FrogTest, LeapsRoundThePond) {
  EXPECT_EQ(SeatedAt(SeenAfter<Frog>(0u)), "0 0");
  EXPECT_EQ(SeatedAt(SeenAfter<Frog>(16u)), "0 0");
  EXPECT_EQ(SeatedAt(SeenAfter<Frog>(32u)), "5 0");
  EXPECT_EQ(SeatedAt(SeenAfter<Frog>(64u)), "5 5");
  EXPECT_EQ(SeatedAt(SeenAfter<Frog>(96u)), "0 5");
  EXPECT_EQ(SeatedAt(SeenAfter<Frog>(128u)), "0 0");
  EXPECT_EQ(SeatedAt(SeenAfter<Frog>(159u)), "0 0");
}

/*!
 * Test that it leaps in an arc: at the middle of the leap, step 24, its body is
 * at x 4 and 5 in layer 3, its eyes above it ahead, and its hind legs behind
 * and below it; 2 steps after it leaves and 2 before it lands, a layer lower.
 */
TEST_F(FrogTest, LeapsInAnArc) {
  Frame const highest{SeenAfter<Frog>(24u)};

  EXPECT_EQ(highest.GetVoxelsX(0u, 2u), 0x08u);
  EXPECT_EQ(highest.GetVoxelsX(1u, 2u), 0u);
  EXPECT_EQ(highest.GetVoxelsX(1u, 3u), 0x30u);
  EXPECT_EQ(highest.GetVoxelsX(2u, 4u), 0x20u);
  EXPECT_EQ(SeenAfter<Frog>(18u).GetVoxelsX(1u, 2u), 0x0Cu);
  EXPECT_EQ(SeenAfter<Frog>(30u).GetVoxelsX(1u, 2u), 0x60u);
}

/*!
 * Test that the fly goes round above it three times on its round, and hovers
 * where the tongue reaches until step 140: in the layers 5 and 6 by turns, 4
 * steps each.
 */
TEST_F(FrogTest, LetsTheFlyCircle) {
  EXPECT_NE(SeenAfter<Frog>(0u).GetVoxel(6u, 1u, 5u), 0u);
  EXPECT_NE(SeenAfter<Frog>(5u).GetVoxel(4u, 0u, 6u), 0u);
  EXPECT_EQ(RoundsOfTheFly(), 3u);
  Frog effect;
  for (uint8_t step{0u}; step < 140u; step++) {
    Frame frame;
    effect.Draw(frame);
    bool const is_high{((step / 4u) % 2u) != 0u};
    EXPECT_EQ(CountLitInLayer(frame, 5u), is_high ? 0u : 1u)
        << "step " << int{step};
    EXPECT_EQ(CountLitInLayer(frame, 6u), is_high ? 1u : 0u)
        << "step " << int{step};
    effect.Step();
  }
}

/*!
 * Test that it catches the fly: its tongue goes out by a voxel a step from step
 * 140 on, reaches it at step 144, and is back at step 148, and the fly is gone
 * until the next round.
 */
TEST_F(FrogTest, CatchesTheFly) {
  EXPECT_EQ(PictureOfTheTongue(SeenAfter<Frog>(140u)), "...#");
  EXPECT_EQ(PictureOfTheTongue(SeenAfter<Frog>(142u)), "##.#");
  EXPECT_EQ(PictureOfTheTongue(SeenAfter<Frog>(144u)), "####");
  EXPECT_EQ(PictureOfTheTongue(SeenAfter<Frog>(145u)), "###.");
  EXPECT_EQ(PictureOfTheTongue(SeenAfter<Frog>(147u)), "#...");
  EXPECT_EQ(PictureOfTheTongue(SeenAfter<Frog>(148u)), "....");
  EXPECT_EQ(PictureOfTheTongue(SeenAfter<Frog>(159u)), "....");
  EXPECT_EQ(CountDiffering(SeenAfter<Frog>(0u), SeenAfter<Frog>(160u)), 0u);
}

/*!
 * Test that a leaf of 3 x 3 voxels lies in each corner of the pond.
 */
TEST_F(FrogTest, LaysALeafInEachCorner) {
  Frame const frame{SeenAfter<Frog>(24u)};

  for (uint8_t i{0u}; i < 3u; i++) {
    EXPECT_EQ(frame.GetVoxelsX(i, 0u), 0xE7u) << "y " << int{i};
    auto const far{static_cast<uint8_t>(i + 5u)};
    EXPECT_EQ(frame.GetVoxelsX(far, 0u), 0xE7u) << "y " << int{far};
  }
  EXPECT_EQ(CountLitInLayer(frame, 0u), 36u);
}

/*!
 * Test that it is not done after 1000 steps: it runs on and on.
 */
TEST_F(FrogTest, IsNeverDone) {
  Frog effect;

  StepBy(effect, 1000u);

  EXPECT_FALSE(effect.IsDone());
}

/*!
 * Test that 20 steps in it draws the same on a frame with every voxel lit as on
 * a dark one.
 */
TEST_F(FrogTest, DarkensWhatTheFrameHeld) {
  Frog effect;
  StepBy(effect, 20u);
  Frame dark;
  Frame lit;
  lit.SetVoxels();

  effect.Draw(dark);
  effect.Draw(lit);

  EXPECT_NE(CountLit(dark), 0u);
  EXPECT_EQ(CountDiffering(dark, lit), 0u);
}

/*!
 * Test that a step takes 60 ms where it is made with no time of its own.
 */
TEST_F(FrogTest, StepsEach60Milliseconds) {
  Frog const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 60u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST_F(FrogTest, StepsEachTimeItIsMadeWith) {
  Frog const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube

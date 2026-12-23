// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Heartbeat.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/HeartbeatFixture.h"

namespace ledcube {
namespace {

/*!
 * Test that it has, where the compiler checks it, the members a Player calls,
 * of the types Animation.h names.
 */
TEST(HeartbeatTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<Heartbeat>::kValue,
                "Heartbeat is an animation a Player can play");
}

/*!
 * Test that the picture before a step is the shell of radius 3 half voxels: the
 * eight voxels about the center.
 */
TEST(HeartbeatTest, StartsAtRest) {
  Heartbeat const heart;
  Frame frame;

  heart.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsX(3, 3), 0x18u);
  EXPECT_EQ(frame.GetVoxelsX(2, 2), 0x00u);
}

/*!
 * Test that drawing on a frame lit in full darkens all of it but the shell.
 */
TEST(HeartbeatTest, DarkensWhatItFindsFirst) {
  Heartbeat const heart;
  Frame frame;
  frame.SetVoxels();

  heart.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsX(0, 0), 0x00u);
}

/*!
 * Test that each step draws its picture of a beat, seen in the row at y 2 and
 * z 2, which tells the radii apart: none at 3, 0x18 at 5, 0x3C at 6, 0x66 at 7.
 */
TEST_P(HeartbeatPictureTest, DrawsThePictureOfTheBeat) {
  PictureCase const& sample{GetParam()};
  Heartbeat heart;
  StepBy(heart, sample.steps);
  Frame frame;

  heart.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsX(2, 2), sample.row);
}

// "ba" to 7 and back, "dum" to 6 and back, then the rest at 3: radius 3 is
// 0x00, 5 is 0x18, 6 is 0x3C and 7 is 0x66.
INSTANTIATE_TEST_SUITE_P(
    Beat, HeartbeatPictureTest,
    ::testing::Values(
        PictureCase{"Rest", 0u, 0x00u}, PictureCase{"BaRises", 1u, 0x18u},
        PictureCase{"BaTop", 2u, 0x66u}, PictureCase{"BaHeld", 3u, 0x66u},
        PictureCase{"BaFalls", 4u, 0x18u}, PictureCase{"BaEnds", 5u, 0x00u},
        PictureCase{"DumRises", 6u, 0x18u}, PictureCase{"DumTop", 7u, 0x3Cu},
        PictureCase{"DumFalls", 8u, 0x18u}, PictureCase{"DumEnds", 9u, 0x00u},
        PictureCase{"Pause10", 10u, 0x00u}, PictureCase{"Pause11", 11u, 0x00u},
        PictureCase{"Pause12", 12u, 0x00u}, PictureCase{"Pause13", 13u, 0x00u},
        PictureCase{"Pause14", 14u, 0x00u}, PictureCase{"Pause15", 15u, 0x00u},
        PictureCase{"Pause16", 16u, 0x00u}, PictureCase{"Pause17", 17u, 0x00u},
        PictureCase{"Pause18", 18u, 0x00u}, PictureCase{"Pause19", 19u, 0x00u},
        PictureCase{"TheLast", 20u, 0x00u}),
    NameOf);

/*!
 * Test that at step 19, the picture before the last, it is not done.
 */
TEST(HeartbeatTest, IsNotDoneBeforeItsLastPicture) {
  Heartbeat heart;

  StepBy(heart, 19u);

  EXPECT_FALSE(heart.IsDone());
}

/*!
 * Test that it is done at step 20, the last picture: 20 steps of 40 ms, 0.8 s,
 * 75 beats a minute.
 */
TEST(HeartbeatTest, IsDoneAtItsLastPicture) {
  Heartbeat heart;

  StepBy(heart, 20u);

  EXPECT_TRUE(heart.IsDone());
}

/*!
 * Test that steps past its end leave it at rest.
 */
TEST(HeartbeatTest, StaysAtItsEnd) {
  Heartbeat heart;
  StepBy(heart, 30u);
  Frame frame;

  heart.Draw(frame);

  EXPECT_TRUE(heart.IsDone());
  EXPECT_EQ(frame.GetVoxelsX(3, 3), 0x18u);
}

/*!
 * Test that a step takes 40 ms where it is made with no time of its own.
 */
TEST(HeartbeatTest, StepsEach40Milliseconds) {
  Heartbeat const effect{};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 40u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST(HeartbeatTest, StepsEachTimeItIsMadeWith) {
  Heartbeat const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube

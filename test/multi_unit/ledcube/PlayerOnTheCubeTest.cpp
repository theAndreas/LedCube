// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*
 * The animations as a sketch plays them, each in a Player on a running cube:
 * the Player refuses, when compiling, a type that breaks the contract of
 * Animation.h, and an update hands the cube a frame.
 */

#include <Utl.h>
#include <gtest/gtest.h>
#include <stdint.h>
#include <utl/status.h>

#include "Arduino.h"
#include "ledcube/LedCube.h"
#include "ledcube/animation/Player.h"
#include "ledcube/effect/SineWave.h"
#include "ledcube/text/ArrivingText.h"
#include "ledcube/text/CirclingText.h"
#include "ledcube/text/CirclingTime.h"
#include "ledcube/text/FlyingText.h"
#include "ledcube/text/ScrollingText.h"
#include "ledcube/text/TimeOfDay.h"
#include "ledcube/text/TurningCharacters.h"
#include "test/support/fixtures/multi_unit/ledcube/PlayerOnTheCubeFixture.h"

namespace ledcube {
namespace {

/*!
 * Test that an effect made by its default constructor, the sine wave, hands
 * the running cube a frame on an update.
 */
TEST_F(PlayerOnTheCubeTest, PlaysASineWave) {
  LedCube<11, 13, 10> cube;
  cube.Begin();
  ASSERT_EQ(cube.Start(), utl::Status::Ok());
  Player<SineWave> player;
  player.Start<SineWave>();

  EXPECT_EQ(player.Update(cube, 400u), utl::Status::Ok());

  EXPECT_TRUE(cube.next_frame_ready());
}

/*!
 * Test that a text that runs across the front face, started with its text
 * and step, hands the running cube a frame on an update.
 */
TEST_F(PlayerOnTheCubeTest, PlaysAScrollingText) {
  LedCube<11, 13, 10> cube;
  cube.Begin();
  ASSERT_EQ(cube.Start(), utl::Status::Ok());
  Player<ScrollingText> player;
  player.Start<ScrollingText>(F("Hi"), 100u);

  EXPECT_EQ(player.Update(cube, 400u), utl::Status::Ok());

  EXPECT_TRUE(cube.next_frame_ready());
}

/*!
 * Test that a text of the sketch's own, a class that holds a ScrollingText
 * and is made by its default constructor, as a Playlist makes it, plays when
 * started by its index: an update hands the running cube a frame.
 */
TEST_F(PlayerOnTheCubeTest, PlaysATextOfItsOwnByIndex) {
  class Greeting {
   public:
    Greeting() : text_{F("Hi"), 100u} {}
    void Step() { text_.Step(); }
    void Draw(Frame& frame) const { text_.Draw(frame); }
    [[nodiscard]] bool IsDone() const { return text_.IsDone(); }
    [[nodiscard]] uint16_t GetMillisecondsPerStep() const {
      return text_.GetMillisecondsPerStep();
    }

   private:
    ScrollingText text_;
  };
  LedCube<11, 13, 10> cube;
  cube.Begin();
  ASSERT_EQ(cube.Start(), utl::Status::Ok());
  Player<Greeting> player;
  ASSERT_EQ(player.StartAt(0u), utl::Status::Ok());

  EXPECT_EQ(player.Update(cube, 400u), utl::Status::Ok());

  EXPECT_TRUE(cube.next_frame_ready());
}

/*!
 * Test that a text that flies through the cube from the back to the front
 * hands the running cube a frame on an update.
 */
TEST_F(PlayerOnTheCubeTest, PlaysAFlyingText) {
  LedCube<11, 13, 10> cube;
  cube.Begin();
  ASSERT_EQ(cube.Start(), utl::Status::Ok());
  Player<FlyingText> player;
  player.Start<FlyingText>(F("Hi"), 50u);

  EXPECT_EQ(player.Update(cube, 400u), utl::Status::Ok());

  EXPECT_TRUE(cube.next_frame_ready());
}

/*!
 * Test that a text that runs round the side faces of the cube hands the
 * running cube a frame on an update.
 */
TEST_F(PlayerOnTheCubeTest, PlaysACirclingText) {
  LedCube<11, 13, 10> cube;
  cube.Begin();
  ASSERT_EQ(cube.Start(), utl::Status::Ok());
  Player<CirclingText> player;
  player.Start<CirclingText>(F("Hi"), 100u);

  EXPECT_EQ(player.Update(cube, 400u), utl::Status::Ok());

  EXPECT_TRUE(cube.next_frame_ready());
}

/*!
 * Test that a time of day that runs round the side faces, started with its
 * time, hands the running cube a frame on an update.
 */
TEST_F(PlayerOnTheCubeTest, PlaysACirclingTime) {
  LedCube<11, 13, 10> cube;
  cube.Begin();
  ASSERT_EQ(cube.Start(), utl::Status::Ok());
  Player<CirclingTime> player;
  player.Start<CirclingTime>(TimeOfDay{9u, 5u}, 100u);

  EXPECT_EQ(player.Update(cube, 400u), utl::Status::Ok());

  EXPECT_TRUE(cube.next_frame_ready());
}

/*!
 * Test that a text whose characters turn in pairs about the cube's upright
 * axis hands the running cube a frame on an update.
 */
TEST_F(PlayerOnTheCubeTest, PlaysTurningCharacters) {
  LedCube<11, 13, 10> cube;
  cube.Begin();
  ASSERT_EQ(cube.Start(), utl::Status::Ok());
  Player<TurningCharacters> player;
  player.Start<TurningCharacters>(F("Hi"), 60u);

  EXPECT_EQ(player.Update(cube, 400u), utl::Status::Ok());

  EXPECT_TRUE(cube.next_frame_ready());
}

/*!
 * Test that a text whose characters come in round the left, fly to the front
 * and flash there hands the running cube a frame on an update.
 */
TEST_F(PlayerOnTheCubeTest, PlaysAnArrivingText) {
  LedCube<11, 13, 10> cube;
  cube.Begin();
  ASSERT_EQ(cube.Start(), utl::Status::Ok());
  Player<ArrivingText> player;
  player.Start<ArrivingText>(F("Hi"), 60u);

  EXPECT_EQ(player.Update(cube, 400u), utl::Status::Ok());

  EXPECT_TRUE(cube.next_frame_ready());
}

}  // namespace
}  // namespace ledcube

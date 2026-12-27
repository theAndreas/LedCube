// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Jellyfish.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that Jellyfish has the members a Player calls, of the types Animation.h
 * names, as the compiler checks.
 */
TEST(JellyfishTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<Jellyfish>::value,
                "Jellyfish is an animation a Player can play");
}

/*!
 * Test that it comes in from below with the top of its bell alone, in the
 * lowest layer.
 */
TEST(JellyfishTest, StartsAtTheBottom) {
  Jellyfish const effect;
  Frame frame;

  effect.Draw(frame);

  EXPECT_EQ(LitLayers(frame), 0x01u);
}

/*!
 * Test that it swims up two layers a pulse of 32 steps: after three, the top of
 * its bell is in layer 6 and its tentacles hang down to layer 0.
 */
TEST(JellyfishTest, SwimsUpTwoLayersAPulse) {
  Jellyfish effect;
  Frame frame;

  StepBy(effect, 96u);
  effect.Draw(frame);

  EXPECT_EQ(LitLayers(frame), 0x7Fu);
}

/*!
 * Test that its bell is as wide as the cube when it is open, and narrows to
 * four voxels, x 2 to 5, half a pulse later, when the rim is two layers higher.
 */
TEST(JellyfishTest, NarrowsItsBellAsItPulses) {
  Jellyfish effect;
  Frame open;
  Frame narrow;

  StepBy(effect, 64u);
  effect.Draw(open);
  StepBy(effect, 16u);
  effect.Draw(narrow);

  EXPECT_EQ(open.GetVoxelsX(4u, 2u), 0x81u);
  EXPECT_EQ(narrow.GetVoxelsX(4u, 4u), 0x24u);
}

/*!
 * Test that its four tentacles hang below the rim, a voxel each in a layer, and
 * trail behind it: half a pulse in, when the rim is narrowest, the end of a
 * tentacle is still further out than its beginning.
 */
TEST(JellyfishTest, TrailsItsTentacles) {
  Jellyfish effect;
  Frame frame;

  StepBy(effect, 80u);
  effect.Draw(frame);

  EXPECT_EQ(CountLitInLayer(frame, 3u), 4u);
  EXPECT_EQ(CountLitInLayer(frame, 0u), 4u);
  EXPECT_EQ(frame.GetVoxel(1u, 1u, 3u), 0u);
  EXPECT_EQ(frame.GetVoxel(1u, 1u, 0u), 1u);
}

/*!
 * Test that it swims out at the top: a step before it is done its last
 * tentacles are seen, and done after 208 steps it leaves the cube dark, where
 * another step changes nothing.
 */
TEST(JellyfishTest, IsDoneDarkAfter208Steps) {
  Jellyfish effect;
  Frame before;
  Frame after;
  after.SetVoxels();

  StepBy(effect, 207u);
  effect.Draw(before);
  bool const done_before{effect.IsDone()};
  StepBy(effect, 1u);
  bool const done{effect.IsDone()};
  StepBy(effect, 1u);
  effect.Draw(after);

  EXPECT_EQ(LitLayers(before), 0x80u);
  EXPECT_FALSE(done_before);
  EXPECT_TRUE(done);
  EXPECT_TRUE(effect.IsDone());
  EXPECT_EQ(CountLit(after), 0u);
}

/*!
 * Test that 5 steps in it draws the same on a frame with every voxel lit as on
 * a dark one.
 */
TEST(JellyfishTest, DarkensWhatTheFrameHeld) {
  Jellyfish effect;
  StepBy(effect, 5u);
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
TEST(JellyfishTest, StepsEach40Milliseconds) {
  Jellyfish const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 40u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST(JellyfishTest, StepsEachTimeItIsMadeWith) {
  Jellyfish const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube

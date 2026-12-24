// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/FillingPlanes.h"

#include <gtest/gtest.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that FillingPlanes has the members a Player calls, of the types
 * Animation.h names, as the compiler checks.
 */
TEST(FillingPlanesTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<FillingPlanes>::kValue,
                "FillingPlanes is an animation a Player can play");
}

/*!
 * Test that it darkens what it finds and starts with no plane lit.
 */
TEST(FillingPlanesTest, StartsDark) {
  FillingPlanes const effect;
  Frame frame;
  frame.SetVoxels();

  effect.Draw(frame);

  EXPECT_EQ(CountLit(frame), 0u);
}

/*!
 * Test that along z it lights the layers from the bottom up and darkens them
 * so.
 *
 * - After 3 steps, layers 0 to 2 are lit.
 * - After 8, the cube is full.
 * - After 11, layers 0 to 2 are dark again.
 */
TEST(FillingPlanesTest, FillsAndEmptiesAlongZFirst) {
  FillingPlanes effect;
  Frame filling;
  Frame full;
  Frame emptying;

  StepBy(effect, 3u);
  effect.Draw(filling);
  StepBy(effect, 5u);
  effect.Draw(full);
  StepBy(effect, 3u);
  effect.Draw(emptying);

  EXPECT_EQ(LitLayers(filling), 0x07u);
  EXPECT_EQ(CountLit(filling), 192u);
  EXPECT_EQ(CountLit(full), 512u);
  EXPECT_EQ(LitLayers(emptying), 0xF8u);
  EXPECT_EQ(CountLit(emptying), 320u);
}

/*!
 * Test that a step into the second axis lights the plane at x 0, and one into
 * the third that at y 0.
 */
TEST(FillingPlanesTest, FillsAlongXThenY) {
  FillingPlanes effect;
  Frame along_x;
  Frame along_y;

  StepBy(effect, 17u);
  effect.Draw(along_x);
  StepBy(effect, 16u);
  effect.Draw(along_y);

  EXPECT_EQ(LitPlanesAlongX(along_x), 0x01u);
  EXPECT_EQ(CountLit(along_x), 64u);
  EXPECT_EQ(along_y.GetVoxelsX(0u, 4u), 0xFFu);
  EXPECT_EQ(CountLit(along_y), 64u);
}

/*!
 * Test that it ends dark.
 */
TEST(FillingPlanesTest, IsDarkAtItsEnd) {
  FillingPlanes effect;
  StepBy(effect, 48u);
  Frame frame;

  effect.Draw(frame);

  EXPECT_EQ(CountLit(frame), 0u);
}

/*!
 * Test that it is done after 48 steps and not a step before, and stays as it
 * is then.
 */
TEST(FillingPlanesTest, IsDoneAfter48Steps) {
  FillingPlanes effect;
  StepBy(effect, 47u);
  bool const done_before{effect.IsDone()};
  Frame end;
  Frame later;

  effect.Step();
  bool const done{effect.IsDone()};
  effect.Draw(end);
  StepBy(effect, 3u);
  effect.Draw(later);

  EXPECT_FALSE(done_before);
  EXPECT_TRUE(done);
  EXPECT_TRUE(effect.IsDone());
  EXPECT_EQ(CountDiffering(end, later), 0u);
}

/*!
 * Test that a step takes 80 ms where it is made with no time of its own.
 */
TEST(FillingPlanesTest, StepsEach80Milliseconds) {
  FillingPlanes const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 80u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST(FillingPlanesTest, StepsEachTimeItIsMadeWith) {
  FillingPlanes const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube

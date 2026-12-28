// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Tunnel.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/TunnelFixture.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that Tunnel has the members a Player calls, of the types Animation.h
 * names, as the compiler checks.
 */
TEST(TunnelTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<Tunnel>::value,
                "Tunnel is an animation a Player can play");
}

/*!
 * Test that a ring is as wide as the cube at the front and four voxels wide at
 * the back.
 */
TEST(TunnelTest, LooksSmallerFurtherBack) {
  static_assert(internal::TunnelReachAt(0u) == 7u, "the whole face");

  EXPECT_EQ(internal::TunnelReachAt(0u), 7u);
  EXPECT_EQ(internal::TunnelReachAt(1u), 6u);
  EXPECT_EQ(internal::TunnelReachAt(7u), 3u);
}

/*!
 * Test that it starts with a ring in every third plane from the front: 24
 * voxels at the front, a ring without its corners, 16 in plane 3 and 12 in
 * plane 6.
 */
TEST(TunnelTest, DrawsARingInEveryThirdPlane) {
  Tunnel const effect;
  Frame frame;

  effect.Draw(frame);

  EXPECT_EQ(LitPlanesAlongX(frame), 0x49u);
  EXPECT_EQ(CountLitAtX(frame, 0u), 24u);
  EXPECT_EQ(CountLitAtX(frame, 3u), 16u);
  EXPECT_EQ(CountLitAtX(frame, 6u), 12u);
  EXPECT_EQ(frame.GetVoxelsY(0u, 0u), 0x7Eu);
  EXPECT_EQ(frame.GetVoxelsY(0u, 3u), 0x81u);
}

/*!
 * Test that a step brings each ring a plane nearer to the front, and a new one
 * at the back.
 */
TEST(TunnelTest, BringsTheRingsNearer) {
  Tunnel effect;
  Frame first;
  Frame second;

  effect.Step();
  effect.Draw(first);
  effect.Step();
  effect.Draw(second);

  EXPECT_EQ(LitPlanesAlongX(first), 0x24u);
  EXPECT_EQ(LitPlanesAlongX(second), 0x92u);
}

/*!
 * Test that the far end sways over the whole back, sideways and up and down,
 * while the front keeps to its ring.
 */
TEST(TunnelTest, SwaysAtItsFarEnd) {
  Tunnel effect;

  Frame const seen{SeenOver(effect, 768u)};

  EXPECT_EQ(CountLitAtX(seen, 0u), 24u);
  EXPECT_NE(seen.GetVoxelsZ(7u, 0u), 0u);
  EXPECT_NE(seen.GetVoxelsZ(7u, 7u), 0u);
  EXPECT_NE(seen.GetVoxelsY(7u, 0u), 0u);
  EXPECT_NE(seen.GetVoxelsY(7u, 7u), 0u);
}

/*!
 * Test that it goes on without a jump where its steps wrap around, after 768:
 * it is as at the start, and a step later as after the first.
 */
TEST(TunnelTest, StartsOverWithoutAJump) {
  Tunnel effect;
  Tunnel wrapped;
  Frame first;
  Frame again;

  effect.Step();
  effect.Draw(first);
  StepBy(wrapped, 769u);
  wrapped.Draw(again);

  EXPECT_EQ(CountDiffering(first, again), 0u);
}

/*!
 * Test that it is not done after 1000 steps: it runs on and on.
 */
TEST(TunnelTest, IsNeverDone) {
  Tunnel effect;

  StepBy(effect, 1000u);

  EXPECT_FALSE(effect.IsDone());
}

/*!
 * Test that 20 steps in it draws the same on a frame with every voxel lit as on
 * a dark one.
 */
TEST(TunnelTest, DarkensWhatTheFrameHeld) {
  Tunnel effect;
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
 * Test that a step takes 80 ms where it is made with no time of its own.
 */
TEST(TunnelTest, StepsEach80Milliseconds) {
  Tunnel const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 80u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST(TunnelTest, StepsEachTimeItIsMadeWith) {
  Tunnel const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube

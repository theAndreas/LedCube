// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/MengerSponge.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include <array>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/MengerSpongeFixture.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that MengerSponge has the members a Player calls, of the types
 * Animation.h names, as the compiler checks.
 */
TEST_F(MengerSpongeTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<MengerSponge>::value,
                "MengerSponge is an animation a Player can play");
}

/*!
 * Test that it cuts its tunnels one after another, each within 8 steps: of the
 * cube's 512 voxels, the three through its middle take 32, 24 and 24, and the
 * three of the next level, of 4 tunnels each, as many.
 */
TEST_F(MengerSpongeTest, CutsItsTunnels) {
  EXPECT_EQ(CountLit(SeenAfter<MengerSponge>(0u)), 512u);
  EXPECT_EQ(CountLit(SeenAfter<MengerSponge>(1u)), 508u);
  EXPECT_EQ(CountLit(SeenAfter<MengerSponge>(8u)), 480u);
  EXPECT_EQ(CountLit(SeenAfter<MengerSponge>(16u)), 456u);
  EXPECT_EQ(CountLit(SeenAfter<MengerSponge>(24u)), 432u);
  EXPECT_EQ(CountLit(SeenAfter<MengerSponge>(32u)), 400u);
  EXPECT_EQ(CountLit(SeenAfter<MengerSponge>(40u)), 376u);
  EXPECT_EQ(CountLit(SeenAfter<MengerSponge>(48u)), 352u);
}

/*!
 * Test that the first tunnel is cut along x from x 0 on, the second along y and
 * the third along z: after 3 steps of each, 3 voxels of it are dark.
 */
TEST_F(MengerSpongeTest, CutsAlongOneAxisAfterAnother) {
  EXPECT_EQ(SeenAfter<MengerSponge>(3u).GetVoxelsX(3u, 4u), 0xF8u);
  EXPECT_EQ(SeenAfter<MengerSponge>(11u).GetVoxelsY(3u, 4u), 0xE0u);
  EXPECT_EQ(SeenAfter<MengerSponge>(19u).GetVoxelsZ(3u, 4u), 0xE0u);
  EXPECT_EQ(SeenAfter<MengerSponge>(27u).GetVoxelsX(1u, 6u), 0xF8u);
}

/*!
 * Test that the sponge has the tunnels of both levels through each face: a
 * hole of 2 x 2 voxels in the middle, and one voxel in the middle of each
 * corner of 3 x 3.
 */
TEST_F(MengerSpongeTest, IsTheSameFromEachSide) {
  Frame const sponge{SeenAfter<MengerSponge>(48u)};
  std::array<uint8_t, 8u> const face{0xFFu, 0xBDu, 0xFFu, 0xE7u,
                                     0xE7u, 0xFFu, 0xBDu, 0xFFu};

  for (uint8_t i{0u}; i < 8u; i++) {
    EXPECT_EQ(sponge.GetVoxelsX(i, 0u), face[i]) << "row " << int{i};
    EXPECT_EQ(sponge.GetVoxelsX(0u, i), face[i]) << "row " << int{i};
    EXPECT_EQ(sponge.GetVoxelsY(0u, i), face[i]) << "row " << int{i};
  }
}

/*!
 * Test that it turns inside out 24 steps after the last cut: what was dark is
 * lit, and nothing else.
 */
TEST_F(MengerSpongeTest, TurnsInsideOut) {
  Frame const sponge{SeenAfter<MengerSponge>(71u)};
  Frame const tunnels{SeenAfter<MengerSponge>(72u)};

  EXPECT_EQ(CountLit(sponge), 352u);
  EXPECT_EQ(CountLit(tunnels), 160u);
  EXPECT_EQ(CountDiffering(sponge, tunnels), 512u);
}

/*!
 * Test that the tunnels draw back from step 96 on, the last first, until the
 * cube is dark at step 144, and that it fills from the ground then, a layer a
 * step, and stays whole until it starts anew after 160.
 */
TEST_F(MengerSpongeTest, DrawsBackAndFillsAgain) {
  EXPECT_EQ(CountLit(SeenAfter<MengerSponge>(96u)), 160u);
  EXPECT_EQ(CountLit(SeenAfter<MengerSponge>(120u)), 80u);
  EXPECT_EQ(CountLit(SeenAfter<MengerSponge>(144u)), 0u);
  EXPECT_EQ(LitLayers(SeenAfter<MengerSponge>(147u)), 0x07u);
  EXPECT_EQ(CountLit(SeenAfter<MengerSponge>(147u)), 192u);
  EXPECT_EQ(CountLit(SeenAfter<MengerSponge>(152u)), 512u);
  EXPECT_EQ(CountLit(SeenAfter<MengerSponge>(159u)), 512u);
  EXPECT_EQ(CountLit(SeenAfter<MengerSponge>(161u)), 508u);
}

/*!
 * Test that it is not done after 1000 steps: it runs on and on.
 */
TEST_F(MengerSpongeTest, IsNeverDone) {
  MengerSponge effect;

  StepBy(effect, 1000u);

  EXPECT_FALSE(effect.IsDone());
}

/*!
 * Test that 60 steps in it draws the same on a frame with every voxel lit as on
 * a dark one.
 */
TEST_F(MengerSpongeTest, DarkensWhatTheFrameHeld) {
  MengerSponge effect;
  StepBy(effect, 60u);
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
TEST_F(MengerSpongeTest, StepsEach80Milliseconds) {
  MengerSponge const effect;

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 80u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST_F(MengerSpongeTest, StepsEachTimeItIsMadeWith) {
  MengerSponge const effect{25u};

  EXPECT_EQ(effect.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube

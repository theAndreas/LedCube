// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/WiringCheck.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "test/support/fixtures/unit/ledcube/effect/WiringCheckFixture.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {
namespace {

/*!
 * Test that WiringCheck has the members a Player calls, of the types
 * Animation.h names, as the compiler checks.
 */
TEST(WiringCheckTest, MeetsTheContractOfAnAnimation) {
  static_assert(internal::IsAnimation<WiringCheck>::kValue,
                "WiringCheck is an animation a Player can play");
}

/*!
 * Test that it darkens what it finds and starts with the plane at x 0 alone.
 */
TEST(WiringCheckTest, StartsWithThePlaneAtX0) {
  WiringCheck const check;
  Frame frame;
  frame.SetVoxels();

  check.Draw(frame);

  EXPECT_EQ(CountLitAtX(frame, 0u), 64u);
  EXPECT_EQ(CountLit(frame), 64u);
}

/*!
 * Test that a plane is lit for 5 steps: the first still after 4, and the next
 * along x after 5.
 */
TEST(WiringCheckTest, HoldsAPlaneFor5Steps) {
  Frame const held{CheckAfter(4u)};
  Frame const next{CheckAfter(5u)};

  EXPECT_EQ(CountLitAtX(held, 0u), 64u);
  EXPECT_EQ(CountLit(held), 64u);
  EXPECT_EQ(CountLitAtX(next, 1u), 64u);
  EXPECT_EQ(CountLit(next), 64u);
}

/*!
 * Test that the planes across y follow the 8 across x, and those across z, the
 * layers, those across y.
 *
 * - After 35 steps, the plane at x 7 is lit, the last across x.
 * - After 40, that at y 0, and after 75, that at y 7.
 * - After 80, the bottom layer, and after 115, the top one.
 */
TEST(WiringCheckTest, LightsThePlanesAcrossEachAxisInTurn) {
  Frame const last_x{CheckAfter(35u)};
  Frame const first_y{CheckAfter(40u)};
  Frame const last_y{CheckAfter(75u)};
  Frame const bottom{CheckAfter(80u)};
  Frame const top{CheckAfter(115u)};

  EXPECT_EQ(CountLitAtX(last_x, 7u), 64u);
  EXPECT_EQ(CountLit(last_x), 64u);
  EXPECT_EQ(CountLitAtY(first_y, 0u), 64u);
  EXPECT_EQ(CountLit(first_y), 64u);
  EXPECT_EQ(CountLitAtY(last_y, 7u), 64u);
  EXPECT_EQ(CountLit(last_y), 64u);
  EXPECT_EQ(CountLitInLayer(bottom, 0u), 64u);
  EXPECT_EQ(CountLit(bottom), 64u);
  EXPECT_EQ(CountLitInLayer(top, 7u), 64u);
  EXPECT_EQ(CountLit(top), 64u);
}

/*!
 * Test that the columns follow the planes, 2 steps each, along x first and
 * then along y.
 *
 * - After 120 and 121 steps, the column at x 0 and y 0 is lit.
 * - After 122, that at x 1; after 136, that at x 0 and y 1.
 * - After 247, the last step of the columns, that at x 7 and y 7.
 */
TEST(WiringCheckTest, LightsEachColumnAfterThePlanes) {
  Frame const first{CheckAfter(120u)};
  Frame const held{CheckAfter(121u)};
  Frame const second{CheckAfter(122u)};
  Frame const next_row{CheckAfter(136u)};
  Frame const last{CheckAfter(247u)};

  EXPECT_EQ(first.GetVoxelsZ(0u, 0u), 0xFFu);
  EXPECT_EQ(CountLit(first), 8u);
  EXPECT_EQ(CountDiffering(first, held), 0u);
  EXPECT_EQ(second.GetVoxelsZ(1u, 0u), 0xFFu);
  EXPECT_EQ(CountLit(second), 8u);
  EXPECT_EQ(next_row.GetVoxelsZ(0u, 1u), 0xFFu);
  EXPECT_EQ(CountLit(next_row), 8u);
  EXPECT_EQ(last.GetVoxelsZ(7u, 7u), 0xFFu);
  EXPECT_EQ(CountLit(last), 8u);
}

/*!
 * Test that a single voxel runs through the cube after the columns, a step
 * each: along x first, then along y, then along z.
 */
TEST(WiringCheckTest, RunsAVoxelThroughTheCubeAfterTheColumns) {
  Frame const first{CheckAfter(248u)};
  Frame const second{CheckAfter(249u)};
  Frame const next_row{CheckAfter(256u)};
  Frame const next_layer{CheckAfter(312u)};
  Frame const last{CheckAfter(759u)};

  EXPECT_EQ(first.GetVoxel(0u, 0u, 0u), 1u);
  EXPECT_EQ(second.GetVoxel(1u, 0u, 0u), 1u);
  EXPECT_EQ(next_row.GetVoxel(0u, 1u, 0u), 1u);
  EXPECT_EQ(next_layer.GetVoxel(0u, 0u, 1u), 1u);
  EXPECT_EQ(last.GetVoxel(7u, 7u, 7u), 1u);
}

/*!
 * Test that the voxel that runs through the cube comes to each of the 512
 * once, alone each time, so that no LED is left unchecked.
 */
TEST(WiringCheckTest, LightsEachVoxelOnceAlone) {
  WiringCheck check;
  StepBy(check, 248u);

  uint16_t const lit_alone{CountNewVoxelsLitAlone(check, 512u)};

  EXPECT_EQ(lit_alone, 512u);
}

/*!
 * Test that it ends with the x axis, drawn out of the voxel at 0, 0, 0, a
 * voxel more each 5 steps.
 *
 * - After 760 and 764 steps, the voxel at 0, 0, 0 is lit alone.
 * - After 765, the one at x 1 beside it.
 * - After 795, the whole row.
 */
TEST(WiringCheckTest, DrawsTheXAxisOutOfTheOrigin) {
  Frame const origin{CheckAfter(760u)};
  Frame const held{CheckAfter(764u)};
  Frame const two{CheckAfter(765u)};
  Frame const whole{CheckAfter(795u)};

  EXPECT_EQ(origin.GetVoxelsX(0u, 0u), 0x01u);
  EXPECT_EQ(CountLit(origin), 1u);
  EXPECT_EQ(CountDiffering(origin, held), 0u);
  EXPECT_EQ(two.GetVoxelsX(0u, 0u), 0x03u);
  EXPECT_EQ(CountLit(two), 2u);
  EXPECT_EQ(whole.GetVoxelsX(0u, 0u), 0xFFu);
  EXPECT_EQ(CountLit(whole), 8u);
}

/*!
 * Test that it is done after 800 steps and not a step before, and that the x
 * axis stays lit from then on, whatever steps follow.
 */
TEST(WiringCheckTest, IsDoneAfter800StepsWithTheXAxisLit) {
  WiringCheck check;
  StepBy(check, 799u);
  bool const done_before{check.IsDone()};
  Frame end;
  Frame later;

  check.Step();
  bool const done{check.IsDone()};
  check.Draw(end);
  StepBy(check, 10u);
  check.Draw(later);

  EXPECT_FALSE(done_before);
  EXPECT_TRUE(done);
  EXPECT_TRUE(check.IsDone());
  EXPECT_EQ(end.GetVoxelsX(0u, 0u), 0xFFu);
  EXPECT_EQ(CountLit(end), 8u);
  EXPECT_EQ(CountDiffering(end, later), 0u);
}

/*!
 * Test that a step takes 100 ms where it is made with no time of its own.
 */
TEST(WiringCheckTest, StepsEach100Milliseconds) {
  WiringCheck const check;

  EXPECT_EQ(check.GetMillisecondsPerStep(), 100u);
}

/*!
 * Test that a step takes the time it is made with.
 */
TEST(WiringCheckTest, StepsEachTimeItIsMadeWith) {
  WiringCheck const check{25u};

  EXPECT_EQ(check.GetMillisecondsPerStep(), 25u);
}

}  // namespace
}  // namespace ledcube

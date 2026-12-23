// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "extras/control/view/projection.h"

#include <gtest/gtest.h>

#include <vector>

#include "test/support/fixtures/unit/control/view/projection_fixture.h"

namespace control {
namespace {

/*!
 * Test that the cube is seen as its 512 voxels.
 */
TEST(ProjectionTest, ProjectsEachVoxel) {
  EXPECT_EQ(ProjectVoxels(kFirstView, kSquare).size(), 512u);
}

/*!
 * Test that seen straight from the front, the left and the right column of
 * the front lie as far from the middle of the viewport, on either side.
 */
TEST(ProjectionTest, CentresTheCubeInTheViewport) {
  std::vector<ProjectedVoxel> const voxels{
      ProjectVoxels({0.0F, 0.0F}, kSquare)};

  ProjectedVoxel const& left{VoxelAt(voxels, 0, 0, 0)};
  ProjectedVoxel const& right{VoxelAt(voxels, 0, 7, 0)};

  EXPECT_LT(left.x, 200.0F);
  EXPECT_FLOAT_EQ(left.x + right.x, 400.0F);
  EXPECT_FLOAT_EQ(left.y, right.y);
}

/*!
 * Test that the top layer is drawn above the bottom one.
 */
TEST(ProjectionTest, ShowsTheTopAbove) {
  std::vector<ProjectedVoxel> const voxels{
      ProjectVoxels({0.0F, 0.0F}, kSquare)};

  EXPECT_LT(VoxelAt(voxels, 0, 0, 7).y, VoxelAt(voxels, 0, 0, 0).y);
}

/*!
 * Test that seen from the front, the front, x = 0, is nearer than the back,
 * and so drawn larger.
 */
TEST(ProjectionTest, ShowsTheFrontNearerThanTheBack) {
  std::vector<ProjectedVoxel> const voxels{
      ProjectVoxels({0.0F, 0.0F}, kSquare)};

  ProjectedVoxel const& front{VoxelAt(voxels, 0, 0, 0)};
  ProjectedVoxel const& back{VoxelAt(voxels, 7, 0, 0)};

  EXPECT_LT(front.distance, back.distance);
  EXPECT_GT(front.radius, back.radius);
}

/*!
 * Test that half a turn shows the back of the cube nearer than its front.
 */
TEST(ProjectionTest, ShowsTheBackAfterHalfATurn) {
  std::vector<ProjectedVoxel> const voxels{
      ProjectVoxels({kHalfTurn, 0.0F}, kSquare)};

  EXPECT_LT(VoxelAt(voxels, 7, 0, 0).distance,
            VoxelAt(voxels, 0, 0, 0).distance);
}

/*!
 * Test that seen from above, the top layer is nearer than the bottom one.
 */
TEST(ProjectionTest, ShowsTheTopNearerFromAbove) {
  std::vector<ProjectedVoxel> const voxels{
      ProjectVoxels({0.0F, kQuarterTurn}, kSquare)};

  EXPECT_LT(VoxelAt(voxels, 0, 0, 7).distance,
            VoxelAt(voxels, 0, 0, 0).distance);
}

/*!
 * Test that the voxels run from the farthest to the nearest, so that a nearer
 * one is drawn over those behind it.
 */
TEST(ProjectionTest, GivesTheFarthestVoxelFirst) {
  EXPECT_TRUE(RunFromTheBack(ProjectVoxels(kFirstView, kSquare)));
}

/*!
 * Test that a viewport wider than high scales the cube by its height, as by
 * the shorter side.
 */
TEST(ProjectionTest, ScalesTheCubeByTheShorterSide) {
  ProjectedVoxel const square{
      VoxelAt(ProjectVoxels({0.0F, 0.0F}, kSquare), 0, 0, 0)};
  ProjectedVoxel const wide{
      VoxelAt(ProjectVoxels({0.0F, 0.0F}, {800, 400}), 0, 0, 0)};

  EXPECT_FLOAT_EQ(wide.radius, square.radius);
  EXPECT_FLOAT_EQ(wide.x, square.x + 200.0F);
}

/*!
 * Test that a drag to the right turns the cube by its yaw, and one down by
 * its pitch.
 */
TEST(ProjectionTest, TurnsTheViewByADrag) {
  ViewAngles const turned{Turn({0.0F, 0.0F}, {100, 50})};

  EXPECT_GT(turned.yaw, 0.0F);
  EXPECT_GT(turned.pitch, 0.0F);
}

/*!
 * Test that a long drag down stops the pitch at a quarter turn, and one up
 * at a quarter turn the other way.
 */
TEST(ProjectionTest, HoldsThePitchWithinAQuarterTurn) {
  EXPECT_FLOAT_EQ(Turn({0.0F, 0.0F}, {0, 100000}).pitch, kQuarterTurn);
  EXPECT_FLOAT_EQ(Turn({0.0F, 0.0F}, {0, -100000}).pitch, -kQuarterTurn);
}

}  // namespace
}  // namespace control

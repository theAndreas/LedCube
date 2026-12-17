// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "sim/render.h"

#include <gtest/gtest.h>

#include <string>

#include "ledcube/Frame.h"

namespace ledcube::sim {
namespace {

/*!
 * Test that a dark frame shows the layout alone: the names of the layers
 * above them, and two spaces between two layers.
 */
TEST(RenderTest, ShowsADarkCubeAsEightLayersSideBySide) {
  Frame const frame{};

  std::string const text{RenderLayers(frame)};

  EXPECT_EQ(text,
            "z0        z1        z2        z3        z4        z5        z6  "
            "      z7      \n"
            "........  ........  ........  ........  ........  ........  "
            "........  ........\n"
            "........  ........  ........  ........  ........  ........  "
            "........  ........\n"
            "........  ........  ........  ........  ........  ........  "
            "........  ........\n"
            "........  ........  ........  ........  ........  ........  "
            "........  ........\n"
            "........  ........  ........  ........  ........  ........  "
            "........  ........\n"
            "........  ........  ........  ........  ........  ........  "
            "........  ........\n"
            "........  ........  ........  ........  ........  ........  "
            "........  ........\n"
            "........  ........  ........  ........  ........  ........  "
            "........  ........\n");
}

/*!
 * Test that two opposite corners and a voxel whose x, y and z all differ,
 * so that a swap of two axes shows, lie where a layer seen from above, its
 * front at the bottom, shows them.
 */
TEST(RenderTest, ShowsALayerFromAboveWithTheFrontAtTheBottom) {
  Frame frame{};
  frame.SetVoxelFast(0, 0, 0);
  frame.SetVoxelFast(7, 7, 7);
  frame.SetVoxelFast(2, 5, 3);

  std::string const text{RenderLayers(frame)};

  EXPECT_EQ(text,
            "z0        z1        z2        z3        z4        z5        z6  "
            "      z7      \n"
            "........  ........  ........  ........  ........  ........  "
            "........  .......#\n"
            "........  ........  ........  ........  ........  ........  "
            "........  ........\n"
            "........  ........  ........  ........  ........  ........  "
            "........  ........\n"
            "........  ........  ........  ........  ........  ........  "
            "........  ........\n"
            "........  ........  ........  ........  ........  ........  "
            "........  ........\n"
            "........  ........  ........  .....#..  ........  ........  "
            "........  ........\n"
            "........  ........  ........  ........  ........  ........  "
            "........  ........\n"
            "#.......  ........  ........  ........  ........  ........  "
            "........  ........\n");
}

/*!
 * Test that the bottom left corner of the front, and a voxel behind its top
 * right corner, which the front shows as its own, lie where a front with the
 * top layer at the top shows them.
 */
TEST(RenderTest, ShowsTheFrontWithTheTopLayerAtTheTop) {
  Frame frame{};
  frame.SetVoxelFast(0, 0, 0);
  frame.SetVoxelFast(5, 7, 7);

  std::string const text{RenderFront(frame)};

  EXPECT_EQ(text,
            "front\n"
            ".......#\n"
            "........\n"
            "........\n"
            "........\n"
            "........\n"
            "........\n"
            "........\n"
            "#.......\n");
}

/*!
 * Test that a voxel deep in the cube, at x 6, shows on the front at its y
 * and z.
 */
TEST(RenderTest, ShowsAVoxelAtTheFrontWhereverItLiesBehindIt) {
  Frame frame{};
  frame.SetVoxelFast(6, 3, 4);

  std::string const text{RenderFront(frame)};

  EXPECT_EQ(text,
            "front\n"
            "........\n"
            "........\n"
            "........\n"
            "...#....\n"
            "........\n"
            "........\n"
            "........\n"
            "........\n");
}

}  // namespace
}  // namespace ledcube::sim

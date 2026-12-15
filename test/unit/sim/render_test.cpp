// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "sim/render.h"

#include <gtest/gtest.h>

#include <string>

#include "ledcube/Frame.h"

namespace ledcube::sim {
namespace {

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

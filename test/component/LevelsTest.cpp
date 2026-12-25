// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// A sketch that lights voxels at levels, by a cube given BamTimer<1> or, with
// OE at a pin, OeBamTimer: docs/display.md's "Levels".

#include <gtest/gtest.h>
#include <stddef.h>
#include <stdint.h>
#include <utl/status.h>

#include <vector>

#include "ledcube/Frame.h"
#include "ledcube/LedCube.h"
#include "ledcube/animation/Player.h"
#include "ledcube/picture/Pen.h"
#include "ledcube/picture/Picture.h"
#include "ledcube/picture/level.h"
#include "test/support/chain.h"
#include "test/support/fixtures/component/LevelsFixture.h"

namespace ledcube {
namespace {

/*!
 * Test that a voxel at level 8, code 10, is lit in planes 3 and 1 of its
 * layer, which the interrupts of compare match B show in turn, and dark in
 * planes 2 and 0.
 */
TEST_F(LevelsTest, LightsAVoxelInThePlanesOfItsLevel) {
  LevelsCube cube;
  StartLevels(cube);
  Show(cube, [](Picture& picture) { picture.SetVoxel(0u, 0u, 0u, Pen{8u}); });
  RunToLayer0(cube);
  size_t const before{Latched().size()};

  RunLayer(cube);

  // The zeros that darken the layer before, then planes 3 to 0.
  EXPECT_EQ(FirstVoxelLitFrom(before),
            (std::vector<bool>{false, true, false, true, false}));
}

/*!
 * Test that what a drawing of one bit lights the cube shows at the full level,
 * as docs/display.md promises a sketch that draws on a Frame.
 */
TEST_F(LevelsTest, ShowsADrawingOfOneBitAtTheFullLevel) {
  LevelsCube cube;
  StartLevels(cube);

  Show(cube, [](Frame& frame) { frame.SetVoxel(2u, 3u, 4u); });

  EXPECT_EQ(LevelOfNext(cube, 2u, 3u, 4u), kMaxLevel);
  EXPECT_EQ(LevelOfNext(cube, 3u, 3u, 4u), 0u);
}

/*!
 * Test that a Player plays an animation of one bit on the cube at the full
 * level, as it plays it on a cube of frames.
 */
TEST_F(LevelsTest, PlaysAnAnimationOfOneBitAtTheFullLevel) {
  LevelsCube cube;
  StartLevels(cube);
  Player<Origin> player{};
  player.Start<Origin>();

  EXPECT_EQ(player.Update(cube, 0u), utl::Status::Ok());
  RunUntilShown(cube);

  EXPECT_EQ(LevelOfNext(cube, 0u, 0u, 0u), kMaxLevel);
}

/*!
 * Test that a Player plays an animation that draws at levels on the cube by
 * its Draw() of a picture, at its level.
 */
TEST_F(LevelsTest, PlaysAnAnimationOfLevelsAtItsLevels) {
  LevelsCube cube;
  StartLevels(cube);
  Player<Glow, Origin> player{};
  player.Start<Glow>();

  EXPECT_EQ(player.Update(cube, 0u), utl::Status::Ok());
  RunUntilShown(cube);

  EXPECT_EQ(LevelOfNext(cube, 0u, 0u, 0u), Glow::kLevel);
  EXPECT_EQ(LevelOfNext(cube, 1u, 0u, 0u), 0u);
}

/*!
 * Test that at level 0 no latch lights a voxel, over two refreshes.
 */
TEST_F(LevelsTest, ShowsNothingAtLevel0) {
  LevelsCube cube;
  StartLevels(cube);
  Show(cube, [](Frame& frame) { frame.SetVoxels(); });
  ASSERT_EQ(cube.SetBrightness(0u), utl::Status::Ok());
  size_t const before{Latched().size()};

  RunLayers(cube, kLayers * 2u);

  std::vector<bool> const lit{FirstVoxelLitFrom(before)};
  EXPECT_FALSE(lit.empty());
  EXPECT_EQ(lit, std::vector<bool>(lit.size(), false));
}

/*!
 * Test that with OE at a pin a voxel at level 8, code 10, is lit at the
 * darkest brightness as well: each plane by a pulse of its own, from plane 0
 * up, each latched and then darkened by a latch of the zeros, the voxel lit in
 * planes 1 and 3.
 */
TEST_F(LevelsTest, PulsesTheVoxelInThePlanesOfItsLevelAtTheDarkestWithOe) {
  OeLevelsCube cube;
  StartLevels(cube);
  Show(cube, [](Picture& picture) { picture.SetVoxel(0u, 0u, 0u, Pen{8u}); });
  ASSERT_EQ(cube.SetBrightness(1u), utl::Status::Ok());
  RunToLayer0(cube);
  size_t const before{Latched().size()};

  RunLayer(cube);

  // The zeros that darken the layer before, then planes 0 to 3, each with the
  // zeros that end its pulse.
  EXPECT_EQ(FirstVoxelLitFrom(before),
            (std::vector<bool>{false, false, false, true, false, false, false,
                               true, false}));
}

/*!
 * Test that with OE at a pin, at level 0, no latch lights a voxel, over two
 * refreshes.
 */
TEST_F(LevelsTest, ShowsNothingAtLevel0WithOe) {
  OeLevelsCube cube;
  StartLevels(cube);
  Show(cube, [](Frame& frame) { frame.SetVoxels(); });
  ASSERT_EQ(cube.SetBrightness(0u), utl::Status::Ok());
  size_t const before{Latched().size()};

  RunLayers(cube, kLayers * 2u);

  std::vector<bool> const lit{FirstVoxelLitFrom(before)};
  EXPECT_FALSE(lit.empty());
  EXPECT_EQ(lit, std::vector<bool>(lit.size(), false));
}

/*!
 * Test that examples/Levels, its loop() at its first step, shows the layer at
 * the top of its trail at the full level and the three below it fading, the
 * last from layer 0 round to layer 7, and the rest dark.
 */
TEST_F(LevelsTest, ShowsTheTrailOfTheExampleFadingBelowItsTop) {
  LevelsCube cube;
  StartLevels(cube);
  TrailSketch sketch{};

  sketch.Loop(cube, 120u);
  RunUntilShown(cube);

  EXPECT_EQ(LevelsAlongZOfNext(cube, 3u, 4u),
            (std::vector<uint8_t>{kMaxLevel, 0u, 0u, 0u, 0u, 1u, 3u, 6u}));
}

}  // namespace
}  // namespace ledcube

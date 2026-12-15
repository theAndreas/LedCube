// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// A sketch that draws shapes and moves them on the cube: the README's
// "Shapes", "Transformations" and "Integer math", and the turning circles of
// examples/Demo.

#include <gtest/gtest.h>
#include <stdint.h>
#include <utl/status.h>

#include "ledcube/Frame.h"
#include "ledcube/graphics/draw.h"
#include "ledcube/graphics/transform.h"
#include "ledcube/math/sine.h"
#include "test/support/board.h"
#include "test/support/fixtures/component/DrawingFixture.h"
#include "test/support/frames.h"

namespace ledcube {
namespace {

/*
 * Tests the README's wireframe of the cube, a box from corner to corner with
 * its edges alone:
 * - The cube shows the corners and the voxels along the twelve edges, 80 in
 *   all.
 * - The middle of a face and of the cube stay dark.
 */
TEST_F(DrawingTest, ShowsAWireframeOfTheCube) {
  Board board;
  Start(board);

  Frame const seen{Show(board, [](Frame& frame) {
    EXPECT_EQ(DrawBox(frame, Voxel{0, 0, 0}, Voxel{7, 7, 7}, BoxStyle::kEdges),
              utl::Status::Ok());
  })};

  EXPECT_EQ(seen.GetVoxelFast(0, 0, 0), 1u);
  EXPECT_EQ(seen.GetVoxelFast(7, 7, 7), 1u);
  EXPECT_EQ(seen.GetVoxelFast(3, 0, 0), 1u);
  EXPECT_EQ(seen.GetVoxelFast(3, 3, 0), 0u);
  EXPECT_EQ(seen.GetVoxelFast(3, 3, 3), 0u);
  EXPECT_EQ(CountLit(seen), 80u);
}

/*
 * Tests the README's sphere of radius 5 half voxels against its "Integer
 * math":
 * - The cube shows the 56 voxels whose squared distance to the center is at
 *   most 25, the eight about the center among them.
 * - Those are the voxels a sketch finds by SquaredDistanceToCenter().
 */
TEST_F(DrawingTest, ShowsASphereOfTheVoxelsWithinItsSquaredDistance) {
  Board board;
  Start(board);

  Frame const seen{Show(board, [](Frame& frame) {
    EXPECT_EQ(DrawSphere(frame, 5u, SphereStyle::kFilled), utl::Status::Ok());
  })};

  EXPECT_EQ(CountLit(seen), 56u);
  EXPECT_EQ(seen.GetVoxelFast(3, 3, 3), 1u);
  EXPECT_EQ(seen.GetVoxelFast(0, 0, 0), 0u);
  EXPECT_EQ(CountDiffering(seen, SphereBySquaredDistance(25u)), 0u);
}

/*
 * Tests the README's "Integer math" for a sine, a height of 0 to 7 from
 * Sine() over a turn along x, at x the height of x eighths of a turn:
 * - The cube shows the heights 3, 6, 7, 6, 3, 1, 0 and 1 at x 0 to 7, a
 *   voxel each.
 */
TEST_F(DrawingTest, ShowsASineAtTheHeightsOfItsIntegerMath) {
  Board board;
  Start(board);

  Frame const seen{Show(board, [](Frame& frame) {
    for (uint8_t x{0u}; x < kLedsPerSide; x++) {
      uint8_t const phase{static_cast<uint8_t>(x * 32u)};
      uint8_t const height{static_cast<uint8_t>((Sine(phase) + 127) / 32)};
      frame.SetVoxelFast(x, 0u, height);
    }
  })};

  EXPECT_EQ(seen.GetVoxelFast(0, 0, 3), 1u);
  EXPECT_EQ(seen.GetVoxelFast(1, 0, 6), 1u);
  EXPECT_EQ(seen.GetVoxelFast(2, 0, 7), 1u);
  EXPECT_EQ(seen.GetVoxelFast(3, 0, 6), 1u);
  EXPECT_EQ(seen.GetVoxelFast(4, 0, 3), 1u);
  EXPECT_EQ(seen.GetVoxelFast(5, 0, 1), 1u);
  EXPECT_EQ(seen.GetVoxelFast(6, 0, 0), 1u);
  EXPECT_EQ(seen.GetVoxelFast(7, 0, 1), 1u);
  EXPECT_EQ(CountLit(seen), 8u);
}

// Tests the README's line from (0, 7, 0) to (7, 0, 7), a diagonal through the
// cube: one voxel in each layer, each a step along x and back along y.
TEST_F(DrawingTest, ShowsALineThroughTheCube) {
  Board board;
  Start(board);

  Frame const seen{Show(board, [](Frame& frame) {
    EXPECT_EQ(DrawLine(frame, Voxel{0, 7, 0}, Voxel{7, 0, 7}),
              utl::Status::Ok());
  })};

  EXPECT_EQ(seen.GetVoxelFast(0, 7, 0), 1u);
  EXPECT_EQ(seen.GetVoxelFast(1, 6, 1), 1u);
  EXPECT_EQ(seen.GetVoxelFast(2, 5, 2), 1u);
  EXPECT_EQ(seen.GetVoxelFast(3, 4, 3), 1u);
  EXPECT_EQ(seen.GetVoxelFast(4, 3, 4), 1u);
  EXPECT_EQ(seen.GetVoxelFast(5, 2, 5), 1u);
  EXPECT_EQ(seen.GetVoxelFast(6, 1, 6), 1u);
  EXPECT_EQ(seen.GetVoxelFast(7, 0, 7), 1u);
  EXPECT_EQ(CountLit(seen), 8u);
}

// Tests the README's ring of radius 7 half voxels in the bottom layer: 16
// voxels there alone, round a middle of 2 by 2 voxels left dark.
TEST_F(DrawingTest, ShowsARingInTheBottomLayer) {
  Board board;
  Start(board);

  Frame const seen{Show(board, [](Frame& frame) {
    EXPECT_EQ(DrawCircle(frame, Plane{Axis::kZ, 0}, 7u, CircleStyle::kRing),
              utl::Status::Ok());
  })};

  EXPECT_EQ(LitLayers(seen), 0x01u);
  EXPECT_EQ(CountLit(seen), 16u);
  EXPECT_EQ(seen.GetVoxelFast(3, 3, 0), 0u);
  EXPECT_EQ(seen.GetVoxelFast(4, 4, 0), 0u);
}

/*
 * Tests the README's transformation: after a frame of the top layer, the next
 * shifts it upward with rotate set, and the cube shows the bottom layer whole
 * and nothing above it.
 */
TEST_F(DrawingTest, TurnsTheTopLayerInAtTheBottom) {
  Board board;
  Start(board);
  Show(board, [](Frame& frame) {
    EXPECT_EQ(frame.SetPlane(Plane{Axis::kZ, 7}), utl::Status::Ok());
  });

  Frame const seen{Show(board, [](Frame& frame) { ShiftUpward(frame, true); })};

  EXPECT_EQ(LitLayers(seen), 0x01u);
  EXPECT_EQ(CountLit(seen), 64u);
}

/*
 * Tests the turn examples/Demo gives its frame, counterclockwise about z, on
 * the corner (0, 0, 0) of the outer circle: one turn moves it up its first
 * edge to y 1.
 */
TEST_F(DrawingTest, TurnsACornerCounterclockwiseAsTheDemoDoes) {
  Board board;
  Start(board);
  Show(board, [](Frame& frame) { frame.SetVoxelFast(0, 0, 0); });

  Frame const seen{ShowTurned(board, 1u)};

  EXPECT_EQ(seen.GetVoxelFast(0, 1, 0), 1u);
  EXPECT_EQ(CountLit(seen), 1u);
}

// Tests the turn of examples/Demo 28 times, as many as the outer circle has
// voxels: the corner (0, 0, 0) is back where it started.
TEST_F(DrawingTest, TurnsTheOuterCircleRoundIn28Turns) {
  Board board;
  Start(board);
  Show(board, [](Frame& frame) { frame.SetVoxelFast(0, 0, 0); });

  Frame const seen{ShowTurned(board, 28u)};

  EXPECT_EQ(seen.GetVoxelFast(0, 0, 0), 1u);
  EXPECT_EQ(CountLit(seen), 1u);
}

}  // namespace
}  // namespace ledcube

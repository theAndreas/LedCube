// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/component/DrawingTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_COMPONENT_DRAWINGFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_COMPONENT_DRAWINGFIXTURE_H_

#include <gtest/gtest.h>
#include <stdint.h>
#include <utl/bit.h>
#include <utl/status.h>

#include "ledcube/Frame.h"
#include "ledcube/graphics/transform.h"
#include "ledcube/math/distance.h"
#include "test/support/board.h"

namespace ledcube {

class DrawingTest : public CleanBoard {
 protected:
  // The sphere a sketch draws by the README's "Integer math": each voxel
  // whose squared distance to the center is at most `squared_radius`.
  static Frame SphereBySquaredDistance(uint8_t squared_radius) {
    Frame sphere{};
    for (uint8_t z{0u}; z < kLedsPerSide; z++) {
      for (uint8_t y{0u}; y < kLedsPerSide; y++) {
        sphere.SetVoxelsXFast(y, z, SphereRow(squared_radius, y, z));
      }
    }
    return sphere;
  }

  /*
   * Gives the frame of `board` the turn of examples/Demo `turns` times, each
   * turn a frame shown, every circle of the layers counterclockwise about z,
   * and returns what the cube shows of the last.
   */
  static Frame ShowTurned(Board& board, uint8_t turns) {
    Frame seen{};
    for (uint8_t turn{0u}; turn < turns; turn++) {
      seen = Show(board, [](Frame& frame) {
        for (uint8_t circle{1u}; circle <= 4u; circle++) {
          EXPECT_EQ(ShiftCircle(frame, Axis::kZ,
                                RotationDirection::kCounterclockwise, circle),
                    utl::Status::Ok());
        }
      });
    }
    return seen;
  }

 private:
  // The row at `y` and `z` of SphereBySquaredDistance(), voxel x as bit x.
  static uint8_t SphereRow(uint8_t squared_radius, uint8_t y, uint8_t z) {
    uint8_t row{0u};
    for (uint8_t x{0u}; x < kLedsPerSide; x++) {
      bool const inside{SquaredDistanceToCenter(x, y, z) <= squared_radius};
      row = utl::Bit<uint8_t>::WriteBit(row, x, inside);
    }
    return row;
  }
};

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_COMPONENT_DRAWINGFIXTURE_H_

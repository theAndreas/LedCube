// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// Starts a cube with every voxel lit, for the tests of its brightness.

#ifndef LEDCUBE_TEST_SUPPORT_LIT_CUBE_H_
#define LEDCUBE_TEST_SUPPORT_LIT_CUBE_H_

#include <gtest/gtest.h>
#include <stdint.h>
#include <utl/status.h>

#include "ledcube/Frame.h"

namespace ledcube {

// Starts `cube`, one that dims, at `level`, which it does not refuse, with
// every voxel of its frame lit, up to its first layer.
template <typename DimmingCube>
void StartLitAt(DimmingCube& cube, uint8_t level) {
  cube.Begin();
  ASSERT_EQ(cube.Start(), utl::Status::Ok());
  ASSERT_EQ(cube.SetBrightness(level), utl::Status::Ok());
  ASSERT_EQ(cube.Draw([](Frame& frame) { frame.SetVoxels(); }),
            utl::Status::Ok());
  ASSERT_EQ(cube.SetNextFrameReady(), utl::Status::Ok());
  for (uint8_t i{0}; i < 9; ++i) {
    cube.Update();
    cube.Light();
  }
}

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_LIT_CUBE_H_

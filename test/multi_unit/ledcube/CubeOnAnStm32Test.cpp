// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include <HardwareTimer.h>
#include <gtest/gtest.h>
#include <stdint.h>
#include <utl/status.h>

#include "ledcube/Error.h"
// For LEDCUBE_USE_SPI.
#include "ledcube/config.h"  // IWYU pragma: keep
#include "test/support/fixtures/multi_unit/ledcube/CubeOnAnStm32Fixture.h"

#if LEDCUBE_USE_SPI
#include <vector>

#include "ledcube/LedCube.h"
#include "ledcube/picture/Picture.h"
#endif

namespace ledcube {
namespace {

/*!
 * Test that a cube shows a layer at each overflow of the STM32's timer from
 * Start() to Stop(), as on the AVR.
 */
TEST_F(CubeOnAnStm32Test, ShowsALayerAtEachOverflow) {
  Cube cube;
  cube.Begin();
  FireUpdate(*TIM1);
  EXPECT_EQ(cube.current_layer(), 0u);

  ASSERT_EQ(cube.Start(), utl::Status::Ok());
  FireUpdate(*TIM1);
  FireUpdate(*TIM1);
  ASSERT_EQ(cube.Stop(), utl::Status::Ok());
  FireUpdate(*TIM1);

  EXPECT_EQ(cube.current_layer(), 2u);
}

/*!
 * Test that level 8, set by the same call as on the AVR, lights a layer 12811
 * of the 60000 counts before the next: the overflow latches the zeros that
 * darken the layer before, and the compare the layer.
 */
TEST_F(CubeOnAnStm32Test, LightsALayerLateBelowTheFullBrightness) {
  Cube cube;
  cube.Begin();
  ASSERT_EQ(cube.Start(), utl::Status::Ok());
  ASSERT_EQ(cube.SetBrightness(8u), utl::Status::Ok());
  FireUpdate(*TIM1);
  FireCompare(*TIM1);
  TakeLatches();

  FireUpdate(*TIM1);
  EXPECT_EQ(TakeLatches(), 1u);

  FireCompare(*TIM1);
  EXPECT_EQ(TakeLatches(), 1u);
  EXPECT_EQ(TIM1->CCR1, 47188u);
}

/*!
 * Test that a level beyond the 16 is refused, as on the AVR.
 */
TEST_F(CubeOnAnStm32Test, RefusesALevelBeyondTheFull) {
  Cube cube;
  cube.Begin();

  EXPECT_EQ(cube.SetBrightness(16u), Error::kOutOfRange);
}

#if LEDCUBE_USE_SPI

/*!
 * Test that a cube of pictures lights a voxel by the planes of its level. Level
 * 8, of the code 10, lights x 0 of the bottom layer in planes 3 and 1.
 *
 * - Draws the voxel and shows the picture, from the overflow that swaps it in.
 * - Each of four matches of the compare latches a plane, its row at y 0 sent
 *   before: planes 3 to 0; the zeros follow plane 0.
 */
TEST_F(CubeOnAnStm32Test, LightsAVoxelInThePlanesOfItsLevel) {
  LevelsCube cube;
  cube.Begin();
  ASSERT_EQ(cube.Start(), utl::Status::Ok());
  ASSERT_EQ(cube.Draw([](Picture& picture) {
    picture.SetVoxel(0u, 0u, 0u, Pen{8u});
  }),
            utl::Status::Ok());
  ASSERT_EQ(cube.SetNextFrameReady(), utl::Status::Ok());
  // The refresh before the picture is swapped in, a dark one.
  for (uint8_t layer{0u}; layer < kLayers; layer++) {
    ShowALayer();
  }

  EXPECT_EQ(ShowALayer(), (std::vector<uint8_t>{1u, 0u, 1u, 0u, 0u}));
}

/*!
 * Test that a brightness whose slices would not hold their interrupts is
 * refused, and the least that does is taken.
 */
TEST_F(CubeOnAnStm32Test, RefusesABrightnessTooDarkForThePlanes) {
  LevelsCube cube;
  cube.Begin();

  EXPECT_EQ(cube.SetBrightness(10u), Error::kOutOfRange);
  EXPECT_EQ(cube.SetBrightness(11u), utl::Status::Ok());
}

#endif

}  // namespace
}  // namespace ledcube

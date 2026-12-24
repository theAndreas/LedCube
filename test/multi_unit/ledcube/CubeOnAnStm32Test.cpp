// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include <HardwareTimer.h>
#include <gtest/gtest.h>
#include <utl/status.h>

#include "ledcube/Error.h"
#include "test/support/fixtures/multi_unit/ledcube/CubeOnAnStm32Fixture.h"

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

}  // namespace
}  // namespace ledcube

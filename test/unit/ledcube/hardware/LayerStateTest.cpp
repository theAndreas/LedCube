// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/hardware/LayerState.h"

#include <gtest/gtest.h>

#include "ledcube/hardware/layer_state.h"

namespace ledcube::internal {
namespace {

/*!
 * Test that the brightness is counted down from the full of the timer, so that
 * the same levels below it are another brightness where the full is another.
 */
TEST(LayerStateTest, CountsTheBrightnessFromTheFullOfItsTimer) {
  LevelsBelowFull() = 5u;

  EXPECT_EQ(LayerState<15u>::Brightness(), 10u);
  EXPECT_EQ(LayerState<255u>::Brightness(), 250u);

  LevelsBelowFull() = 0u;
}

/*!
 * Test that a layer waits once it is set to, and no longer once it is lit.
 */
TEST(LayerStateTest, KeepsWhetherALayerWaits) {
  LayerState<15u>::SetLayerWaiting(true);
  EXPECT_TRUE(LayerState<15u>::LayerWaiting());

  LayerState<15u>::SetLayerWaiting(false);
  EXPECT_FALSE(LayerState<15u>::LayerWaiting());
}

}  // namespace
}  // namespace ledcube::internal

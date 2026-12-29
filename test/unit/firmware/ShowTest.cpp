// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "extras/firmware/src/Show.h"

#include <gtest/gtest.h>
#include <stdint.h>
#include <utl/status.h>

#include "test/support/fixtures/unit/firmware/FirmwareFixture.h"

namespace firmware {
namespace {

/*!
 * Test that a cube of 16 levels, as on the Black Pill, takes the brightness of
 * 0 to 255 as the level next above, so that 0 alone is dark, and that the
 * brightness answered is the one set.
 */
TEST(ShowTest, DimsACubeOfSixteenLevels) {
  DimmingCubeFake cube;
  Show<DimmingCubeFake, 15u> show{cube};

  auto const level_for{[&show, &cube](uint8_t brightness) {
    EXPECT_EQ(show.SetBrightness(brightness), utl::Status::Ok());
    EXPECT_EQ(show.brightness(), brightness);
    return cube.brightness;
  }};

  EXPECT_EQ(level_for(0u), 0u);
  EXPECT_EQ(level_for(1u), 1u);
  EXPECT_EQ(level_for(17u), 1u);
  EXPECT_EQ(level_for(18u), 2u);
  EXPECT_EQ(level_for(254u), 15u);
  EXPECT_EQ(level_for(255u), 15u);
}

}  // namespace
}  // namespace firmware

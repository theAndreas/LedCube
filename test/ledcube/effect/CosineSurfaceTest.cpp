// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/CosineSurface.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"

namespace ledcube {
namespace {

static_assert(internal::IsAnimation<CosineSurface>::kValue,
              "CosineSurface is an animation a Player can play");

void StepBy(CosineSurface& surface, uint8_t steps) {
  for (uint8_t i{0u}; i < steps; i++) {
    surface.Step();
  }
}

// Where both cosines are 1, the column's top.
TEST(CosineSurfaceTest, LightsTheTopOfTheColumnAtTheCorner) {
  CosineSurface const surface;
  Frame frame;

  surface.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZFast(0, 0), 0x80u);
}

// Where both are -1, half a turn on, the bottom.
TEST(CosineSurfaceTest, LightsTheBottomHalfAWaveAway) {
  CosineSurface const surface;
  Frame frame;

  surface.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZFast(4, 4), 0x01u);
}

// Where one is 1 and the other 0, (127 + 254) * 7 / 508 = 5.25, layer 5.
TEST(CosineSurfaceTest, LightsAColumnAtTheSumOfItsCosines) {
  CosineSurface const surface;
  Frame frame;

  surface.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZFast(2, 0), 0x20u);
}

// One voxel a column, on what it darkened: at x 1 and y 6 the cosines are
// 90 and 0, (90 + 254) * 7 / 508 = 4.74, rounded to layer 5.
TEST(CosineSurfaceTest, LightsOneVoxelAColumnOnWhatItDarkened) {
  CosineSurface const surface;
  Frame frame;
  frame.SetVoxels();

  surface.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZFast(1, 6), 0x20u);
}

// 16 steps, a quarter of a turn on, not three quarters: at x 2 and y 0 the
// cosines are -1 and 0, (-127 + 254) * 7 / 508 = 1.75, layer 2; three
// quarters would give 1 and 0, layer 5.
TEST(CosineSurfaceTest, MovesTheWaveOnAQuarterTurnIn16Steps) {
  CosineSurface surface;
  StepBy(surface, 16u);
  Frame frame;

  surface.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZFast(2, 0), 0x04u);
}

// Halfway between bottom and top, 3.5, rounds up: both cosines 0 at the
// corner a quarter of a turn on.
TEST(CosineSurfaceTest, RoundsTheMiddleUp) {
  CosineSurface surface;
  StepBy(surface, 16u);
  Frame frame;

  surface.Draw(frame);

  EXPECT_EQ(frame.GetVoxelsZFast(0, 0), 0x10u);
}

// A surface runs on and on: its end is the Playlist's seconds.
TEST(CosineSurfaceTest, IsNeverDone) {
  static_assert(!CosineSurface::IsDone(), "a surface runs on");
  EXPECT_FALSE(CosineSurface::IsDone());
}

TEST(CosineSurfaceTest, StepsEach20Milliseconds) {
  static_assert(CosineSurface::GetMillisecondsPerStep() == 20u, "20 ms");

  EXPECT_EQ(CosineSurface::GetMillisecondsPerStep(), 20u);
}

}  // namespace
}  // namespace ledcube

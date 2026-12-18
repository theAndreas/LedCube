// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/animation/PlayerTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_ANIMATION_PLAYERFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_ANIMATION_PLAYERFIXTURE_H_

#include <stdint.h>
#include <utl/status.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Player.h"
#include "ledcube/picture/Picture.h"
#include "test/support/fakes/CubeFake.h"

namespace ledcube {

// A step each 10 ms, for the animations below but EachUpdate.
constexpr uint16_t kStepTime{10u};

// Draws how many steps it made, as the row at y 0 and z 0; never done.
class Steps {
 public:
  void Step() { ++steps_; }
  void Draw(Frame& frame) const { frame.SetVoxelsX(0, 0, steps_); }
  [[nodiscard]] static bool IsDone() { return false; }
  [[nodiscard]] static uint16_t GetMillisecondsPerStep() { return kStepTime; }

 private:
  uint8_t steps_{0u};
};

// As Steps, but done once it made 3.
class ThreeSteps {
 public:
  void Step() { ++steps_; }
  void Draw(Frame& frame) const { frame.SetVoxelsX(0, 0, steps_); }
  [[nodiscard]] bool IsDone() const { return steps_ == 3u; }
  [[nodiscard]] static uint16_t GetMillisecondsPerStep() { return kStepTime; }

 private:
  uint8_t steps_{0u};
};

// As Steps, with no time to a step: one at each Update().
class EachUpdate {
 public:
  void Step() { ++steps_; }
  void Draw(Frame& frame) const { frame.SetVoxelsX(0, 0, steps_); }
  [[nodiscard]] static bool IsDone() { return false; }
  [[nodiscard]] static uint16_t GetMillisecondsPerStep() { return 0u; }

 private:
  uint8_t steps_{0u};
};

// Draws the row it is made with, at y 0 and z 0, whatever its steps.
class FixedRow {
 public:
  explicit FixedRow(uint8_t voxels) : voxels_{voxels} {}
  void Step() {}
  void Draw(Frame& frame) const { frame.SetVoxelsX(0, 0, voxels_); }
  [[nodiscard]] static bool IsDone() { return false; }
  [[nodiscard]] static uint16_t GetMillisecondsPerStep() { return kStepTime; }

 private:
  uint8_t voxels_;
};

using TestPlayer = Player<Steps, ThreeSteps, EachUpdate, FixedRow>;

// Updates `player` at `now` with the frame drawn before shown.
inline utl::Status UpdateShown(TestPlayer& player, CubeFake& cube,
                               uint32_t now) {
  cube.waiting = false;
  return player.Update(cube, now);
}

// Draws the whole row at y 0 and z 0, as it is made; never done.
class Full {
 public:
  void Step() {}
  void Draw(Frame& frame) const { frame.SetVoxelsX(0, 0, voxels_); }
  [[nodiscard]] static bool IsDone() { return false; }
  [[nodiscard]] static uint16_t GetMillisecondsPerStep() { return kStepTime; }

 private:
  uint8_t voxels_{0xFFu};
};

// For StartAt(), which makes each animation by its default constructor.
using DefaultPlayer = Player<Steps, Full>;

// The level Glowing draws its voxel at.
constexpr uint8_t kGlow{4u};

// Draws the voxel at x 1, y 2 and z 3 at kGlow on a picture, and the whole row
// at y 0 and z 0 on a frame; never done.
class Glowing {
 public:
  void Step() {}
  void Draw(Frame& frame) const { frame.SetVoxelsX(0, 0, row_); }
  void Draw(Picture& picture) const { picture.SetVoxel(1, 2, 3, pen_); }
  [[nodiscard]] static bool IsDone() { return false; }
  [[nodiscard]] static uint16_t GetMillisecondsPerStep() { return kStepTime; }

 private:
  uint8_t row_{0xFFu};
  Pen pen_{kGlow};
};

// An animation that draws at levels, and one of one bit.
using PicturePlayer = Player<Glowing, FixedRow>;

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_ANIMATION_PLAYERFIXTURE_H_

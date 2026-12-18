// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/component/LevelsTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_COMPONENT_LEVELSFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_COMPONENT_LEVELSFIXTURE_H_

#include <gtest/gtest.h>
#include <stddef.h>
#include <stdint.h>
#include <utl/bit.h>
#include <utl/status.h>

#include <array>
#include <vector>

#include "Arduino.h"
#include "ledcube/Frame.h"
#include "ledcube/LedCube.h"
#include "ledcube/attributes.h"
#include "ledcube/hardware/Atmega328pTimer1Bam.h"
#include "ledcube/hardware/Atmega328pTimer1OeBam.h"
#include "ledcube/picture/Pen.h"
#include "ledcube/picture/Picture.h"
#include "ledcube/picture/level.h"
#include "sim/Hc595Chain.h"
#include "test/support/board.h"

namespace ledcube {

using LevelsCube = LedCube<11, 13, 10, Atmega328pTimer1Bam>;
// The same with OE at D9, as the README shows it.
using OeLevelsTimer = Atmega328pTimer1OeBam<kOutputEnablePin>;
using OeLevelsCube = LedCube<11, 13, 10, OeLevelsTimer>;

// An animation of one bit that lights the voxel at the origin alone, a step
// each 10 ms; never done.
class Origin {
 public:
  void Step() {}
  void Draw(Frame& frame) const {
    frame.ClearVoxels();
    frame.SetVoxelsX(0u, 0u, row_);
  }
  [[nodiscard]] static bool IsDone() { return false; }
  [[nodiscard]] static uint16_t GetMillisecondsPerStep() { return 10u; }

 private:
  // The row at y 0 and z 0: the voxel at x 0 lit.
  uint8_t row_{0x01u};
};

// An animation that draws at levels: on a picture the voxel at the origin at
// level 4, on a frame the voxel at x 1 instead; never done.
class Glow {
 public:
  static constexpr uint8_t kLevel{4u};

  void Step() {}
  void Draw(Frame& frame) const {
    frame.ClearVoxels();
    frame.SetVoxel(static_cast<uint8_t>(x_ + 1u), 0u, 0u);
  }
  void Draw(Picture& picture) const {
    picture.ClearVoxels();
    picture.SetVoxel(x_, 0u, 0u, Pen{kLevel});
  }
  [[nodiscard]] static bool IsDone() { return false; }
  [[nodiscard]] static uint16_t GetMillisecondsPerStep() { return 10u; }

 private:
  // The x of the voxel it draws on a picture: the origin.
  uint8_t x_{0u};
};

// The sketch of examples/Levels: a layer at the full level that rises a step
// each 120 ms, with a trail below it at levels 6, 3 and 1.
class TrailSketch {
 public:
  // Its loop(), on `cube` at `now`.
  void Loop(LevelsCube& cube, uint32_t now) {
    if ((now - stepped_at_) >= kMillisecondsPerStep) {
      uint8_t const top{top_};
      utl::Status const drawn{
          cube.Draw([top](Picture& picture) { DrawTheTrail(picture, top); })};
      if (drawn.IsOk()) {
        stepped_at_ = now;
        Discard(cube.SetNextFrameReady());
        top_ = static_cast<uint8_t>((top_ + 1u) % kLayers);
      }
    }
  }

 private:
  static constexpr uint32_t kMillisecondsPerStep{120u};

  static void DrawTheTrail(Picture& picture, uint8_t top) {
    static constexpr std::array<uint8_t, 4> kTrail{{kMaxLevel, 6u, 3u, 1u}};
    picture.ClearVoxels();
    uint8_t layer{top};
    for (uint8_t const level : kTrail) {
      picture.Draw(Pen{level}, [layer](Frame& frame) {
        Discard(frame.SetPlane(Plane{Axis::kZ, layer}));
      });
      layer = static_cast<uint8_t>((layer + kLayers - 1) % kLayers);
    }
  }

  uint8_t top_{0u};
  uint32_t stepped_at_{0u};
};

class LevelsTest : public CleanBoard {
 protected:
  // Begins and starts `cube`, and its timer, as a sketch's setup() does.
  template <typename Timer>
  static void StartLevels(LedCube<11, 13, 10, Timer>& cube) {
    cube.Begin();
    Discard(cube.Start());
    Timer::Begin();
  }

  /*
   * Calls the interrupts of Timer1 for one layer, as the board does: compare
   * match A, Update(), and compare match B, Light(), for each plane that
   * waits.
   */
  template <typename Timer>
  static void RunLayer(LedCube<11, 13, 10, Timer>& cube) {
    cube.Update();
    while (Timer::LayerWaiting()) {
      cube.Light();
    }
  }

  // Runs `cube` for `layers` layers.
  template <typename Cube>
  static void RunLayers(Cube& cube, uint8_t layers) {
    for (uint8_t layer{0u}; layer < layers; layer++) {
      RunLayer(cube);
    }
  }

  // Runs `cube` until it shows the picture the sketch marked ready, two
  // refreshes at most.
  template <typename Cube>
  static void RunUntilShown(Cube& cube) {
    for (uint8_t layer{0u}; cube.next_frame_ready() && (layer < (kLayers * 2u));
         layer++) {
      RunLayer(cube);
    }
  }

  // Draws `drawing` on the next picture, marks it ready and runs `cube` until
  // it shows it.
  template <typename Cube, typename Drawing>
  static void Show(Cube& cube, Drawing const& drawing) {
    EXPECT_EQ(cube.Draw(drawing), utl::Status::Ok());
    EXPECT_EQ(cube.SetNextFrameReady(), utl::Status::Ok());
    RunUntilShown(cube);
  }

  // Runs `cube` up to the layer before layer 0, so that the next layer it
  // shows is layer 0.
  template <typename Cube>
  static void RunToLayer0(Cube& cube) {
    while (cube.current_layer() < kLayers) {
      RunLayer(cube);
    }
  }

  // The level of the voxel at `x`, `y` and `z` of the next picture, which is a
  // copy of the one shown.
  static uint8_t LevelOfNext(LevelsCube& cube, uint8_t x, uint8_t y,
                             uint8_t z) {
    uint8_t level{0u};
    EXPECT_EQ(cube.Draw([&level, x, y, z](Picture& picture) {
      level = picture.GetVoxel(x, y, z);
    }),
              utl::Status::Ok());
    return level;
  }

  // The levels of the voxels at `x` and `y` of the next picture, from z 0 up.
  static std::vector<uint8_t> LevelsAlongZOfNext(LevelsCube& cube, uint8_t x,
                                                 uint8_t y) {
    std::vector<uint8_t> levels{};
    for (uint8_t z{0u}; z < kLayers; z++) {
      levels.push_back(LevelOfNext(cube, x, y, z));
    }
    return levels;
  }

  // Whether each latch of the chain from the latch `before` on lights the
  // voxel at x 0 and y 0 of layer 0, in order.
  static std::vector<bool> FirstVoxelLitFrom(size_t before) {
    std::vector<sim::Bytes> const latched{Latched()};
    std::vector<bool> lit{};
    for (size_t i{before}; i < latched.size(); i++) {
      lit.push_back(LightsTheFirstVoxel(latched[i]));
    }
    return lit;
  }

  // The latches of the chain so far, in order.
  static std::vector<sim::Bytes> Latched() {
    return sim::Hc595Chain<11, 13, 10>{mock_pins.writes}.latched();
  }

  // Whether the voxel at x 0 and y 0 of layer 0 is lit in `shown`.
  static bool LightsTheFirstVoxel(sim::Bytes const& shown) {
    return utl::Bit<uint8_t>::ReadBit(shown[0], 0u) &&
           utl::Bit<uint8_t>::ReadBit(shown[1], 0u);
  }
};

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_COMPONENT_LEVELSFIXTURE_H_

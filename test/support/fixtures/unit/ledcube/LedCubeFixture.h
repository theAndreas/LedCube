// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/LedCubeTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_LEDCUBEFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_LEDCUBEFIXTURE_H_

#include <Utl.h>
#include <gtest/gtest.h>
#include <stddef.h>
#include <stdint.h>
#include <utl/status.h>

#include <vector>

#include "Arduino.h"
#include "avr/io.h"
#include "ledcube/Frame.h"
#include "ledcube/LedCube.h"
#include "ledcube/hardware/Atmega328pTimer1.h"
#include "ledcube/hardware/Atmega328pTimer1Bam.h"
#include "ledcube/hardware/Atmega328pTimer1OeBam.h"
#include "ledcube/hardware/brightness.h"
#include "ledcube/picture/Picture.h"
#include "sim/Hc595Chain.h"

namespace ledcube {

/*
 * Every member, not only those a test calls: gcov counts a member of a
 * template only where it is instantiated, so one no test calls would be
 * missing from the coverage, not shown as a gap (roadmap.md T-12).
 */
template class LedCube<11, 13, 10>;
template class LedCube<11, 13, 10, Atmega328pTimer1>;
template class LedCube<11, 13, 10, Atmega328pTimer1Bam>;
template class LedCube<11, 13, 10, Atmega328pTimer1OeBam<9>>;

constexpr uint8_t kDataPin{11};
constexpr uint8_t kClockPin{13};
constexpr uint8_t kStoragePin{10};

using Cube = LedCube<kDataPin, kClockPin, kStoragePin>;
// A cube that dims, through the second interrupt of Timer1.
using DimmedCube = LedCube<kDataPin, kClockPin, kStoragePin, Atmega328pTimer1>;
// A cube that shows a picture by BAM.
using PictureCube =
    LedCube<kDataPin, kClockPin, kStoragePin, Atmega328pTimer1Bam>;
// A cube that shows a picture by BAM, with a pin at OE.
using OePictureCube =
    LedCube<kDataPin, kClockPin, kStoragePin, Atmega328pTimer1OeBam<9>>;
using sim::Bytes;

class LedCubeTest : public ::testing::Test {
 protected:
  void TearDown() override {
    mock_pins = MockPins{};
    ResetMockSpi();
    Atmega328pTimer1::SetBrightness(kMaxBrightness);
    Atmega328pTimer1::SetLayerWaiting(false);
    Atmega328pTimer1Bam::SetBrightness(Atmega328pTimer1Bam::kMaxBrightness);
    Atmega328pTimer1Bam::SetLayerWaiting(false);
    Atmega328pTimer1OeBam<9>::SetBrightness(kMaxFineBrightness);
    Atmega328pTimer1OeBam<9>::SetLayerWaiting(false);
    TIMSK1 = 0u;
    TIFR1 = 0u;
    OCR1B = 0u;
  }

  // Starts a cube that dims, at `level`, which it does not refuse, with every
  // voxel of its frame lit.
  static void StartLitAt(DimmedCube& cube, uint8_t level) {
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

  // What the shift registers took over since the last ForgetWrites().
  static std::vector<Bytes> Latched() {
    return sim::Hc595Chain<kDataPin, kClockPin, kStoragePin>{mock_pins.writes}
        .latched();
  }

  static void ForgetWrites() { mock_pins.writes.clear(); }

  /*
   * What the shift registers took over from the latch `first` on. Of every
   * write since the start, as the chain latches again what it shifted in
   * before, which ForgetWrites() would leave the model of it without.
   */
  static std::vector<Bytes> LatchedFrom(size_t first) {
    std::vector<Bytes> const all{Latched()};
    // Parentheses: braces would take the two iterators as elements (T-3).
    return std::vector<Bytes>(all.begin() + static_cast<ptrdiff_t>(first),
                              all.end());
  }

  /*
   * What the chain's outputs show after the last latch; none before the
   * first. The latches before it are the chain's
   * concern, as the one that darkens the cube before each layer.
   */
  static Bytes Shown() {
    std::vector<Bytes> const latched{Latched()};
    return latched.empty() ? Bytes{} : latched.back();
  }

  static void RunTasks(Cube& cube, uint8_t count) {
    for (uint8_t i{0}; i < count; ++i) {
      cube.Update();
    }
  }

  // Runs `count` times the eight tasks of a frame.
  static void RunFrames(Cube& cube, uint16_t count) {
    for (uint16_t i{0}; i < count; ++i) {
      RunTasks(cube, 8);
    }
  }

  static void Start(Cube& cube) {
    cube.Begin();
    ASSERT_EQ(cube.Start(), utl::Status::Ok());
  }

  // Shows the frame drawn since Start(): marks it ready, and runs the tasks of
  // the eight layers and the one that swaps the frames.
  static void ShowNextFrame(Cube& cube) {
    ASSERT_EQ(cube.SetNextFrameReady(), utl::Status::Ok());
    RunTasks(cube, 9);
  }

  // Draws with `drawing`, which no frame waiting to be shown refuses.
  template <typename Drawing>
  static void Draw(Cube& cube, Drawing const& drawing) {
    ASSERT_EQ(cube.Draw(drawing), utl::Status::Ok());
  }

  // Starts the cube and marks its next frame ready, which Update() has not
  // shown yet: until it does, it may copy into the next frame at any time.
  static void MarkTheNextFrameReady(Cube& cube) {
    Start(cube);
    ASSERT_EQ(cube.SetNextFrameReady(), utl::Status::Ok());
  }

  // Runs a layer of a cube that shows pictures: Update(), and Light() for
  // each plane that waits, as the two interrupts of Timer1 do.
  static void RunLayer(PictureCube& cube) {
    cube.Update();
    while (Atmega328pTimer1Bam::LayerWaiting()) {
      cube.Light();
    }
  }

  // Runs a layer of a cube that shows pictures with a pin at OE, as
  // RunLayer() above.
  static void RunLayer(OePictureCube& cube) {
    cube.Update();
    while (Atmega328pTimer1OeBam<9>::LayerWaiting()) {
      cube.Light();
    }
  }

  // Runs `cube` up to the layer before layer 0, so that the next Update()
  // ends the refresh.
  template <typename AnyPictureCube>
  static void RunToTheEndOfTheRefresh(AnyPictureCube& cube) {
    while (cube.current_layer() < kLayers) {
      RunLayer(cube);
    }
  }

  // Draws with `drawing`, marks the picture ready and runs `cube` until it
  // shows it.
  template <typename Drawing>
  static void Show(PictureCube& cube, Drawing const& drawing) {
    ASSERT_EQ(cube.Draw(drawing), utl::Status::Ok());
    ASSERT_EQ(cube.SetNextFrameReady(), utl::Status::Ok());
    for (uint8_t layer{0u}; cube.next_frame_ready() && (layer < (kLayers * 2u));
         layer++) {
      RunLayer(cube);
    }
  }

  // Begins and starts a cube that shows pictures, and its timer.
  static void Start(PictureCube& cube) {
    cube.Begin();
    ASSERT_EQ(cube.Start(), utl::Status::Ok());
    Atmega328pTimer1Bam::Begin();
  }

  // Begins and starts a cube that shows pictures with a pin at OE, and its
  // timer.
  static void Start(OePictureCube& cube) {
    cube.Begin();
    ASSERT_EQ(cube.Start(), utl::Status::Ok());
    Atmega328pTimer1OeBam<9>::Begin();
  }

  // The level of the voxel at `x`, `y` and `z` of the next picture of `cube`.
  template <typename AnyPictureCube>
  static uint8_t LevelOfNext(AnyPictureCube& cube, uint8_t x, uint8_t y,
                             uint8_t z) {
    uint8_t level{0u};
    EXPECT_EQ(cube.Draw([&level, x, y, z](Picture& picture) {
      level = picture.GetVoxel(x, y, z);
    }),
              utl::Status::Ok());
    return level;
  }
};

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_LEDCUBEFIXTURE_H_

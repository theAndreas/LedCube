// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*
 * A layer of light that rises through the cube at the full level, a step
 * every 120 ms, with a trail below it that fades level by level: each voxel at
 * a level of its own, by BamTimer.
 */

#include <Arduino.h>
// Before Utl's headers: the library takes Utl in, as arduino-cli finds a
// library only by a header it has seen.
#include <LedCube.h>
#include <stdint.h>
#include <utl/array.h>
#include <utl/status.h>

#include "ledcube/attributes.h"

/*
 * The pins of the chain of 74HC595, adapt them to the board: here the SPI's,
 * D11, D13 and D10 on the Uno, D51, D52 and D53 on the Mega, PA7, PA5 and PA4
 * on the Black Pill, which needs LEDCUBE_USE_SPI for BamTimer.
 */
constexpr uint8_t kDataPin{MOSI};   // SER, the serial input of the first
constexpr uint8_t kClockPin{SCK};   // SRCLK, the shift clock of every one
constexpr uint8_t kStoragePin{SS};  // RCLK, the storage clock of every one

namespace {

constexpr uint32_t kMillisecondsPerStep{120u};
// The levels of the layer lit and of the trail below it, from the top down.
constexpr utl::array<uint8_t, 4> kTrail{{ledcube::kMaxLevel, 6u, 3u, 1u}};

// With the timer that shows a picture, a level per voxel.
ledcube::LedCube<kDataPin, kClockPin, kStoragePin, ledcube::BamTimer<1>> cube;
uint8_t top{0u};
uint32_t stepped_at{0u};

// The layer at `top` at the full level and the trail below it, wrapping
// round from the bottom to the top.
void DrawTheTrail(ledcube::Picture& picture) {
  picture.ClearVoxels();
  uint8_t layer{top};
  for (uint8_t const level : kTrail) {
    picture.Draw(ledcube::Pen{level}, [layer](ledcube::Frame& frame) {
      // Cannot fail: the layer lies within the cube.
      ledcube::Discard(
          frame.SetPlane(ledcube::Plane{ledcube::Axis::kZ, layer}));
    });
    // The layer below, the top below the bottom.
    layer =
        static_cast<uint8_t>((layer + ledcube::kLayers - 1) % ledcube::kLayers);
  }
}

}  // namespace

void setup() {
  cube.Begin();
  // Cannot fail: the cube is ready after Begin(), and Timer1 not yet running.
  ledcube::Discard(cube.Start());
}

void loop() {
  uint32_t const now{millis()};
  if ((now - stepped_at) >= kMillisecondsPerStep) {
    // Refused while the picture before waits to be shown: then next time.
    utl::Status const drawn{cube.Draw(DrawTheTrail)};
    if (drawn.IsOk()) {
      stepped_at = now;
      // Cannot fail: the cube runs since setup() started it.
      ledcube::Discard(cube.SetNextFrameReady());
      top = static_cast<uint8_t>((top + 1u) % ledcube::kLayers);
    }
  }
}

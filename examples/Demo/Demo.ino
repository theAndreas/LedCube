// Copyright 2017 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include <Arduino.h>
#include <avr/pgmspace.h>
#include <stdint.h>

#include "LedCube.h"
#include "ledcube/attributes.h"
#include "ledcube/font/8x8_horizontal_LSB_1.h"

// The pins of the chain of 74HC595; adapt them to the board.
constexpr uint8_t kDataPin{13};     // SER, the serial input of the first
constexpr uint8_t kClockPin{11};    // SRCLK, the shift clock of every one
constexpr uint8_t kStoragePin{12};  // RCLK, the storage clock of every one
// High while Update() shows a layer, to watch on a scope how long it takes.
constexpr uint8_t kUpdatePin{7};
// The calls of loop(), a millisecond each, between two turns of the circles.
constexpr uint8_t kTicksPerTurn{200};

namespace {

ledcube::LedCube<kDataPin, kClockPin, kStoragePin> cube;
ledcube::Transformation<decltype(cube)> transformation{cube};
uint8_t ticks{0};

// Draws the glyph of `code` into the plane x = 0, its top row on the top
// layer.
void SetChar(uint8_t code) {
  for (uint8_t row{0}; row < 8; row++) {
    uint8_t const z{static_cast<uint8_t>(7 - row)};
    cube.SetVoxelsYFast(0, z, pgm_read_byte_near(&ledcube::kFont[code][row]));
  }
}

}  // namespace

void setup() {
  cube.Begin();
  pinMode(kUpdatePin, OUTPUT);

  // None of these can fail: the cube is ready after Begin() and running after
  // Start(), the rows lie within it, and they are drawn before the frame is
  // marked ready.
  ledcube::Discard(cube.Start());
  ledcube::Discard(cube.SetVoxelsX(1, 1, B01111110));
  ledcube::Discard(cube.SetVoxelsX(2, 7, B00111100));
  ledcube::Discard(cube.SetVoxelsX(3, 5, B00011000));
  SetChar(3);
  ledcube::Discard(cube.SetNextFrameReady());
  ledcube::Discard(cube.SetNextFrameTimeElapsed());
}

void loop() {
  if (ticks == kTicksPerTurn) {
    // None of these can fail: the cube runs since setup(), the circles 1 to 4
    // are those of an 8x8x8 cube, and the frame marked ready a turn ago is
    // shown, as the 200 calls of Update() of a turn are 25 frames.
    ledcube::Discard(transformation.ShiftCircle(
        ledcube::Axis::kZ, ledcube::RotationDirection::kCounterclockwise, 1));
    ledcube::Discard(transformation.ShiftCircle(
        ledcube::Axis::kZ, ledcube::RotationDirection::kCounterclockwise, 2));
    ledcube::Discard(transformation.ShiftCircle(
        ledcube::Axis::kZ, ledcube::RotationDirection::kCounterclockwise, 3));
    ledcube::Discard(transformation.ShiftCircle(
        ledcube::Axis::kZ, ledcube::RotationDirection::kCounterclockwise, 4));
    ledcube::Discard(cube.SetNextFrameReady());
    ledcube::Discard(cube.SetNextFrameTimeElapsed());
    ticks = 0;
  }
  ticks++;
  delay(1);
  digitalWrite(kUpdatePin, HIGH);
  cube.Update();
  digitalWrite(kUpdatePin, LOW);
}

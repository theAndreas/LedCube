// Copyright 2017 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include <Arduino.h>
#include <Utl.h>
#include <avr/interrupt.h>
#include <avr/io.h>
#include <avr/pgmspace.h>
#include <stdint.h>
#include <utl/bit.h>

#include "LedCube.h"
#include "ledcube/attributes.h"
#include "ledcube/font/8x8_horizontal_LSB_1.h"

// The pins of the chain of 74HC595; adapt them to the board.
constexpr uint8_t kDataPin{13};     // SER, the serial input of the first
constexpr uint8_t kClockPin{11};    // SRCLK, the shift clock of every one
constexpr uint8_t kStoragePin{12};  // RCLK, the storage clock of every one
// True to watch Update() on a scope at pin 7: high while it shows a layer, so
// that a pulse is as long as Update() takes and the pulses come 800 times a
// second. Written through the port register, 2 cycles, as digitalWrite()
// would lengthen the pulse by its own microseconds; false leaves the pin alone.
constexpr bool kMeasureUpdate{false};
constexpr uint8_t kMeasurePin{7};
// Pin 7 of the Uno is bit 7 of port D.
constexpr uint8_t kMeasureMask{utl::Bit<uint8_t>::ToMask(PD7)};
// The milliseconds between two turns of the circles.
constexpr uint32_t kMillisecondsPerTurn{200u};

namespace {

ledcube::LedCube<kDataPin, kClockPin, kStoragePin> cube;
ledcube::Transformation<decltype(cube)> transformation{cube};
uint32_t last_turn{0u};

// Draws the glyph of `code` into the plane x = 0, its top row on the top
// layer.
void SetChar(uint8_t code) {
  for (uint8_t row{0}; row < 8; row++) {
    uint8_t const z{static_cast<uint8_t>(7 - row)};
    cube.SetVoxelsYFast(0, z, pgm_read_byte_near(&ledcube::kFont[code][row]));
  }
}

}  // namespace

// Timer1's interrupt, 800 times a second: a layer each, 100 frames a second.
ISR(TIMER1_COMPA_vect) {
  if (kMeasureUpdate) {
    utl::Bit<uint8_t>::SetBits(PORTD, kMeasureMask);
  }
  cube.Update();
  if (kMeasureUpdate) {
    utl::Bit<uint8_t>::ClearBits(PORTD, kMeasureMask);
  }
}

void setup() {
  cube.Begin();
  if (kMeasureUpdate) {
    pinMode(kMeasurePin, OUTPUT);
  }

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
  ledcube::Atmega328pTimer1::Begin();
}

void loop() {
  uint32_t const now{millis()};
  bool const due{(now - last_turn) >= kMillisecondsPerTurn};
  // The frame of the last turn waits to be shown for 10 ms at most, as
  // Update() shows 100 frames a second; the turn waits for it.
  if (due && !cube.next_frame_ready()) {
    // None of these can fail: the cube runs since setup(), the circles 1 to 4
    // are those of an 8x8x8 cube, and the frame of the last turn is shown.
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
    last_turn = now;
  }
}

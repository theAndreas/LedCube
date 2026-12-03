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
#include "ledcube/Error.h"
#include "ledcube/attributes.h"
#include "ledcube/font/FontPc8x8.h"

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
// The refreshes each turn of the circles is shown: 200 ms at the 100 refreshes
// a second that Timer1 gives.
constexpr uint8_t kRefreshesPerTurn{20u};

namespace {

ledcube::LedCube<kDataPin, kClockPin, kStoragePin> cube;

// Draws the glyph of `code` into the plane x = 0 of `frame`, its top row on
// the top layer.
void SetChar(ledcube::Frame& frame, uint8_t code) {
  for (uint8_t row{0}; row < 8; row++) {
    uint8_t const z{static_cast<uint8_t>(7 - row)};
    frame.SetVoxelsYFast(0, z,
                         pgm_read_byte_near(&ledcube::kFontPc8x8[code][row]));
  }
}

// Draws the first frame: three rows, and the glyph of the code 3.
void DrawTheFirstFrame(ledcube::Frame& frame) {
  // None of these can fail: the rows lie within the cube.
  ledcube::Discard(frame.SetVoxelsX(1, 1, B01111110));
  ledcube::Discard(frame.SetVoxelsX(2, 7, B00111100));
  ledcube::Discard(frame.SetVoxelsX(3, 5, B00011000));
  SetChar(frame, 3);
}

// Turns the four circles of every layer by a voxel, counterclockwise.
void TurnTheCircles(ledcube::Frame& frame) {
  constexpr uint8_t kCircles{4};
  for (uint8_t circle{1}; circle <= kCircles; circle++) {
    // Cannot fail: the circles 1 to 4 are those of an 8x8x8 cube.
    ledcube::Discard(ledcube::ShiftCircle(
        frame, ledcube::Axis::kZ, ledcube::RotationDirection::kCounterclockwise,
        circle));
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
  // Start(), and no frame waits to be shown before the first is marked ready.
  ledcube::Discard(cube.Start());
  ledcube::Discard(cube.Draw(DrawTheFirstFrame));
  ledcube::Discard(cube.SetNextFrameReady());
  cube.SetFrameDuration(kRefreshesPerTurn);
  ledcube::Atmega328pTimer1::Begin();
}

void loop() {
  // Refused while the frame of the last turn waits to be shown, until the one
  // before it has had the refreshes of a turn; then the next turn is drawn.
  ledcube::Error const drawn{cube.Draw(TurnTheCircles)};
  if (drawn == ledcube::Error::kNone) {
    // Cannot fail: the cube runs since setup().
    ledcube::Discard(cube.SetNextFrameReady());
  }
}

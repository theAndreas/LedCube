// Copyright 2017 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*
 * Frames the sketch draws itself, without a Player: a few rows of voxels and a
 * heart from the font of the IBM PC, then every layer turned about the upright
 * axis by a voxel each 200 ms. With kMeasureUpdate set, a pin shows on a scope
 * how long Update() takes.
 */

#include <Arduino.h>
#include <AtmegaTimer.h>
#include <Utl.h>
#include <avr/io.h>
#include <avr/pgmspace.h>
#include <stdint.h>
#include <utl/bit.h>
#include <utl/status.h>

#include "LedCube.h"
#include "ledcube/attributes.h"
#include "ledcube/font/FontPc8x8.h"

// The pins of the chain of 74HC595, adapt them to the board: here the SPI's,
// D11, D13 and D10 on the Uno, D51, D52 and D53 on the Mega.
constexpr uint8_t kDataPin{MOSI};   // SER, the serial input of the first
constexpr uint8_t kClockPin{SCK};   // SRCLK, the shift clock of every one
constexpr uint8_t kStoragePin{SS};  // RCLK, the storage clock of every one
/*
 * True to watch Update() on a scope at bit 7 of port D, pin 7 of the Uno and
 * 38 of the Mega: high while it shows a layer, so that a pulse is as long as
 * Update() takes and the pulses come 800 times a second. Written through the
 * port register, 2 cycles, as digitalWrite() would lengthen the pulse by its
 * own microseconds; false leaves the pin alone.
 */
constexpr bool kMeasureUpdate{false};
#ifdef __AVR_ATmega2560__
constexpr uint8_t kMeasurePin{38};
#else
constexpr uint8_t kMeasurePin{7};
#endif
constexpr uint8_t kMeasureMask{utl::Bit<uint8_t>::ToMask(PD7)};
// The refreshes each turn of the circles is shown: 200 ms at the 100 refreshes
// a second that Timer1 gives.
constexpr uint8_t kRefreshesPerTurn{20u};

namespace {

// Timer1 calls its Update() 800 times a second from Start() on, a layer each:
// 100 frames a second.
ledcube::LedCube<kDataPin, kClockPin, kStoragePin, ledcube::Timer<1>> cube;

// Draws the glyph of `code` into the plane x = 0 of `frame`, its top row on
// the top layer.
void SetChar(ledcube::Frame& frame, uint8_t code) {
  for (uint8_t row{0}; row < 8; row++) {
    uint8_t const z{static_cast<uint8_t>(7 - row)};
    frame.SetVoxelsY(0, z, pgm_read_byte_near(&ledcube::kFontPc8x8[code][row]));
  }
}

// Three rows, and the glyph of the code 3.
void DrawTheFirstFrame(ledcube::Frame& frame) {
  // None of these can fail: the rows lie within the cube.
  frame.SetVoxelsXAt(1, 1, B01111110);
  frame.SetVoxelsXAt(2, 7, B00111100);
  frame.SetVoxelsXAt(3, 5, B00011000);
  SetChar(frame, 3);
}

// Turns the four circles of every layer by a voxel, counterclockwise.
void TurnTheCircles(ledcube::Frame& frame) {
  constexpr uint8_t kCircles{4};
  for (uint8_t circle{1}; circle <= kCircles; circle++) {
    // Cannot fail: the circles 1 to 4 are those of an 8x8x8 cube.
    ledcube::ShiftCircle(frame, ledcube::Axis::kZ,
                         ledcube::RotationDirection::kCounterclockwise, circle);
  }
}

// What Timer1 called before MeasuredUpdate() took its place: the cube's
// Update().
atmega_timer::Callback update{nullptr};

// The cube's Update() with pin 7 high around it.
void MeasuredUpdate() {
  utl::Bit<uint8_t>::SetBits(PORTD, kMeasureMask);
  update();
  utl::Bit<uint8_t>::ClearBits(PORTD, kMeasureMask);
}

}  // namespace

void setup() {
  cube.Begin();
  if (kMeasureUpdate) {
    pinMode(kMeasurePin, OUTPUT);
    // Begin() gave Timer1 the cube's Update(), which this wraps.
    update = atmega_timer::timer1_ctc.GetCallback();
    // Cannot fail: Begin() has begun the timer, and the callback is set.
    atmega_timer::Discard(
        atmega_timer::timer1_ctc.AttachInterrupt(MeasuredUpdate));
  }

  /*
   * None of these can fail: the cube is ready after Begin(), Timer1 not yet
   * running, the cube running after Start(), and no frame waits to be shown
   * before the first is marked ready.
   */
  ledcube::Discard(cube.Start());
  ledcube::Discard(cube.Draw(DrawTheFirstFrame));
  ledcube::Discard(cube.SetNextFrameReady());
  cube.SetFrameDuration(kRefreshesPerTurn);
}

void loop() {
  // Refused while the frame of the last turn waits to be shown, until the one
  // before it has had the refreshes of a turn; then the next turn is drawn.
  utl::Status const drawn{cube.Draw(TurnTheCircles)};
  if (drawn.IsOk()) {
    // Cannot fail: the cube runs since setup().
    ledcube::Discard(cube.SetNextFrameReady());
  }
}

// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*
 * The library's five ways to show a text, one after another and from the
 * first again after the last, played by a Player: a text runs across the
 * front, its characters fly from the back to the front, it runs round the
 * cube as a belt, its characters turn in pairs about the upright axis, and
 * they come in at the left, fly to the front and flash there. A sketch that
 * shows its text in one way alone keeps that one's Start().
 */

#include <Arduino.h>
#include <Utl.h>
#include <stdint.h>
#include <utl/attributes.h>

#include "LedCube.h"

/*
 * The pins of the chain of 74HC595, adapt them to the board: here the SPI's,
 * D11, D13 and D10 on the Uno, D51, D52 and D53 on the Mega, PA7, PA5 and PA4
 * on the Black Pill.
 */
constexpr uint8_t kDataPin{MOSI};   // SER, the serial input of the first
constexpr uint8_t kClockPin{SCK};   // SRCLK, the shift clock of every one
constexpr uint8_t kStoragePin{SS};  // RCLK, the storage clock of every one

// The time a text that runs takes to move a column on; adapt it to the speed
// you like.
constexpr uint16_t kMillisecondsPerColumn{80u};
// The time of a step of the characters that fly, turn or arrive.
constexpr uint16_t kMillisecondsPerStep{60u};

namespace {

// The texts, in the order they play.
enum class Text : uint8_t {
  kScrolling,
  kFlying,
  kCircling,
  kTurning,
  kArriving
};

// Timer1 calls its Update() 800 times a second from Start() on, a layer each:
// 100 frames a second.
ledcube::LedCube<kDataPin, kClockPin, kStoragePin, ledcube::Timer<1>> cube;
ledcube::Player<ledcube::ScrollingText, ledcube::FlyingText,
                ledcube::CirclingText, ledcube::TurningCharacters,
                ledcube::ArrivingText>
    player;
Text next_text{Text::kScrolling};

// Starts the next text, and names the one after it.
void StartNextText() {
  switch (next_text) {
    case Text::kScrolling:
      // UTF-8: the degree sign is its two bytes, as the sketch is ASCII.
      player.Start<ledcube::ScrollingText>(F("Hello, cube: 23\xC2\xB0"
                                             "C"),
                                           kMillisecondsPerColumn);
      next_text = Text::kFlying;
      break;
    case Text::kFlying:
      player.Start<ledcube::FlyingText>(F("LedCube"), kMillisecondsPerStep);
      next_text = Text::kCircling;
      break;
    case Text::kCircling:
      player.Start<ledcube::CirclingText>(F("Round the LedCube"),
                                          kMillisecondsPerColumn);
      next_text = Text::kTurning;
      break;
    case Text::kTurning:
      player.Start<ledcube::TurningCharacters>(F("LedCube"),
                                               kMillisecondsPerStep);
      next_text = Text::kArriving;
      break;
    case Text::kArriving:
      player.Start<ledcube::ArrivingText>(F("LedCube"), kMillisecondsPerStep);
      next_text = Text::kScrolling;
      break;
  }
}

}  // namespace

void setup() {
  cube.Begin();
  // Cannot fail: the cube is ready after Begin(), and Timer1 not yet running.
  utl::Discard(cube.Start());
}

void loop() {
  // At the start, and once a text has played to its end: the next.
  if (player.IsDone()) {
    StartNextText();
  }
  // Refused while the frame drawn before waits to be shown: the text is
  // drawn again at the next call, a step on by then.
  utl::Discard(player.Update(cube, millis()));
}

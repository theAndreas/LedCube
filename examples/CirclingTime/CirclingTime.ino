// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*
 * The time runs round the cube as a belt, across its four side faces, played
 * by a Player. The clock counts the minutes by millis() from a time set
 * below, and drifts as the board's crystal does; a sketch with a clock chip
 * reads the time from it instead.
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

// The time at the start; set it to the time you upload the sketch at.
constexpr uint8_t kStartHours{12u};
constexpr uint8_t kStartMinutes{0u};

// The time the belt takes to move a column on; adapt it to the speed you
// like.
constexpr uint16_t kMillisecondsPerColumn{80u};

constexpr uint32_t kMillisecondsPerMinute{60000uL};
constexpr uint32_t kMinutesPerHour{60u};
constexpr uint32_t kMinutesPerDay{24u * kMinutesPerHour};

namespace {

// Timer1 calls its Update() 800 times a second from Start() on, a layer each:
// 100 frames a second.
ledcube::LedCube<kDataPin, kClockPin, kStoragePin, ledcube::Timer<1>> cube;
ledcube::Player<ledcube::CirclingTime> player;

// The minute of the day, from 0 at midnight, and when it began.
uint32_t minute_of_day{(kStartHours * kMinutesPerHour) + kStartMinutes};
uint32_t minute_began{0u};

// Counts the minute on once it has passed: by the difference of millis(),
// which stays right when millis() overflows after 49 days.
void CountMinutes() {
  uint32_t const now{millis()};
  if ((now - minute_began) >= kMillisecondsPerMinute) {
    minute_began += kMillisecondsPerMinute;
    minute_of_day = (minute_of_day + 1u) % kMinutesPerDay;
  }
}

ledcube::TimeOfDay Now() {
  return ledcube::TimeOfDay{
      static_cast<uint8_t>(minute_of_day / kMinutesPerHour),
      static_cast<uint8_t>(minute_of_day % kMinutesPerHour)};
}

}  // namespace

void setup() {
  cube.Begin();
  // Cannot fail: the cube is ready after Begin(), and Timer1 not yet running.
  utl::Discard(cube.Start());
}

void loop() {
  CountMinutes();
  // At the start, and once the time has gone round: the time of now.
  if (player.IsDone()) {
    player.Start<ledcube::CirclingTime>(Now(), kMillisecondsPerColumn);
  }
  // Refused while the frame drawn before waits to be shown: the time is
  // drawn again at the next call, a column on by then.
  utl::Discard(player.Update(cube, millis()));
}

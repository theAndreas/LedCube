// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// Checks the library on the board, or in simavr through tools/self_check.sh,
// where the board differs from the host: the tables read from flash, the port
// registers of the ATmega328P, and the cube's arithmetic in an int of 16 bits.
// It prints one line per check and the number of checks that failed;
// SelfCheck.expected is what a correct run prints.

#include <Arduino.h>
#include <LedCube.h>
#include <avr/interrupt.h>
#include <avr/io.h>
#include <avr/pgmspace.h>
#include <avr/sleep.h>
#include <stdint.h>
#include <utl/bit.h>

#include "ledcube/attributes.h"
#include "ledcube/font/8x8_horizontal_LSB_1.h"
#include "ledcube/font/Sprite.h"

namespace {

// The pins of the chain, as the Demo's: bits 5, 3 and 4 of port B of an
// ATmega328P.
constexpr uint8_t kDataPin{13};
constexpr uint8_t kClockPin{11};
constexpr uint8_t kStoragePin{12};
constexpr uint8_t kChainPins{0x38u};
constexpr uint8_t kClockPins{0x18u};

using Cube = ledcube::LedCube<kDataPin, kClockPin, kStoragePin>;

Cube cube;
ledcube::Transformation<Cube> transformation{cube};
uint8_t failed{0};

// Prints "pass" or "FAIL" and what was checked, and counts a failure.
void Check(bool passed, __FlashStringHelper const* what) {
  if (!passed) {
    ++failed;
  }
  Serial.print(passed ? F("pass ") : F("FAIL "));
  Serial.println(what);
}

// Shows the frame drawn since the last: marks it ready and its time elapsed,
// and runs the tasks of the eight layers and the one that swaps the frames.
void ShowNextFrame() {
  // Neither can fail: the cube runs since setup() started it.
  ledcube::Discard(cube.SetNextFrameReady());
  ledcube::Discard(cube.SetNextFrameTimeElapsed());
  for (uint8_t i{0}; i < 9; i++) {
    cube.Update();
  }
}

}  // namespace

void setup() {
  Serial.begin(115200);

  // volatile, so that the board reads the tables, not the compiler.
  uint8_t const volatile letter{0x41};
  Check(pgm_read_byte(&ledcube::kFont[letter][1]) == 0x1E,
        F("kFont reads a row of 'A' from flash"));
  uint8_t const volatile last{0xFE};
  Check(pgm_read_byte(&ledcube::kFont[last][2]) == 0x3C,
        F("kFont reads a row of its last glyph but one from flash"));
  uint8_t const volatile sprite{0x41 - 0x20};
  Check(pgm_read_byte(&ledcube::kSpriteTable[sprite][2]) == 0x7E,
        F("kSpriteTable reads a column of 'A' from flash"));

  cube.Begin();
  Check(utl::Bit<uint8_t>::ReadBitGroup(DDRB, kChainPins) == kChainPins,
        F("Begin makes the pins of the chain outputs of port B"));

  // Cannot fail: the cube is ready after Begin().
  ledcube::Discard(cube.Start());
  cube.Update();
  Check(utl::Bit<uint8_t>::ReadBitGroup(PORTB, kClockPins) == 0u,
        F("Update leaves both clocks low"));

  // Neither can fail: the voxels lie within the cube.
  uint8_t const volatile x{3};
  ledcube::Discard(cube.SetVoxel(x, 1, 0));
  ShowNextFrame();
  bool lit{false};
  ledcube::Discard(cube.GetVoxel(x, 1, 0, &lit));
  Check(lit, F("LedCube shows the voxel it is given"));

  cube.SetVoxelFast(0, 0, 3);
  ShowNextFrame();
  // Cannot fail: the axis, the direction and the circle are named.
  ledcube::Discard(transformation.ShiftCircle(
      ledcube::Axis::kX, ledcube::RotationDirection::kClockwise, 1));
  ShowNextFrame();
  bool const moved{(cube.GetVoxelFast(0, 0, 2) == 1u) &&
                   (cube.GetVoxelFast(0, 0, 3) == 0u)};
  Check(moved, F("ShiftCircle turns a circle about X"));

  Serial.print(F("failed: "));
  Serial.println(failed);
  Serial.flush();

  // Sleeping with interrupts off ends simavr; on a board it just stops.
  cli();
  sleep_cpu();
}

void loop() {}

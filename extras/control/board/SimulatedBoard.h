// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// The firmware of extras/firmware/ on the host, as the control program runs
// it in place of a board.

#ifndef LEDCUBE_EXTRAS_CONTROL_BOARD_SIMULATEDBOARD_H_
#define LEDCUBE_EXTRAS_CONTROL_BOARD_SIMULATEDBOARD_H_

#include <stdint.h>

#include <memory>
#include <string>
#include <string_view>

#include "ledcube/Frame.h"

namespace control {

/*
 * The firmware on the host as on the Mega: its show, its messages and its
 * settings in the EEPROM, on a cube whose pins go through the model of the
 * 74HC595 chain into what Look() sees. It runs in a time of its own, which
 * Advance() moves on, and reads a message as its serial port would.
 *
 * It holds what firmware.ino holds, but the parts of the board: the noise of
 * an open pin is the seed handed to Begin(), and the free memory of message 8
 * is 0, as the host has no gap between the variables and the stack to
 * measure. Its globals are the mock's and the firmware's, mock_pins,
 * mock_eeprom and TheSettings(): one board at a time.
 *
 * What it runs lies in the source alone, behind a pointer: Show.h has every
 * effect of the library in it, which takes a compiler a minute or more and 3 GB
 * for each source that includes it.
 */
class SimulatedBoard {
 public:
  SimulatedBoard();
  SimulatedBoard(SimulatedBoard const&) = delete;
  SimulatedBoard& operator=(SimulatedBoard const&) & = delete;
  SimulatedBoard(SimulatedBoard&&) noexcept = delete;
  SimulatedBoard& operator=(SimulatedBoard&&) & noexcept = delete;
  // In the source, where the Firmware it deletes is complete.
  ~SimulatedBoard();

  /*
   * Starts the board as after a reset, as setup() of firmware.ino does, with
   * `seed` in place of the noise of the open pin: the settings and the
   * brightness as at power-on, then those the EEPROM keeps. Once for a board:
   * a reset is a new one, as the show and the messages start with it.
   */
  void Begin(uint32_t seed);

  /*
   * Reads `line`, ended by LF, as the serial port hands it over, and returns
   * the answer, a line ended by CR LF. Where `line` holds an LF of its own,
   * the board reads the line up to it, and the rest is dropped.
   */
  std::string Send(std::string_view line);

  // Runs the board on by `milliseconds`, as Simulation::Advance(), each
  // millisecond as loop() of firmware.ino.
  void Advance(uint32_t milliseconds);

  // The time the board ran, as millis() gives it: an advance that completes no
  // refresh leaves it.
  [[nodiscard]] uint32_t now() const;

  // Returns what the cube lit since the last look, and starts over: every
  // layer only where a refresh ran since, as now() tells.
  ledcube::Frame Look();

  // The brightness of message 2, by which a look is drawn.
  [[nodiscard]] uint8_t brightness() const;

 private:
  // The cube with what firmware.ino makes of the board.
  struct Firmware;

  // M-1: on the heap, as its size is known in the source alone; the program
  // runs on a PC, and std::unique_ptr deletes it.
  std::unique_ptr<Firmware> firmware_;
};

}  // namespace control

#endif  // LEDCUBE_EXTRAS_CONTROL_BOARD_SIMULATEDBOARD_H_

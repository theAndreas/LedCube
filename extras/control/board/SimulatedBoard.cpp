// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "extras/control/board/SimulatedBoard.h"

#include <Utl.h>
#include <stdint.h>
#include <utl/attributes.h>
#include <utl/command/command_answer.h>
#include <utl/command/command_reader.h>
#include <utl/function_ref.h>

#include <memory>
#include <string>
#include <string_view>

#include "Arduino.h"
#include "extras/control/board/LineInput.h"
#include "extras/firmware/src/EepromStorage.h"
#include "extras/firmware/src/Messages.h"
#include "extras/firmware/src/Persistence.h"
#include "extras/firmware/src/Settings.h"
#include "extras/firmware/src/Show.h"
#include "ledcube/Frame.h"
#include "ledcube/effect/random.h"
#include "sim/DimmingTimer.h"
#include "sim/Simulation.h"

namespace control {

struct SimulatedBoard::Firmware {
  // The pins of the firmware: SER and SRCLK those of the SPI, RCLK at SS.
  using CubeSimulation =
      ledcube::sim::Simulation<MOSI, SCK, SS, ledcube::sim::DimmingTimer>;
  using Show = firmware::Show<CubeSimulation::Cube>;
  using Persistence = firmware::Persistence<Show, firmware::EepromStorage>;

  CubeSimulation simulation;
  Show show{simulation.cube()};
  firmware::EepromStorage storage;
  Persistence persistence{show, storage};
  firmware::Messages<Show, Persistence> messages{show, persistence};
  utl::CommandReader<firmware::kLineLength> reader;
};

SimulatedBoard::SimulatedBoard() : firmware_{std::make_unique<Firmware>()} {}

SimulatedBoard::~SimulatedBoard() = default;

void SimulatedBoard::Begin(uint32_t seed) {
  // What a reset gives back, which a board before left behind in the globals.
  firmware::TheSettings() = firmware::kDefaultSettings;
  ledcube::sim::DimmingTimer::SetBrightness(
      ledcube::sim::DimmingTimer::kMaxBrightness);
  ledcube::SeedEffects(seed);
  firmware_->simulation.cube().Begin();
  // Cannot fail: the cube is ready after Begin().
  utl::Discard(firmware_->simulation.cube().Start());
  firmware_->show.Begin();
  firmware_->persistence.Load(seed);
}

std::string SimulatedBoard::Send(std::string_view line) {
  std::string received{line};
  received += '\n';
  LineInput input{received};
  std::string answered;
  if (firmware_->reader.Read(input)) {
    // Named, as the answer refers to it to the end.
    auto const put{[&answered](char c) { answered += c; }};
    utl::CommandAnswer answer{utl::function_ref<void(char)>{put}};
    firmware::Readings const readings{firmware_->simulation.now(), 0u};
    firmware_->messages.Handle(firmware_->reader.line(),
                               firmware_->reader.IsTooLong(), readings, answer);
  }
  return answered;
}

void SimulatedBoard::Advance(uint32_t milliseconds) {
  firmware_->simulation.Advance(milliseconds, [this](uint32_t now) {
    // Refused while the frame drawn before waits to be shown: drawn again at
    // the next millisecond.
    utl::Discard(firmware_->show.Update(now));
    firmware_->persistence.Update(now);
  });
}

uint32_t SimulatedBoard::now() const { return firmware_->simulation.now(); }

ledcube::Frame SimulatedBoard::Look() { return firmware_->simulation.Look(); }

uint8_t SimulatedBoard::brightness() const {
  return firmware_->show.brightness();
}

}  // namespace control

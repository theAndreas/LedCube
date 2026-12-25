// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "extras/control/board/SimulatedBoard.h"

#include <Utl.h>
#include <stdint.h>
#include <utl/attributes.h>
#include <utl/command/command_answer.h>
#include <utl/function_ref.h>

#include <string>
#include <string_view>

#include "extras/control/board/LineInput.h"
#include "extras/firmware/src/Messages.h"
#include "extras/firmware/src/Settings.h"
#include "ledcube/effect/random.h"
#include "sim/DimmingTimer.h"

namespace control {

void SimulatedBoard::Begin(uint32_t seed) {
  // What a reset gives back, which a board before left behind in the globals.
  firmware::TheSettings() = firmware::kDefaultSettings;
  ledcube::sim::DimmingTimer::SetBrightness(
      ledcube::sim::DimmingTimer::kMaxBrightness);
  ledcube::SeedEffects(seed);
  simulation_.cube().Begin();
  // Cannot fail: the cube is ready after Begin().
  utl::Discard(simulation_.cube().Start());
  show_.Begin();
  persistence_.Load(seed);
}

std::string SimulatedBoard::Send(std::string_view line) {
  std::string received{line};
  received += '\n';
  LineInput input{received};
  std::string answered;
  if (reader_.Read(input)) {
    // Named, as the answer refers to it to the end.
    auto const put{[&answered](char c) { answered += c; }};
    utl::CommandAnswer answer{utl::function_ref<void(char)>{put}};
    firmware::Readings const readings{simulation_.now(), 0u};
    messages_.Handle(reader_.line(), reader_.IsTooLong(), readings, answer);
  }
  return answered;
}

void SimulatedBoard::Advance(uint32_t milliseconds) {
  simulation_.Advance(milliseconds, [this](uint32_t now) {
    // Refused while the frame drawn before waits to be shown: drawn again at
    // the next millisecond.
    utl::Discard(show_.Update(now));
    persistence_.Update(now);
  });
}

}  // namespace control

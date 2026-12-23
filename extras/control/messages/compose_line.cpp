// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "extras/control/messages/compose_line.h"

#include <stdint.h>

#include <string>
#include <vector>

namespace control {

std::string ComposeLine(uint8_t number,
                        std::vector<ChosenOption> const& options) {
  std::string line{std::to_string(number)};
  for (ChosenOption const& option : options) {
    line += " -";
    line += option.letter;
    line += option.value;
  }
  return line;
}

}  // namespace control

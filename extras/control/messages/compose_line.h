// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// A message put together as the line the firmware reads.

#ifndef LEDCUBE_EXTRAS_CONTROL_MESSAGES_COMPOSE_LINE_H_
#define LEDCUBE_EXTRAS_CONTROL_MESSAGES_COMPOSE_LINE_H_

#include <stdint.h>

#include <string>
#include <vector>

namespace control {

// An option chosen for a message: its letter and its value, as typed or as
// the number of a name chosen.
struct ChosenOption {
  char letter;
  std::string value;
};

// Returns the line of message `number` with `options`, in their order: the
// number, then ` -<letter><value>` for each, without the line's end.
std::string ComposeLine(uint8_t number,
                        std::vector<ChosenOption> const& options);

}  // namespace control

#endif  // LEDCUBE_EXTRAS_CONTROL_MESSAGES_COMPOSE_LINE_H_

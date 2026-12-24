// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// A number of an answer, read from its text.

#ifndef LEDCUBE_EXTRAS_CONTROL_MESSAGES_TO_NUMBER_H_
#define LEDCUBE_EXTRAS_CONTROL_MESSAGES_TO_NUMBER_H_

#include <stdint.h>

#include <optional>
#include <string_view>

namespace control {

// Returns the number `text` is, if it is one of 16 bits and nothing else.
std::optional<uint16_t> ToNumber(std::string_view text);

}  // namespace control

#endif  // LEDCUBE_EXTRAS_CONTROL_MESSAGES_TO_NUMBER_H_

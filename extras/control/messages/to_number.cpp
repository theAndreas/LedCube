// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "extras/control/messages/to_number.h"

#include <stdint.h>
#include <utl/span.h>

#include <charconv>
#include <optional>
#include <string_view>
#include <system_error>

namespace control {

std::optional<uint16_t> ToNumber(std::string_view text) {
  utl::span<char const> const chars{text.data(), text.size()};
  uint16_t number{0u};
  std::from_chars_result const read{
      std::from_chars(chars.begin(), chars.end(), number)};
  bool const whole{(read.ec == std::errc{}) && (read.ptr == chars.end())};
  if (!whole) {
    return std::nullopt;
  }
  return number;
}

}  // namespace control

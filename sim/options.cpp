// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "sim/options.h"

#include <stdint.h>
#include <utl/span.h>

#include <charconv>
#include <optional>
#include <string_view>
#include <system_error>

namespace ledcube::sim {

namespace {

constexpr std::string_view kSeedOption{"--seed"};

// Returns `text` as a number of 32 bits, if it is one and nothing else: no
// sign, as from_chars() takes none for an unsigned type.
std::optional<uint32_t> ToNumber(std::string_view text) {
  utl::span<char const> const chars{text.data(), text.size()};
  uint32_t number{0u};
  std::from_chars_result const result{
      std::from_chars(chars.begin(), chars.end(), number)};
  bool const whole{(result.ec == std::errc{}) && (result.ptr == chars.end())};
  return whole ? std::optional<uint32_t>{number} : std::nullopt;
}

}  // namespace

std::optional<uint32_t> ReadSeed(utl::span<char const* const> arguments,
                                 uint32_t otherwise) {
  if (arguments.size() == 1u) {
    return otherwise;
  }
  bool const seed_option{(arguments.size() == 3u) &&
                         (arguments[1] == kSeedOption)};
  return seed_option ? ToNumber(arguments[2]) : std::nullopt;
}

}  // namespace ledcube::sim

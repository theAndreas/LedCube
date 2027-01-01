// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "sim/options.h"

#include <stdint.h>
#include <utl/charconv.h>
#include <utl/result.h>
#include <utl/span.h>

#include <optional>
#include <string_view>

namespace ledcube::sim {

namespace {

constexpr std::string_view kSeedOption{"--seed"};

}  // namespace

std::optional<uint32_t> ReadSeed(utl::span<char const* const> arguments,
                                 uint32_t otherwise) {
  if (arguments.size() == 1u) {
    return otherwise;
  }
  bool const seed_option{(arguments.size() == 3u) &&
                         (arguments[1] == kSeedOption)};
  if (!seed_option) {
    return std::nullopt;
  }
  utl::Result<uint32_t> const seed{utl::ParseNumber<uint32_t>(arguments[2])};
  return seed.IsOk() ? std::optional<uint32_t>{seed.value()} : std::nullopt;
}

}  // namespace ledcube::sim

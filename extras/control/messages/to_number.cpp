// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "extras/control/messages/to_number.h"

#include <stdint.h>
#include <utl/charconv.h>
#include <utl/result.h>
#include <utl/string_view.h>

#include <optional>
#include <string_view>

namespace control {

std::optional<uint16_t> ToNumber(std::string_view text) {
  utl::Result<uint16_t> const number{
      utl::ParseNumber<uint16_t>(utl::string_view{text.data(), text.size()})};
  if (!number.IsOk()) {
    return std::nullopt;
  }
  return number.value();
}

}  // namespace control

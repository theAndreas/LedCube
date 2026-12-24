// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "extras/control/serial/SerialBoard.h"

#include <stdint.h>

#include <optional>
#include <string>
#include <system_error>
#include <utility>

#include "extras/control/serial/MessageLink.h"

namespace control {

std::error_code SerialBoard::Open(std::string const& path, uint32_t now) {
  link_ = MessageLink{now};
  return port_.Open(path);
}

void SerialBoard::Queue(Request request) { link_.Queue(std::move(request)); }

std::optional<Exchange> SerialBoard::Poll(uint32_t now) {
  std::optional<std::string> const received{port_.Read()};
  if (!received.has_value()) {
    return std::nullopt;
  }
  link_.Receive(*received);
  std::optional<Exchange> exchange{link_.TakeExchange(now)};
  std::string const line{link_.TakeBytes(now)};
  if (!line.empty()) {
    port_.Write(line);
  }
  return exchange;
}

}  // namespace control

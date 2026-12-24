// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "extras/control/serial/MessageLink.h"

#include <stddef.h>
#include <stdint.h>

#include <algorithm>
#include <optional>
#include <string>
#include <string_view>
#include <utility>

namespace control {

namespace {

constexpr uint32_t kMillisecondsToStart{2000u};
constexpr uint32_t kMillisecondsToAnswer{1000u};

}  // namespace

void MessageLink::Queue(Request request) {
  std::string& line{request.line};
  line.erase(std::min(line.find('\n'), line.size()));
  requests_.push_back(std::move(request));
}

void MessageLink::Receive(std::string_view bytes) {
  if (is_waiting_) {
    received_ += bytes;
  }
}

std::optional<Exchange> MessageLink::TakeExchange(uint32_t now) {
  if (!is_waiting_) {
    return std::nullopt;
  }
  size_t const end{received_.find('\n')};
  bool const is_answered{end != std::string::npos};
  bool const is_late{(now - sent_at_) >= kMillisecondsToAnswer};
  if (!is_answered && !is_late) {
    return std::nullopt;
  }
  Exchange exchange{std::move(requests_.front()), std::nullopt};
  if (is_answered) {
    std::string answer{received_.substr(0u, end)};
    if (!answer.empty() && (answer.back() == '\r')) {
      answer.pop_back();
    }
    exchange.answer = std::move(answer);
  }
  requests_.pop_front();
  received_.clear();
  is_waiting_ = false;
  return exchange;
}

std::string MessageLink::TakeBytes(uint32_t now) {
  if (is_waiting_ || requests_.empty() || !HasStarted(now)) {
    return "";
  }
  is_waiting_ = true;
  sent_at_ = now;
  return requests_.front().line + '\n';
}

// Kept once true, as the clock comes round to the time of the opening again.
bool MessageLink::HasStarted(uint32_t now) {
  has_started_ = has_started_ || ((now - opened_at_) >= kMillisecondsToStart);
  return has_started_;
}

}  // namespace control

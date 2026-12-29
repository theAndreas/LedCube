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

#include "extras/control/messages/to_number.h"
#include "extras/firmware/src/Settings.h"

namespace control {

namespace {

constexpr uint32_t kMillisecondsToStart{2000u};
// Twice what the action save takes at most to write the EEPROM, the longest a
// board is silent.
constexpr uint32_t kMillisecondsToAnswer{2000u};
// One more than the firmware reads, so that it finds the line too long.
constexpr size_t kMostSent{firmware::kLineLength + 1u};

// The number a line begins with; none where it begins with none, as an error
// of a line that names no message.
std::optional<uint16_t> LeadingNumber(std::string_view line) {
  return ToNumber(line.substr(0u, line.find(' ')));
}

// Whether `answer` names another message than the one `asked`.
bool IsOfAnother(std::string_view answer, std::optional<uint16_t> asked) {
  std::optional<uint16_t> const answered{LeadingNumber(answer)};
  return answered.has_value() && asked.has_value() && (*answered != *asked);
}

}  // namespace

void MessageLink::Queue(Request request) {
  std::string& line{request.line};
  line.erase(std::min(line.find('\n'), line.size()));
  requests_.push_back(std::move(request));
}

void MessageLink::Receive(std::string_view bytes) {
  std::string_view rest{bytes};
  if (is_skipping_) {
    size_t const end{rest.find('\n')};
    if (end == std::string_view::npos) {
      return;
    }
    rest.remove_prefix(end + 1u);
    is_skipping_ = false;
  }
  if (is_waiting_) {
    received_ += rest;
  }
}

std::optional<Exchange> MessageLink::TakeExchange(uint32_t now) {
  if (!is_waiting_) {
    return std::nullopt;
  }
  std::optional<std::string> answer{TakeAnswer()};
  bool const is_late{(now - sent_at_) >= kMillisecondsToAnswer};
  if (!answer.has_value() && !is_late) {
    return std::nullopt;
  }
  // What is left without an answer is a line cut by the end of its time.
  is_skipping_ = !answer.has_value() && !received_.empty();
  Exchange exchange{TakeFirst()};
  exchange.answer = std::move(answer);
  return exchange;
}

std::optional<Exchange> MessageLink::GiveUp() {
  if (requests_.empty()) {
    return std::nullopt;
  }
  return TakeFirst();
}

std::string MessageLink::TakeBytes(uint32_t now) {
  if (is_waiting_ || requests_.empty() || !HasStarted(now)) {
    return "";
  }
  is_waiting_ = true;
  sent_at_ = now;
  std::string bytes{requests_.front().line.substr(0u, kMostSent)};
  bytes += '\n';
  return bytes;
}

// Kept once true, as the clock comes round to the time of the opening again.
bool MessageLink::HasStarted(uint32_t now) {
  has_started_ = has_started_ || ((now - opened_at_) >= kMillisecondsToStart);
  return has_started_;
}

// Takes the lines received up to the one that answers the request sent.
std::optional<std::string> MessageLink::TakeAnswer() {
  std::optional<uint16_t> const asked{LeadingNumber(requests_.front().line)};
  size_t end{received_.find('\n')};
  while (end != std::string::npos) {
    std::string line{received_.substr(0u, end)};
    received_.erase(0u, end + 1u);
    if (!line.empty() && (line.back() == '\r')) {
      line.pop_back();
    }
    if (!IsOfAnother(line, asked)) {
      return line;
    }
    end = received_.find('\n');
  }
  return std::nullopt;
}

// Ends the first request, of which there has to be one, without an answer.
Exchange MessageLink::TakeFirst() {
  Exchange exchange{std::move(requests_.front()), std::nullopt};
  requests_.pop_front();
  received_.clear();
  is_waiting_ = false;
  return exchange;
}

}  // namespace control

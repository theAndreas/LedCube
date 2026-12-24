// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "extras/control/serial/QuestionRound.h"

#include <stddef.h>
#include <stdint.h>

#include <optional>

namespace control {

namespace {

constexpr uint32_t kMillisecondsPerRound{1000u};

}  // namespace

void QuestionRound::Restart(uint32_t now) {
  started_at_ = now;
  next_ = 0u;
}

std::optional<size_t> QuestionRound::TakeNext(uint32_t now, bool is_idle) {
  bool const is_through{next_ >= count_};
  if (is_through && ((now - started_at_) >= kMillisecondsPerRound)) {
    Restart(now);
  }
  if (!is_idle || (next_ >= count_)) {
    return std::nullopt;
  }
  size_t const question{next_};
  ++next_;
  return question;
}

}  // namespace control

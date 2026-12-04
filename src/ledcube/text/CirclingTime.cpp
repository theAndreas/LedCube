// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/text/CirclingTime.h"

#include <stdint.h>
#include <utl/string_view.h>

#include "ledcube/Frame.h"
#include "ledcube/text/TimeOfDay.h"
#include "ledcube/text/ring.h"

namespace ledcube {
namespace {

constexpr uint8_t kHoursPerDay{24u};
constexpr uint8_t kMinutesPerHour{60u};
constexpr uint8_t kDecimalBase{10u};

// The digit of `value`, 0 to 9. Utl's to_chars() writes a number without
// its leading zero, which the time needs; a digit of its own is shorter.
char Digit(uint8_t value) { return static_cast<char>('0' + value); }

char Tens(uint8_t value) {
  return Digit(static_cast<uint8_t>(value / kDecimalBase));
}

char Ones(uint8_t value) {
  return Digit(static_cast<uint8_t>(value % kDecimalBase));
}

bool IsWithinTheDay(TimeOfDay time) {
  return (time.hours < kHoursPerDay) && (time.minutes < kMinutesPerHour);
}

}  // namespace

CirclingTime::CirclingTime(TimeOfDay time, uint16_t milliseconds_per_column)
    : text_{Write(time)},
      on_track_{View()},
      milliseconds_per_column_{milliseconds_per_column} {}

void CirclingTime::Step() {
  // Each phase named, no default, so that the compiler reports one added
  // (T-15); phase_ is private and set to a named phase alone.
  switch (phase_) {  // GCOVR_EXCL_BR_LINE: none but a named phase
    case Phase::kRunning:
      StepRunning();
      break;
    case Phase::kDone:
      break;  // stays dark
  }
}

void CirclingTime::Draw(Frame& frame) const {
  frame.ClearVoxels();
  on_track_.Draw(frame, View(), internal::kRing);
}

bool CirclingTime::IsDone() const { return phase_ == Phase::kDone; }

uint16_t CirclingTime::GetMillisecondsPerStep() const {
  return milliseconds_per_column_;
}

CirclingTime::Text CirclingTime::Write(TimeOfDay time) {
  Text text{{'-', '-', ':', '-', '-'}};
  if (IsWithinTheDay(time)) {
    text = Text{{Tens(time.hours), Ones(time.hours), ':', Tens(time.minutes),
                 Ones(time.minutes)}};
  }
  return text;
}

utl::string_view CirclingTime::View() const {
  return utl::string_view{text_.data(), text_.size()};
}

void CirclingTime::StepRunning() {
  on_track_.Step(View(), internal::kRing);
  if (on_track_.HasLeft(internal::kRing)) {
    EnterDone();
  }
}

void CirclingTime::EnterDone() { phase_ = Phase::kDone; }

}  // namespace ledcube

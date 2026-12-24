// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// When the panel asks a board for its values.

#ifndef LEDCUBE_EXTRAS_CONTROL_SERIAL_QUESTIONROUND_H_
#define LEDCUBE_EXTRAS_CONTROL_SERIAL_QUESTIONROUND_H_

#include <stddef.h>
#include <stdint.h>

#include <optional>

namespace control {

/*
 * The round of the questions the panel asks a board at a serial port, by their
 * index, a round each second. One goes out at a time and only while nothing
 * else is on its way, so that a message somebody sends waits for one answer at
 * most; and a round is through before the next begins, so that a slow board is
 * asked every question.
 */
class QuestionRound {
 public:
  // A round of `count` questions.
  explicit QuestionRound(size_t count) : count_{count} {}

  // Begins the round anew at `now`, in milliseconds, which may overflow.
  void Restart(uint32_t now);

  // Returns the question to ask now, if there is one; `is_idle` says whether
  // nothing is on its way to the board.
  std::optional<size_t> TakeNext(uint32_t now, bool is_idle);

 private:
  size_t count_;
  size_t next_{0u};
  uint32_t started_at_{0u};
};

}  // namespace control

#endif  // LEDCUBE_EXTRAS_CONTROL_SERIAL_QUESTIONROUND_H_

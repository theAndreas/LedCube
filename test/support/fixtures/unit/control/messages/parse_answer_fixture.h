// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/control/messages/parse_answer_test.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_CONTROL_MESSAGES_PARSE_ANSWER_FIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_CONTROL_MESSAGES_PARSE_ANSWER_FIXTURE_H_

#include <string>
#include <vector>

#include "extras/control/messages/parse_answer.h"

namespace control {

using Parts = std::vector<std::string>;

// The parts of `answer` as text: `S=40` of a value, `!4:E` of an error.
inline Parts PartsOf(Answer const& answer) {
  Parts parts;
  for (AnswerPart const& part : answer.parts) {
    bool const error{part.kind == AnswerPartKind::kError};
    std::string text{error ? "!" : ""};
    text += error ? part.value : part.letter;
    text += error ? ':' : '=';
    text += error ? part.letter : part.value;
    parts.push_back(text);
  }
  return parts;
}

}  // namespace control

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_CONTROL_MESSAGES_PARSE_ANSWER_FIXTURE_H_

// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// An answer of the firmware taken apart into its message and its values.

#ifndef LEDCUBE_EXTRAS_CONTROL_MESSAGES_PARSE_ANSWER_H_
#define LEDCUBE_EXTRAS_CONTROL_MESSAGES_PARSE_ANSWER_H_

#include <stdint.h>

#include <string_view>
#include <vector>

#include "extras/control/messages/message_catalog.h"

namespace control {

// What a part of an answer is.
enum class AnswerPartKind : uint8_t {
  kValue,  // `<letter>=<value>`
  kError   // `Error=<code>`, or `Error=<code>:<letter>` for an option
};

/*
 * A part of an answer: of a value its letter and what it is, of an error the
 * letter of its option, empty where it is of none, and its code. The views are
 * into the line parsed.
 */
struct AnswerPart {
  AnswerPartKind kind;
  std::string_view letter;
  std::string_view value;
};

// An answer: its message, nullptr where an error stands alone or the line is no
// answer, and its parts in their order.
struct Answer {
  Message const* message;
  std::vector<AnswerPart> parts;
};

/*
 * Returns the parts of `line`, an answer without its line's end; none where it
 * is no answer, as one starts with the number of a message or is an error
 * alone. What is neither a value nor an error is left out. The value of a text
 * of the last option of a message runs to the end of the line, as the text of
 * message 5 may hold spaces.
 */
Answer ParseAnswer(std::string_view line);

}  // namespace control

#endif  // LEDCUBE_EXTRAS_CONTROL_MESSAGES_PARSE_ANSWER_H_

// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "extras/control/messages/parse_answer.h"

#include <stddef.h>
#include <stdint.h>

#include <optional>
#include <string_view>
#include <vector>

#include "extras/control/messages/message_catalog.h"
#include "extras/control/messages/to_number.h"

namespace control {

namespace {

constexpr std::string_view kErrorPrefix{"Error="};
constexpr char kTokenEnd{' '};
// A value, `<letter>=<value>`, has its `=` behind its letter.
constexpr size_t kValueEquals{1u};
// An error names its option behind a `:`.
constexpr char kOptionOfError{':'};

// The token at the start of `text`, up to its first space.
std::string_view FirstToken(std::string_view text) {
  return text.substr(0u, text.find(kTokenEnd));
}

// What follows the token at the start of `text` and its space.
std::string_view AfterFirstToken(std::string_view text) {
  size_t const end{text.find(kTokenEnd)};
  if (end == std::string_view::npos) {
    return std::string_view{};
  }
  return text.substr(end + 1u);
}

bool IsError(std::string_view token) {
  return token.substr(0u, kErrorPrefix.size()) == kErrorPrefix;
}

bool IsValue(std::string_view token) {
  return (token.size() > kValueEquals) && (token[kValueEquals] == '=');
}

// The error of `token`, `Error=<code>` or `Error=<code>:<letter>`.
AnswerPart ToError(std::string_view token) {
  std::string_view const error{token.substr(kErrorPrefix.size())};
  size_t const colon{error.find(kOptionOfError)};
  std::string_view const letter{(colon == std::string_view::npos)
                                    ? std::string_view{}
                                    : error.substr(colon + 1u)};
  return AnswerPart{AnswerPartKind::kError, letter, error.substr(0u, colon)};
}

AnswerPart ToValue(std::string_view token) {
  return AnswerPart{AnswerPartKind::kValue, token.substr(0u, kValueEquals),
                    token.substr(kValueEquals + 1u)};
}

// Whether `token` is a text of the last option of `message`, as of message 5,
// which the firmware answers last, and so runs to the end of the line.
bool RunsToTheEnd(Message const& message, std::string_view token) {
  Option const* const option{message_catalog::FindOption(message, token[0])};
  bool const last{(option != nullptr) && (option == &message.options.back())};
  return last && (option->argument == Argument::kText);
}

// The message of the number `line` starts with, or nullptr without one.
Message const* MessageOf(std::string_view line) {
  std::optional<uint16_t> const number{ToNumber(FirstToken(line))};
  bool const of_a_byte{number.has_value() && (*number <= UINT8_MAX)};
  return of_a_byte ? message_catalog::FindMessage(static_cast<uint8_t>(*number))
                   : nullptr;
}

// The parts of `values`, the answer of `message` behind its number.
std::vector<AnswerPart> ToParts(Message const& message,
                                std::string_view values) {
  std::vector<AnswerPart> parts;
  std::string_view rest{values};
  while (!rest.empty()) {
    std::string_view token{FirstToken(rest)};
    if (IsError(token)) {
      parts.push_back(ToError(token));
    } else if (IsValue(token)) {
      // A text holds the rest of the line, its spaces among it.
      token = RunsToTheEnd(message, token) ? rest : token;
      parts.push_back(ToValue(token));
    } else {
      // Neither: left out.
    }
    rest = (token.size() == rest.size()) ? std::string_view{}
                                         : AfterFirstToken(rest);
  }
  return parts;
}

}  // namespace

Answer ParseAnswer(std::string_view line) {
  if (IsError(line)) {
    return Answer{nullptr, {ToError(FirstToken(line))}};
  }
  Message const* const message{MessageOf(line)};
  if (message == nullptr) {
    return Answer{nullptr, {}};
  }
  return Answer{message, ToParts(*message, AfterFirstToken(line))};
}

}  // namespace control

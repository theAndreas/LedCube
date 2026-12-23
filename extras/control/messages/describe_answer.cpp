// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "extras/control/messages/describe_answer.h"

#include <stddef.h>
#include <stdint.h>
#include <utl/array.h>

#include <optional>
#include <string>
#include <string_view>

#include "extras/control/messages/message_catalog.h"
#include "extras/control/messages/parse_answer.h"
#include "extras/control/messages/to_number.h"

namespace control {

namespace {

// Under the raw answer the message, and under the message each value.
constexpr std::string_view kMessageIndent{"   "};
constexpr std::string_view kValueIndent{"      "};
constexpr std::string_view kEquals{" = "};

// The names of utl::CommandError, by the codes the firmware answers.
constexpr utl::array<std::string_view, 6> kErrorNames{
    {"No error", "Line too long", "Unknown message", "Unknown option",
     "Out of range", "No digit"}};

// The name of an error's code, or an empty view where it has none.
std::string_view ErrorName(std::string_view code) {
  std::optional<uint16_t> const number{ToNumber(code)};
  size_t const index{number.value_or(kErrorNames.size())};
  return (index < kErrorNames.size()) ? kErrorNames[index] : std::string_view{};
}

// A value as answered, the label it is shown by, and its name, if it has one.
struct Field {
  std::string_view label;
  std::string_view name;
  std::string_view value;
};

// `<label> = <name> (<value>)` on a line of its own, or `<label> = <value>`
// where the value has no name.
std::string Line(std::string_view indent, Field const& field) {
  std::string line{indent};
  line += field.label;
  line += kEquals;
  if (field.name.empty()) {
    line += field.value;
  } else {
    line += field.name;
    line += " (";
    line += field.value;
    line += ')';
  }
  line += '\n';
  return line;
}

// The lines of an error: its code, and its option where it is of one.
std::string DescribeError(AnswerPart const& error, std::string_view indent) {
  std::string described{
      Line(indent, Field{"Error", ErrorName(error.value), error.value})};
  if (!error.letter.empty()) {
    described += Line(indent, Field{"Option", {}, error.letter});
  }
  return described;
}

// The line of a value of `message`; a letter it has no option of as it came.
std::string DescribeValue(Message const& message, AnswerPart const& part) {
  Option const* const option{
      message_catalog::FindOption(message, part.letter.front())};
  if (option == nullptr) {
    std::string line{kValueIndent};
    line += part.letter;
    line += '=';
    line += part.value;
    line += '\n';
    return line;
  }
  std::string_view const name{
      message_catalog::FindValueName(*option, part.value)};
  return Line(kValueIndent, Field{option->label, name, part.value});
}

}  // namespace

std::string DescribeAnswer(std::string_view line) {
  Answer const answer{ParseAnswer(line)};
  if (answer.parts.empty()) {
    return std::string{};
  }
  if (answer.message == nullptr) {
    return DescribeError(answer.parts.front(), kMessageIndent);
  }
  std::string described{kMessageIndent};
  described += answer.message->label;
  described += '\n';
  for (AnswerPart const& part : answer.parts) {
    described += (part.kind == AnswerPartKind::kError)
                     ? DescribeError(part, kValueIndent)
                     : DescribeValue(*answer.message, part);
  }
  return described;
}

}  // namespace control

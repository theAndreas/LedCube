// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "extras/control/messages/describe_answer.h"

#include <stddef.h>
#include <stdint.h>
#include <utl/array.h>
#include <utl/span.h>

#include <charconv>
#include <optional>
#include <string>
#include <string_view>
#include <system_error>

#include "extras/control/messages/message_catalog.h"

namespace control {

namespace {

// Under the raw answer the message, and under the message each value.
constexpr std::string_view kMessageIndent{"   "};
constexpr std::string_view kValueIndent{"      "};
constexpr std::string_view kEquals{" = "};
constexpr std::string_view kErrorPrefix{"Error="};
constexpr char kTokenEnd{' '};
// A value, `<letter>=<value>`, has its `=` behind its letter.
constexpr size_t kValueEquals{1u};
// An error names its option behind a `:`.
constexpr char kOptionOfError{':'};

// The names of utl::CommandError, by the codes the firmware answers.
constexpr utl::array<std::string_view, 6> kErrorNames{
    {"No error", "Line too long", "Unknown message", "Unknown option",
     "Out of range", "No digit"}};

// The number `text` is, if it is one of 16 bits and no more.
std::optional<uint16_t> ToNumber(std::string_view text) {
  utl::span<char const> const chars{text.data(), text.size()};
  uint16_t number{0u};
  std::from_chars_result const read{
      std::from_chars(chars.begin(), chars.end(), number)};
  bool const whole{(read.ec == std::errc{}) && (read.ptr == chars.end())};
  if (!whole) {
    return std::nullopt;
  }
  return number;
}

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

// A value as answered, and the label it is shown by.
struct Field {
  std::string_view label;
  std::string_view value;
};

// Where the lines of an error stand: under the message, or under the raw
// answer where it stands alone.
enum class Level : uint8_t { kValue, kMessage };

// `<label> = <name> (<value>)` where `names` has one for the value from
// `minimum` on, else `<label> = <value>`.
std::string Named(Field field, utl::span<std::string_view const> names,
                  uint16_t minimum) {
  std::string_view const value{field.value};
  std::string named{field.label};
  named += kEquals;
  std::optional<uint16_t> const number{ToNumber(value)};
  bool const from_minimum{number.has_value() && (*number >= minimum)};
  size_t const index{from_minimum ? static_cast<size_t>(*number - minimum)
                                  : names.size()};
  if (index < names.size()) {
    named += names[index];
    named += " (";
    named += value;
    named += ')';
  } else {
    named += value;
  }
  return named;
}

// The lines of an error, `<code>` or `<code>:<letter>` behind its prefix.
std::string DescribeError(std::string_view error, Level level) {
  std::string_view const indent{(level == Level::kValue) ? kValueIndent
                                                         : kMessageIndent};
  size_t const colon{error.find(kOptionOfError)};
  std::string_view const code{error.substr(0u, colon)};
  std::string described{indent};
  described += Named(Field{"Error", code}, kErrorNames, 0u);
  described += '\n';
  if (colon != std::string_view::npos) {
    described += indent;
    described += "Option";
    described += kEquals;
    described += error.substr(colon + 1u);
    described += '\n';
  }
  return described;
}

bool IsError(std::string_view token) {
  return token.substr(0u, kErrorPrefix.size()) == kErrorPrefix;
}

bool IsValue(std::string_view token) {
  return (token.size() > kValueEquals) && (token[kValueEquals] == '=');
}

// The line of a value of `message`; a letter it has no option of as it came.
std::string DescribeValue(Message const& message, std::string_view value) {
  Option const* const option{message_catalog::FindOption(message, value[0])};
  if (option == nullptr) {
    return std::string{value};
  }
  return Named(Field{option->label, value.substr(kValueEquals + 1u)},
               option->value_names, option->minimum);
}

// Whether `token` is a text of the last option of `message`, as of message 5,
// which the firmware answers last, and so runs to the end of the line.
bool RunsToTheEnd(Message const& message, std::string_view token) {
  Option const* const option{message_catalog::FindOption(message, token[0])};
  bool const last{(option != nullptr) && (option == &message.options.back())};
  return last && (option->argument == Argument::kText);
}

// The lines of the values of `message` in `values`, the answer behind its
// number; the tokens that are neither a value nor an error left out.
std::string DescribeValues(Message const& message, std::string_view values) {
  std::string described;
  std::string_view rest{values};
  while (!rest.empty()) {
    std::string_view token{FirstToken(rest)};
    if (IsError(token)) {
      described +=
          DescribeError(token.substr(kErrorPrefix.size()), Level::kValue);
    } else if (IsValue(token)) {
      // A text holds the rest of the line, its spaces among it.
      token = RunsToTheEnd(message, token) ? rest : token;
      described += kValueIndent;
      described += DescribeValue(message, token);
      described += '\n';
    } else {
      // Neither: left to the raw answer above.
    }
    rest = (token.size() == rest.size()) ? std::string_view{}
                                         : AfterFirstToken(rest);
  }
  return described;
}

// The answer of a message, or an empty string where `line` starts with no
// number of one or holds no value.
std::string DescribeMessage(std::string_view line) {
  std::optional<uint16_t> const number{ToNumber(FirstToken(line))};
  bool const of_a_byte{number.has_value() && (*number <= UINT8_MAX)};
  Message const* const message{
      of_a_byte ? message_catalog::FindMessage(static_cast<uint8_t>(*number))
                : nullptr};
  if (message == nullptr) {
    return std::string{};
  }
  std::string const values{DescribeValues(*message, AfterFirstToken(line))};
  if (values.empty()) {
    return std::string{};
  }
  std::string described{kMessageIndent};
  described += message->label;
  described += '\n';
  return described + values;
}

}  // namespace

std::string DescribeAnswer(std::string_view line) {
  if (IsError(line)) {
    return DescribeError(FirstToken(line).substr(kErrorPrefix.size()),
                         Level::kMessage);
  }
  return DescribeMessage(line);
}

}  // namespace control

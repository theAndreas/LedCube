// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*
 * What the firmware's messages are called and which options they take, as
 * docs/serial-commands.md gives them, so that the control program offers them
 * by name and reads an answer back into names.
 */

#ifndef LEDCUBE_EXTRAS_CONTROL_MESSAGES_MESSAGE_CATALOG_H_
#define LEDCUBE_EXTRAS_CONTROL_MESSAGES_MESSAGE_CATALOG_H_

#include <stddef.h>
#include <stdint.h>
#include <utl/span.h>

#include <string_view>

namespace control {

// What an option's value is.
enum class Argument : uint8_t {
  kNumber,  // A number from `minimum` to `maximum`
  kText     // A text, to the end of its line in an answer
};

/*
 * An option of a message: its letter behind the `-`, the name the program
 * shows for it, its value, and the names of the values, from `minimum` on,
 * where it is one of several, as an effect. One only answered, as the
 * version of message 8, is not sent.
 */
struct Option {
  char letter;
  std::string_view label;
  Argument argument;
  uint16_t minimum;
  uint16_t maximum;
  utl::span<std::string_view const> value_names;
  bool answered_only;
};

// A message: its number, the name the program shows for it, and its options.
struct Message {
  uint8_t number;
  std::string_view label;
  utl::span<Option const> options;
};

/*
 * The messages of the firmware, by their numbers, as extras/firmware/src/
 * Messages.h reads them. The numbers and the counts of the effects and of the
 * kinds of text are the firmware's own; the letters, the bounds and the
 * names are written beside it, and test/multi_unit/control/ holds them to it.
 */
namespace message_catalog {

// The most options a message has, those of the voxel, for a window to hold a
// row for each.
inline constexpr size_t kMostOptions{4u};

// Returns the messages, in the order of their numbers.
utl::span<Message const> Messages();

// Returns the message of `number`, or nullptr where the firmware has none.
Message const* FindMessage(uint8_t number);

// Returns the option of `message` behind `letter`, or nullptr where it has
// none.
Option const* FindOption(Message const& message, char letter);

// Returns the name of `value`, a number as answered, among the values of
// `option`, or an empty view where it has none.
std::string_view FindValueName(Option const& option, std::string_view value);

}  // namespace message_catalog

}  // namespace control

#endif  // LEDCUBE_EXTRAS_CONTROL_MESSAGES_MESSAGE_CATALOG_H_

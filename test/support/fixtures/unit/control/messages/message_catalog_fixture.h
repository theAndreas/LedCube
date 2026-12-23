// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/control/messages/message_catalog_test.cpp
// share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_CONTROL_MESSAGES_MESSAGE_CATALOG_FIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_CONTROL_MESSAGES_MESSAGE_CATALOG_FIXTURE_H_

#include <stddef.h>
#include <stdint.h>
#include <utl/span.h>

#include <algorithm>
#include <string>
#include <vector>

#include "extras/control/messages/message_catalog.h"
#include "extras/firmware/src/Messages.h"
#include "extras/firmware/src/Settings.h"

namespace control {

using Numbers = std::vector<uint8_t>;

// The numbers of `messages`, in their order.
inline Numbers NumbersOf(utl::span<Message const> messages) {
  Numbers numbers;
  for (Message const& message : messages) {
    numbers.push_back(message.number);
  }
  return numbers;
}

// The most options a message of `messages` has.
inline size_t MostOptionsOf(utl::span<Message const> messages) {
  size_t most{0u};
  for (Message const& message : messages) {
    most = std::max(most, message.options.size());
  }
  return most;
}

// The letters of the options of `message`, in their order.
inline std::string LettersOf(Message const& message) {
  std::string letters;
  for (Option const& option : message.options) {
    letters += option.letter;
  }
  return letters;
}

// The option of message 3 that chooses the effect.
inline Option const& EffectOption() {
  return *message_catalog::FindOption(*message_catalog::FindMessage(3u), 'E');
}

}  // namespace control

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_CONTROL_MESSAGES_MESSAGE_CATALOG_FIXTURE_H_

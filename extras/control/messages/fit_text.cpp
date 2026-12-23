// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "extras/control/messages/fit_text.h"

#include <stddef.h>

#include <string>
#include <string_view>

#include "extras/firmware/src/Settings.h"

namespace control {

namespace {

constexpr char kOptionStart{'-'};
// The bytes of UTF-8 that follow the first of a letter, 10 in front.
constexpr unsigned char kFirstGoingOn{0x80u};
constexpr unsigned char kLastGoingOn{0xBFu};

bool IsCarried(char c) {
  unsigned char const byte{static_cast<unsigned char>(c)};
  bool const control{(byte < 0x20u) || (byte == 0x7Fu)};
  return !control && (c != kOptionStart);
}

// Whether `c` goes on with a letter of UTF-8 begun before it.
bool GoesOn(char c) {
  unsigned char const byte{static_cast<unsigned char>(c)};
  return (byte >= kFirstGoingOn) && (byte <= kLastGoingOn);
}

}  // namespace

std::string FitText(std::string_view text) {
  std::string fitted;
  for (char const c : text) {
    if (IsCarried(c)) {
      fitted += c;
    }
  }
  if (fitted.size() > firmware::kTextCapacity) {
    size_t end{firmware::kTextCapacity};
    while ((end > 0u) && GoesOn(fitted[end])) {
      --end;
    }
    fitted.resize(end);
  }
  return fitted;
}

}  // namespace control

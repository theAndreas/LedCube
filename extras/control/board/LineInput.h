// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// The bytes the serial port of the simulated board receives.

#ifndef LEDCUBE_EXTRAS_CONTROL_BOARD_LINEINPUT_H_
#define LEDCUBE_EXTRAS_CONTROL_BOARD_LINEINPUT_H_

#include <stddef.h>
#include <stdint.h>

#include <string>
#include <string_view>
#include <utility>

#include "Arduino.h"

namespace control {

/*
 * A Stream that hands out a text byte by byte, as the serial port hands out
 * what it received, for utl::CommandReader to read the firmware's lines from.
 * What is written to it goes nowhere: the answers take a Print of their own.
 * A Stream is what the reader takes, so the functions are the core's virtual
 * ones (C-6).
 */
class LineInput : public Stream {
 public:
  explicit LineInput(std::string text) : text_{std::move(text)} {}

  int available() override {
    return static_cast<int>(text_.size() - position_);
  }

  // The next byte, or -1 once all are read, as the core's.
  int read() override {
    int const next{peek()};
    if (next >= 0) {
      ++position_;
    }
    return next;
  }

  int peek() override {
    if (position_ == text_.size()) {
      return -1;
    }
    return static_cast<unsigned char>(text_[position_]);
  }

  size_t write(uint8_t /*c*/) override { return 0u; }

 private:
  std::string text_;
  size_t position_{0u};
};

}  // namespace control

#endif  // LEDCUBE_EXTRAS_CONTROL_BOARD_LINEINPUT_H_

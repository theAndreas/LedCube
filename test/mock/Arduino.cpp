// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "Arduino.h"

#include <stddef.h>

#include <functional>
#include <string>

#include "util/delay_basic.h"

MockPins mock_pins;
MockSerial Serial;

void pinMode(uint8_t pin, uint8_t mode) { mock_pins.modes[pin] = mode; }

void digitalWrite(uint8_t pin, uint8_t val) {
  bool const mode_set{mock_pins.modes.count(pin) != 0u};
  uint8_t const mode{mode_set ? mock_pins.modes[pin] : uint8_t{INPUT}};
  mock_pins.writes.push_back(PinWrite{pin, val, mode});
  bool const due{mock_pins.interrupt &&
                 (mock_pins.writes.size() == mock_pins.interrupt_after)};
  if (due) {
    // Taken out first, so that it comes once, though it writes pins itself.
    std::function<void()> const interrupt{mock_pins.interrupt};
    mock_pins.interrupt = nullptr;
    interrupt();
  }
}

void _delay_loop_1(uint8_t count) {
  constexpr uint8_t kCyclesPerLoop{3u};
  mock_pins.delays.push_back(
      PinDelay{mock_pins.writes.size(), count, kCyclesPerLoop});
}

void _delay_loop_2(uint16_t count) {
  constexpr uint8_t kCyclesPerLoop{4u};
  mock_pins.delays.push_back(
      PinDelay{mock_pins.writes.size(), count, kCyclesPerLoop});
}

size_t Print::print(__FlashStringHelper const* text) {
  return print(reinterpret_cast<char const*>(text));
}

size_t Print::print(char const* text) {
  size_t count{0};
  while (*text != '\0') {
    count += write(static_cast<uint8_t>(*text++));
  }
  return count;
}

size_t Print::print(unsigned int number) {
  return print(std::to_string(number).c_str());
}

size_t Print::println() { return print("\r\n"); }

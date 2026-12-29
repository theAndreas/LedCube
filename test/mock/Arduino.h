// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*
 * The part of the Arduino core that the library uses, for the tests on the
 * host: its types and bit macros; pinMode() and digitalWrite(), which record
 * into mock_pins what the tests read; __FlashStringHelper and F(); Print and
 * Serial, which print into a std::string the tests read; and Stream, which
 * <Utl.h> names. The host has no
 * separate flash, so a text "in flash" is a text in RAM here; that the library
 * reads flash with pgm_read is what SelfCheck in simavr checks, not these
 * tests. Extend it as the library comes to use more of the core.
 */

#ifndef LEDCUBE_TEST_MOCK_ARDUINO_H_
#define LEDCUBE_TEST_MOCK_ARDUINO_H_

#include <stddef.h>
#include <stdint.h>
#include <string.h>  // The core includes it, for memset() and memcpy()

#include <array>
#include <functional>
#include <string>
#include <vector>

// The core's macros, by its names and as it defines them: the library is
// compiled against them as against the core.

// NOLINTNEXTLINE(cppcoreguidelines-macro-usage,modernize-macro-to-enum)
#define HIGH 0x1
// NOLINTNEXTLINE(cppcoreguidelines-macro-usage,modernize-macro-to-enum)
#define LOW 0x0
// NOLINTNEXTLINE(cppcoreguidelines-macro-usage,modernize-macro-to-enum)
#define INPUT 0x0
// NOLINTNEXTLINE(cppcoreguidelines-macro-usage,modernize-macro-to-enum)
#define OUTPUT 0x1
// NOLINTNEXTLINE(cppcoreguidelines-macro-usage,readability-identifier-naming)
#define bitRead(value, bit) (((value) >> (bit)) & 0x01)
// NOLINTNEXTLINE(cppcoreguidelines-macro-usage,readability-identifier-naming)
#define bitSet(value, bit) ((value) |= (1UL << (bit)))
// NOLINTNEXTLINE(cppcoreguidelines-macro-usage,readability-identifier-naming)
#define bitClear(value, bit) ((value) &= ~(1UL << (bit)))
// NOLINTNEXTLINE(cppcoreguidelines-macro-usage,readability-identifier-naming)
#define bitWrite(value, bit, bitvalue) \
  ((bitvalue) ? bitSet(value, bit) : bitClear(value, bit))
// The pins of the hardware SPI, as pins_arduino.h of the Uno gives them.
// NOLINTNEXTLINE(readability-identifier-naming)
static uint8_t const SS{10};
// NOLINTNEXTLINE(readability-identifier-naming)
static uint8_t const MOSI{11};
// NOLINTNEXTLINE(readability-identifier-naming)
static uint8_t const MISO{12};
// NOLINTNEXTLINE(readability-identifier-naming)
static uint8_t const SCK{13};

// One call of digitalWrite().
struct PinWrite {
  uint8_t pin;
  uint8_t level;
  uint8_t mode;  // What pinMode() had set the pin to, INPUT as after reset
};

// One call of avr-libc's _delay_loop_1() or _delay_loop_2(), of
// util/delay_basic.h.
struct PinDelay {
  size_t writes_before;     // The writes to the pins before it
  uint16_t loops;           // Its count, as it was called with
  uint8_t cycles_per_loop;  // 3 for _delay_loop_1(), 4 for _delay_loop_2()
};

// What the sketch would have done to the pins.
struct MockPins {
  // The mode pinMode() set last, by pin, for each number one can have; INPUT,
  // 0, before.
  std::array<uint8_t, 256> modes{};
  std::vector<PinWrite> writes;  // Each digitalWrite(), in order
  std::vector<PinDelay> delays;  // Each _delay_loop_1(), in order
  // An interrupt that comes once, right after the write that makes
  // `interrupt_after` writes; none while empty.
  std::function<void()> interrupt;
  size_t interrupt_after{0u};
};

// A global, as test/.clang-tidy allows.
extern MockPins mock_pins;

// The core's names.
// NOLINTNEXTLINE(readability-identifier-naming)
void pinMode(uint8_t pin, uint8_t mode);
// NOLINTNEXTLINE(readability-identifier-naming)
void digitalWrite(uint8_t pin, uint8_t val);

// The core's name, reserved as it is: the library takes this very type.
class __FlashStringHelper;  // NOLINT(bugprone-reserved-identifier)

// The core's macros, as it defines them.
// NOLINTNEXTLINE(cppcoreguidelines-macro-usage)
#define PSTR(text) (text)
// NOLINTNEXTLINE(cppcoreguidelines-macro-usage)
#define F(text) (reinterpret_cast<__FlashStringHelper const*>(PSTR(text)))

// As the core's Print: write() is what a derived class provides, print()
// what the library calls. Copied and moved as the core's is, by the compiler.
class Print {  // NOLINT(cppcoreguidelines-special-member-functions)
 public:
  virtual ~Print() = default;

  virtual size_t write(uint8_t c) = 0;

  size_t print(__FlashStringHelper const* text);
  size_t print(char const* text);
  size_t print(char c) { return write(static_cast<uint8_t>(c)); }
  size_t print(unsigned int number);
  size_t println();
};

// As the core's Stream, which Utl's reader of commands takes, so that
// <Utl.h> compiles: what a derived class provides.
class Stream : public Print {
 public:
  virtual int available() = 0;
  virtual int read() = 0;
  virtual int peek() = 0;
};

// What the sketch would print on Serial, in `output`.
class MockSerial : public Print {
 public:
  size_t write(uint8_t c) override {
    output.push_back(static_cast<char>(c));
    return 1;
  }

  std::string output;
};

// The core's name for it; a global, as test/.clang-tidy allows.
extern MockSerial Serial;  // NOLINT(readability-identifier-naming)

#endif  // LEDCUBE_TEST_MOCK_ARDUINO_H_

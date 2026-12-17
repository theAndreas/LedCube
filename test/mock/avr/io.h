// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*
 * avr-libc's registers of the ATmega328P that the library writes, for the
 * tests on the host: a variable each, which a test sets and reads, where
 * avr-libc makes each a macro of the byte at the register's address.
 */

#ifndef LEDCUBE_TEST_MOCK_AVR_IO_H_
#define LEDCUBE_TEST_MOCK_AVR_IO_H_

#include <stdint.h>

#include <vector>

// The clock of the Uno, which its build passes to every file; the host's
// build passes none, so the mock of the platform gives it here.
// NOLINTNEXTLINE(cppcoreguidelines-macro-usage,modernize-macro-to-enum)
#define F_CPU 16000000UL

// avr-libc's names, in capitals as its macros; globals, as test/.clang-tidy
// allows. Defined in io.cpp.
// The status register, whose bit 7, I, turns the interrupts on.
// NOLINTNEXTLINE(readability-identifier-naming)
extern uint8_t volatile SREG;
// NOLINTNEXTLINE(readability-identifier-naming)
extern uint8_t volatile DDRB;
// NOLINTNEXTLINE(readability-identifier-naming)
extern uint8_t volatile DDRC;
// NOLINTNEXTLINE(readability-identifier-naming)
extern uint8_t volatile DDRD;
// NOLINTNEXTLINE(readability-identifier-naming)
extern uint8_t volatile PORTB;
// NOLINTNEXTLINE(readability-identifier-naming)
extern uint8_t volatile PORTC;
// NOLINTNEXTLINE(readability-identifier-naming)
extern uint8_t volatile PORTD;
// NOLINTNEXTLINE(readability-identifier-naming)
extern uint8_t volatile TCCR1A;
// NOLINTNEXTLINE(readability-identifier-naming)
extern uint8_t volatile TCCR1B;
// NOLINTNEXTLINE(readability-identifier-naming)
extern uint8_t volatile TIMSK1;
// NOLINTNEXTLINE(readability-identifier-naming)
extern uint16_t volatile OCR1A;
// NOLINTNEXTLINE(readability-identifier-naming)
extern uint16_t volatile OCR1B;
// NOLINTNEXTLINE(readability-identifier-naming)
extern uint8_t volatile TIFR1;
// NOLINTNEXTLINE(readability-identifier-naming)
extern uint16_t volatile TCNT1;

/*
 * The data register of the SPI. Written, it records the byte in mock_spi and,
 * where SPCR makes the SPI the master of its bus, drives MOSI and SCK through
 * digitalWrite() as the chip does in mode 0, the most significant bit first:
 * so the model of the 74HC595 in sim/, which reads the edges of the pins, sees
 * from the bus what it sees from bit-banging. Then SPSR reports the byte out,
 * also where the chip would never finish, so that a test fails rather than
 * hangs. Behaviour of the chip, beyond the core's that testing.md TS-20 allows
 * the mock: without it no test could read what the chain shows through the
 * SPI. The wire takes the most significant bit first in any case, so a wrong
 * SPCR is caught by the tests of its value alone.
 */
class SpiDataRegister {
 public:
  SpiDataRegister& operator=(uint8_t data);
};

/*
 * The status register of the SPI. After a byte written into SPDR, its first
 * read still finds SPIF clear, as the chip's while the byte goes out, and
 * each read after it set.
 */
class SpiStatusRegister {
 public:
  SpiStatusRegister& operator=(uint8_t value);
  // NOLINTNEXTLINE(google-explicit-constructor): read as avr-libc's register
  operator uint8_t();

  // A byte was written into SPDR: SPIF clear for one read, then set.
  void StartSending();

 private:
  uint8_t value_{0u};
  bool sending_{false};
};

// NOLINTNEXTLINE(readability-identifier-naming)
extern uint8_t volatile SPCR;
// NOLINTNEXTLINE(readability-identifier-naming)
extern SpiStatusRegister SPSR;
// NOLINTNEXTLINE(readability-identifier-naming)
extern SpiDataRegister SPDR;

// What was written into SPDR, each byte in order.
struct MockSpi {
  std::vector<uint8_t> sent;
};

// A global, as test/.clang-tidy allows.
extern MockSpi mock_spi;

// Sets SPCR and SPSR to zero, as after a reset, and forgets what was sent.
void ResetMockSpi();

// The numbers of the bits in them, by avr-libc's names, as it defines them.
// NOLINTNEXTLINE(cppcoreguidelines-macro-usage,modernize-macro-to-enum)
#define CS11 1
// NOLINTNEXTLINE(cppcoreguidelines-macro-usage,modernize-macro-to-enum)
#define WGM12 3
// NOLINTNEXTLINE(cppcoreguidelines-macro-usage,modernize-macro-to-enum)
#define OCIE1A 1
// NOLINTNEXTLINE(cppcoreguidelines-macro-usage,modernize-macro-to-enum)
#define OCIE1B 2
// NOLINTNEXTLINE(cppcoreguidelines-macro-usage,modernize-macro-to-enum)
#define OCF1B 2
// NOLINTNEXTLINE(cppcoreguidelines-macro-usage,modernize-macro-to-enum)
#define SPI2X 0
// NOLINTNEXTLINE(cppcoreguidelines-macro-usage,modernize-macro-to-enum)
#define MSTR 4
// NOLINTNEXTLINE(cppcoreguidelines-macro-usage,modernize-macro-to-enum)
#define SPE 6
// NOLINTNEXTLINE(cppcoreguidelines-macro-usage,modernize-macro-to-enum)
#define SPIF 7

#endif  // LEDCUBE_TEST_MOCK_AVR_IO_H_

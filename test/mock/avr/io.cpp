// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "avr/io.h"

#include <stdint.h>

#include "Arduino.h"

// Zero, as the ATmega328P's after a reset.
uint8_t volatile SREG{0u};
uint8_t volatile DDRB{0u};
uint8_t volatile DDRC{0u};
uint8_t volatile DDRD{0u};
uint8_t volatile PORTB{0u};
uint8_t volatile PORTC{0u};
uint8_t volatile PORTD{0u};
uint8_t volatile DDRA{0u};
uint8_t volatile DDRE{0u};
uint8_t volatile DDRF{0u};
uint8_t volatile DDRG{0u};
uint8_t volatile DDRH{0u};
uint8_t volatile DDRJ{0u};
uint8_t volatile DDRK{0u};
uint8_t volatile DDRL{0u};
uint8_t volatile PORTA{0u};
uint8_t volatile PORTE{0u};
uint8_t volatile PORTF{0u};
uint8_t volatile PORTG{0u};
uint8_t volatile PORTH{0u};
uint8_t volatile PORTJ{0u};
uint8_t volatile PORTK{0u};
uint8_t volatile PORTL{0u};
uint8_t volatile TCCR1A{0u};
uint8_t volatile TCCR1B{0u};
uint8_t volatile TIMSK1{0u};
uint16_t volatile OCR1A{0u};
uint16_t volatile OCR1B{0u};
uint8_t volatile TIFR1{0u};
uint16_t volatile ICR1{0u};
Timer1Counter TCNT1;
uint8_t volatile SPCR{0u};
SpiStatusRegister SPSR;
SpiDataRegister SPDR;
MockSpi mock_spi;

SpiDataRegister& SpiDataRegister::operator=(uint8_t data) {
  mock_spi.sent.push_back(data);
  bool const enabled{bitRead(SPCR, SPE) != 0};
  bool const master{bitRead(SPCR, MSTR) != 0};
  if (enabled && master) {
    constexpr uint8_t kBits{8u};
    for (uint8_t bit{kBits}; bit > 0u; bit--) {
      uint8_t const level{(bitRead(data, bit - 1u) != 0) ? uint8_t{HIGH}
                                                         : uint8_t{LOW}};
      digitalWrite(MOSI, level);
      digitalWrite(SCK, HIGH);
      digitalWrite(SCK, LOW);
    }
  }
  SPSR.StartSending();
  return *this;
}

SpiStatusRegister& SpiStatusRegister::operator=(uint8_t value) {
  value_ = value;
  return *this;
}

SpiStatusRegister::operator uint8_t() {
  if (sending_) {
    sending_ = false;
    return static_cast<uint8_t>(value_ & ~(1u << SPIF));
  }
  return value_;
}

void SpiStatusRegister::StartSending() {
  sending_ = true;
  bitSet(value_, SPIF);
}

Timer1Counter& Timer1Counter::operator=(uint16_t value) {
  value_ = value;
  return *this;
}

Timer1Counter::operator uint16_t() {
  uint16_t const now{value_};
  constexpr uint8_t kClockSelect{0x07u};
  if ((TCCR1B & kClockSelect) != 0u) {
    value_ = static_cast<uint16_t>(value_ + 1u);
  }
  return now;
}

void ResetMockSpi() {
  SPCR = 0u;
  SPSR = SpiStatusRegister{};
  mock_spi = MockSpi{};
}

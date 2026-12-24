// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief A pin of a board with an ATmega2560 as an output, written through its
 *        port register.
 *
 * On any other board, as an AVR that lacks ports A and E to L, this header
 * declares nothing; on the host the tests take it against the mock of the
 * registers.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_PLATFORM_AVR_ATMEGA2560OUTPUTPIN_H_
#define LEDCUBE_SRC_LEDCUBE_PLATFORM_AVR_ATMEGA2560OUTPUTPIN_H_

#if defined(__AVR_ATmega2560__) || !defined(ARDUINO)

#include <Arduino.h>
#include <Utl.h>
#include <avr/io.h>
#include <stdint.h>
#include <util/atomic.h>
#include <utl/array.h>
#include <utl/bit.h>

namespace ledcube {
namespace internal {

// The ports of the ATmega2560 that the Mega leads to its pins; it has no I.
enum class Atmega2560Port : uint8_t {
  kA,
  kB,
  kC,
  kD,
  kE,
  kF,
  kG,
  kH,
  kJ,
  kK,
  kL
};

// The port of a pin and its bit there.
struct Atmega2560PinOfPort {
  Atmega2560Port port;
  uint8_t bit;
};

constexpr uint8_t kAtmega2560PinCount{70u};

/*
 * The port and the bit of each pin of the Mega 2560, by its number: those of
 * digital_pin_to_port_PGM and digital_pin_to_bit_mask_PGM in the core's
 * variants/mega/pins_arduino.h. D0 to D53, then A0 to A15 as 54 to 69.
 */
constexpr utl::array<Atmega2560PinOfPort, kAtmega2560PinCount> kAtmega2560Pins{{
    {Atmega2560Port::kE, 0u},  // D0
    {Atmega2560Port::kE, 1u},  // D1
    {Atmega2560Port::kE, 4u},  // D2
    {Atmega2560Port::kE, 5u},  // D3
    {Atmega2560Port::kG, 5u},  // D4
    {Atmega2560Port::kE, 3u},  // D5
    {Atmega2560Port::kH, 3u},  // D6
    {Atmega2560Port::kH, 4u},  // D7
    {Atmega2560Port::kH, 5u},  // D8
    {Atmega2560Port::kH, 6u},  // D9
    {Atmega2560Port::kB, 4u},  // D10
    {Atmega2560Port::kB, 5u},  // D11
    {Atmega2560Port::kB, 6u},  // D12
    {Atmega2560Port::kB, 7u},  // D13
    {Atmega2560Port::kJ, 1u},  // D14
    {Atmega2560Port::kJ, 0u},  // D15
    {Atmega2560Port::kH, 1u},  // D16
    {Atmega2560Port::kH, 0u},  // D17
    {Atmega2560Port::kD, 3u},  // D18
    {Atmega2560Port::kD, 2u},  // D19
    {Atmega2560Port::kD, 1u},  // D20
    {Atmega2560Port::kD, 0u},  // D21
    {Atmega2560Port::kA, 0u},  // D22
    {Atmega2560Port::kA, 1u},  // D23
    {Atmega2560Port::kA, 2u},  // D24
    {Atmega2560Port::kA, 3u},  // D25
    {Atmega2560Port::kA, 4u},  // D26
    {Atmega2560Port::kA, 5u},  // D27
    {Atmega2560Port::kA, 6u},  // D28
    {Atmega2560Port::kA, 7u},  // D29
    {Atmega2560Port::kC, 7u},  // D30
    {Atmega2560Port::kC, 6u},  // D31
    {Atmega2560Port::kC, 5u},  // D32
    {Atmega2560Port::kC, 4u},  // D33
    {Atmega2560Port::kC, 3u},  // D34
    {Atmega2560Port::kC, 2u},  // D35
    {Atmega2560Port::kC, 1u},  // D36
    {Atmega2560Port::kC, 0u},  // D37
    {Atmega2560Port::kD, 7u},  // D38
    {Atmega2560Port::kG, 2u},  // D39
    {Atmega2560Port::kG, 1u},  // D40
    {Atmega2560Port::kG, 0u},  // D41
    {Atmega2560Port::kL, 7u},  // D42
    {Atmega2560Port::kL, 6u},  // D43
    {Atmega2560Port::kL, 5u},  // D44
    {Atmega2560Port::kL, 4u},  // D45
    {Atmega2560Port::kL, 3u},  // D46
    {Atmega2560Port::kL, 2u},  // D47
    {Atmega2560Port::kL, 1u},  // D48
    {Atmega2560Port::kL, 0u},  // D49
    {Atmega2560Port::kB, 3u},  // D50
    {Atmega2560Port::kB, 2u},  // D51
    {Atmega2560Port::kB, 1u},  // D52
    {Atmega2560Port::kB, 0u},  // D53
    {Atmega2560Port::kF, 0u},  // A0
    {Atmega2560Port::kF, 1u},  // A1
    {Atmega2560Port::kF, 2u},  // A2
    {Atmega2560Port::kF, 3u},  // A3
    {Atmega2560Port::kF, 4u},  // A4
    {Atmega2560Port::kF, 5u},  // A5
    {Atmega2560Port::kF, 6u},  // A6
    {Atmega2560Port::kF, 7u},  // A7
    {Atmega2560Port::kK, 0u},  // A8
    {Atmega2560Port::kK, 1u},  // A9
    {Atmega2560Port::kK, 2u},  // A10
    {Atmega2560Port::kK, 3u},  // A11
    {Atmega2560Port::kK, 4u},  // A12
    {Atmega2560Port::kK, 5u},  // A13
    {Atmega2560Port::kK, 6u},  // A14
    {Atmega2560Port::kK, 7u},  // A15
}};

// The direction and the output register of a port.
template <Atmega2560Port Port>
struct Atmega2560PortRegisters;

template <>
struct Atmega2560PortRegisters<Atmega2560Port::kA> {
  static uint8_t volatile& Direction() { return DDRA; }
  static uint8_t volatile& Output() { return PORTA; }
};

template <>
struct Atmega2560PortRegisters<Atmega2560Port::kB> {
  static uint8_t volatile& Direction() { return DDRB; }
  static uint8_t volatile& Output() { return PORTB; }
};

template <>
struct Atmega2560PortRegisters<Atmega2560Port::kC> {
  static uint8_t volatile& Direction() { return DDRC; }
  static uint8_t volatile& Output() { return PORTC; }
};

template <>
struct Atmega2560PortRegisters<Atmega2560Port::kD> {
  static uint8_t volatile& Direction() { return DDRD; }
  static uint8_t volatile& Output() { return PORTD; }
};

template <>
struct Atmega2560PortRegisters<Atmega2560Port::kE> {
  static uint8_t volatile& Direction() { return DDRE; }
  static uint8_t volatile& Output() { return PORTE; }
};

template <>
struct Atmega2560PortRegisters<Atmega2560Port::kF> {
  static uint8_t volatile& Direction() { return DDRF; }
  static uint8_t volatile& Output() { return PORTF; }
};

template <>
struct Atmega2560PortRegisters<Atmega2560Port::kG> {
  static uint8_t volatile& Direction() { return DDRG; }
  static uint8_t volatile& Output() { return PORTG; }
};

template <>
struct Atmega2560PortRegisters<Atmega2560Port::kH> {
  static uint8_t volatile& Direction() { return DDRH; }
  static uint8_t volatile& Output() { return PORTH; }
};

template <>
struct Atmega2560PortRegisters<Atmega2560Port::kJ> {
  static uint8_t volatile& Direction() { return DDRJ; }
  static uint8_t volatile& Output() { return PORTJ; }
};

template <>
struct Atmega2560PortRegisters<Atmega2560Port::kK> {
  static uint8_t volatile& Direction() { return DDRK; }
  static uint8_t volatile& Output() { return PORTK; }
};

template <>
struct Atmega2560PortRegisters<Atmega2560Port::kL> {
  static uint8_t volatile& Direction() { return DDRL; }
  static uint8_t volatile& Output() { return PORTL; }
};

/*!
 * \brief A pin of a board with an ATmega2560 as an output, written through its
 *        port register.
 *
 * The pins as the Arduino core numbers them on the Mega 2560: D0 to D53, and
 * A0 to A15 as 54 to 69. The core's `digitalWrite()` looks the port and the bit
 * up in its tables in flash on every call; here they are known when compiling.
 * On ports A to G, in the I/O space, avr-gcc makes each of Begin() and Write()
 * one `sbi` or `cbi`, 2 bytes of flash and 2 cycles. Ports H to L lie beyond
 * it, where a change is a read, a change and a write, which an interrupt
 * between them would undo: there it is made with the interrupts off, some 8
 * cycles. A chain of LedCube at pins of those ports, D6 to D9, D14 to D17, D42
 * to D49 and A8 to A15, takes a bit-banged Update() 4056 cycles, measured in
 * simavr, beyond its budget of 2500; at pins of ports A to G, as the SPI's,
 * 1864. No RAM.
 *
 * \tparam Pin The number of the pin, 0 to 69.
 */
template <uint8_t Pin>
class Atmega2560OutputPin {
 public:
  /*!
   * \brief Makes the pin an output, the other pins of its port left as they
   *        were.
   */
  static void Begin() { SetBits(Registers::Direction()); }

  /*!
   * \brief Sets the pin to `level`, the other pins of its port left as they
   *        were.
   *
   * \param[in] level `LOW` clears the pin; any other level sets it, as the
   *                  core's `digitalWrite()` does.
   */
  static void Write(uint8_t level) {
    if (level == LOW) {
      ClearBits(Registers::Output());
    } else {
      SetBits(Registers::Output());
    }
  }

 private:
  static_assert(Pin < kAtmega2560PinCount,
                "Atmega2560OutputPin: the pins of an ATmega2560 board are 0 to "
                "69");

  // Pin 0 where the pin is none, so that the static_assert alone reports it.
  static constexpr uint8_t kIndex{(Pin < kAtmega2560PinCount) ? Pin : 0u};
  static constexpr Atmega2560Port kPort{kAtmega2560Pins[kIndex].port};
  static constexpr uint8_t kMask{
      utl::Bit<uint8_t>::ToMask(kAtmega2560Pins[kIndex].bit)};
  // Ports A to G, which `sbi` and `cbi` reach.
  static constexpr bool kInIoSpace{(kPort < Atmega2560Port::kH)};
  using Registers = Atmega2560PortRegisters<kPort>;

  static void SetBits(uint8_t volatile& reg) {
    if (kInIoSpace) {
      utl::Bit<uint8_t>::SetBits(reg, kMask);
      return;
    }
    ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {
      utl::Bit<uint8_t>::SetBits(reg, kMask);
    }
  }

  static void ClearBits(uint8_t volatile& reg) {
    if (kInIoSpace) {
      utl::Bit<uint8_t>::ClearBits(reg, kMask);
      return;
    }
    ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {
      utl::Bit<uint8_t>::ClearBits(reg, kMask);
    }
  }
};

}  // namespace internal
}  // namespace ledcube

#endif

#endif  // LEDCUBE_SRC_LEDCUBE_PLATFORM_AVR_ATMEGA2560OUTPUTPIN_H_

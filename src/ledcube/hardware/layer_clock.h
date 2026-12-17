// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Timer1 of an ATmega328P as the clock of the layers, for the timers a
 *        LedCube dims through.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_HARDWARE_LAYER_CLOCK_H_
#define LEDCUBE_SRC_LEDCUBE_HARDWARE_LAYER_CLOCK_H_

#include <Utl.h>
#include <avr/io.h>
#include <stdint.h>
#include <util/atomic.h>
#include <utl/bit.h>

#ifndef F_CPU
#error "layer_clock.h: F_CPU, the clock in Hz, as the board's build passes it"
#endif

namespace ledcube {
namespace internal {

constexpr uint16_t kLayersPerSecond{800u};
// ToLitFraction() is in 65536ths.
constexpr uint32_t kFractionsPerLayer{65536uL};
// The bit of compare match B, in TIMSK1 and TIFR1 alike.
constexpr uint8_t kCompareMatchB{utl::Bit<uint8_t>::ToMask(OCIE1B)};
static_assert(OCIE1B == OCF1B,
              "layer_clock.h: compare match B at one bit in both");

constexpr uint8_t kPrescaler{8u};
constexpr uint32_t kCountsPerSecond{F_CPU / kPrescaler};
// The counts of a layer's time, 2500 on the Uno: from 0 to kTop, and over
// again, an interrupt each time.
constexpr uint32_t kCountsPerLayer{kCountsPerSecond / kLayersPerSecond};
// Timer1 counts in 16 bits.
constexpr uint32_t kMaxTop{0xFFFFu};
static_assert((kCountsPerLayer - 1u) <= kMaxTop,
              "layer_clock.h: the count exceeds Timer1's 16 bits");
constexpr uint16_t kTop{static_cast<uint16_t>(kCountsPerLayer - 1u)};

/*
 * The functions below keep their bodies here, against F-2: the Arduino builders
 * compile every source of the library for every AVR, and a source that writes
 * these registers would break the build of one without them, whether its sketch
 * dims or not.
 */

// Starts Timer1, its interrupt of compare match A kLayersPerSecond times a
// second.
inline void BeginLayerClock() {
  // Clear timer on compare match with OCR1A (WGM12), the clock divided by 8
  // (CS11).
  constexpr uint8_t kClearOnMatchByEight{
      utl::Bit<uint8_t>::SetBit(utl::Bit<uint8_t>::ToMask(WGM12), CS11)};
  // The core starts the timer as a PWM for analogWrite(); no pin is driven
  // by it from here on.
  TCCR1A = 0u;
  TCCR1B = kClearOnMatchByEight;
  OCR1A = kTop;
  TCNT1 = 0u;
  utl::Bit<uint8_t>::SetBits(TIMSK1, utl::Bit<uint8_t>::ToMask(OCIE1A));
}

// Turns the interrupt of compare match B off, which lights a layer late.
inline void StopLightingLayersLate() {
  utl::Bit<uint8_t>::ClearBits(TIMSK1, kCompareMatchB);
}

/*
 * Returns the count at which a layer is lit, so that it is lit for
 * `lit_fraction` of its time, in kFractionsPerLayer, until compare match A at
 * kTop darkens it.
 */
inline uint16_t ToLightAt(uint16_t lit_fraction) {
  uint_fast32_t const lit_counts{(lit_fraction * kCountsPerLayer) /
                                 kFractionsPerLayer};
  return static_cast<uint16_t>(kTop - lit_counts);
}

/*
 * Turns the interrupt of compare match B on, at the count `light_at`, as
 * ToLightAt() returns it. Pre: no interrupt of compare match B comes meanwhile,
 * as it is off or the caller is an interrupt itself.
 */
inline void LightLayersLate(uint16_t light_at) {
  /*
   * Its two bytes go through one place for the high byte, which every
   * register of 16 bits of Timer1 shares: an interrupt that read TCNT1
   * in between would write its own high byte into OCR1B (AVR-2).
   */
  ATOMIC_BLOCK(ATOMIC_RESTORESTATE) { OCR1B = light_at; }
  // A flag of TIFR1 is cleared by writing a 1 to it: a match flagged
  // before would light the next layer at once.
  TIFR1 = kCompareMatchB;
  utl::Bit<uint8_t>::SetBits(TIMSK1, kCompareMatchB);
}

/*
 * The levels the brightness lies below the full: 0 for the full, so that it
 * starts as the full in .bss, with no value to copy from flash. A static of a
 * function in the header, not a variable defined in a .cpp, which every sketch
 * would link, a byte of RAM, whether it dims or not; this one only a sketch
 * that dims takes. Initialized when compiling, so with no guard.
 */
inline uint8_t volatile& LevelsBelowFull() {
  static uint8_t volatile levels{0u};
  return levels;
}

/*
 * Whether a layer waits in the shift registers for the interrupt of compare
 * match B. Read and written by the two interrupts only, which do not interrupt
 * each other. A static as that of LevelsBelowFull().
 */
inline bool volatile& LayerWaitingFlag() {
  static bool volatile waiting{false};
  return waiting;
}

}  // namespace internal
}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_HARDWARE_LAYER_CLOCK_H_

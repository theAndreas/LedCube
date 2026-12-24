// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*
 * avr-libc's CRC of 16 bits that the firmware takes, for the tests on the
 * host: the polynomial 0x8408, the lowest bit first, a bit at a time where
 * avr-libc has it in assembly. Of "123456789", begun at 0xFFFF, both give
 * 0x6F91.
 */

#ifndef LEDCUBE_TEST_MOCK_UTIL_CRC16_H_
#define LEDCUBE_TEST_MOCK_UTIL_CRC16_H_

#include <stdint.h>

#include <bitset>

// avr-libc's name, which the firmware calls.
// NOLINTNEXTLINE(readability-identifier-naming,bugprone-reserved-identifier)
inline uint16_t _crc_ccitt_update(uint16_t crc, uint8_t data) {
  constexpr uint16_t kPolynomial{0x8408u};
  std::bitset<16u> bits{crc};
  bits ^= data;
  for (uint8_t bit{0u}; bit < 8u; bit++) {
    bool const carry{bits.test(0u)};
    bits >>= 1u;
    if (carry) {
      bits ^= kPolynomial;
    }
  }
  return static_cast<uint16_t>(bits.to_ulong());
}

#endif  // LEDCUBE_TEST_MOCK_UTIL_CRC16_H_

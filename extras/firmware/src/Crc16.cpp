// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "Crc16.h"

#include <Utl.h>
#include <stdint.h>
#include <utl/bit.h>

namespace firmware {

void Crc16::Update(uint8_t byte) {
  using Bits = utl::Bit<uint16_t>;
  constexpr uint16_t kPolynomial{0x8408u};
  constexpr uint8_t kBitsOfByte{8u};
  value_ = Bits::ToggleBitGroup(value_, byte);
  for (uint8_t bit{0u}; bit < kBitsOfByte; bit++) {
    bool const carry{Bits::ReadBit(value_, 0u)};
    value_ = Bits::ShiftDown(value_, 1u);
    if (carry) {
      value_ = Bits::ToggleBitGroup(value_, kPolynomial);
    }
  }
}

}  // namespace firmware

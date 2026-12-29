// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// The CRC of 16 bits the settings are checked by.

#ifndef LEDCUBE_EXTRAS_FIRMWARE_SRC_CRC16_H_
#define LEDCUBE_EXTRAS_FIRMWARE_SRC_CRC16_H_

#include <Utl.h>
#include <stdint.h>
#include <utl/attributes.h>

namespace firmware {

/*
 * The CRC of CCITT of the bytes given to it, its lowest bit first, begun at
 * ones, so that zeros at the front count too: as _crc_ccitt_update() of
 * avr-libc gives it, which only an AVR has.
 */
class Crc16 {
 public:
  void Update(uint8_t byte);
  UTL_NODISCARD uint16_t value() const { return value_; }

 private:
  static constexpr uint16_t kStart{0xFFFFu};

  uint16_t value_{kStart};
};

}  // namespace firmware

#endif  // LEDCUBE_EXTRAS_FIRMWARE_SRC_CRC16_H_

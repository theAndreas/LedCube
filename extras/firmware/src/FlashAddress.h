// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// Where a word lies in the flash of a FlashLog.

#ifndef LEDCUBE_EXTRAS_FIRMWARE_SRC_FLASHADDRESS_H_
#define LEDCUBE_EXTRAS_FIRMWARE_SRC_FLASHADDRESS_H_

#include <stddef.h>
#include <stdint.h>

namespace firmware {

struct FlashAddress {
  uint8_t sector;  // 0 or 1
  size_t word;     // Of the sector's words of 32 bits
};

}  // namespace firmware

#endif  // LEDCUBE_EXTRAS_FIRMWARE_SRC_FLASHADDRESS_H_

// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// The last two sectors of the flash of an STM32F411CE, for the settings.

#ifndef LEDCUBE_EXTRAS_FIRMWARE_SRC_STM32FLASH_H_
#define LEDCUBE_EXTRAS_FIRMWARE_SRC_STM32FLASH_H_

#ifdef ARDUINO_ARCH_STM32

#include <stddef.h>
#include <stdint.h>

namespace firmware {

/*
 * Sectors 6 and 7, the last 256 KB of the 512 KB, as the Flash of a FlashLog.
 * The firmware takes the sectors before them, which tools/firmware.sh holds it
 * to, so that an upload leaves the settings. A write that fails is not reported
 * here: FlashLog reads back what it wrote.
 */
class Stm32Flash {
 public:
  static constexpr size_t kBytesPerSector{128u * 1024u};
  static constexpr size_t kWordsPerSector{kBytesPerSector / sizeof(uint32_t)};

  // `sector` is 0 or 1, and `word` lies in it.
  static uint32_t Read(uint8_t sector, size_t word);
  static void Program(uint8_t sector, size_t word, uint32_t value);
  // Takes 1 s to 2 s, in which the controller reads no flash, and so runs
  // neither the sketch nor an interrupt.
  static void Erase(uint8_t sector);
};

}  // namespace firmware

#endif  // ARDUINO_ARCH_STM32

#endif  // LEDCUBE_EXTRAS_FIRMWARE_SRC_STM32FLASH_H_

// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "Stm32Flash.h"

#ifdef ARDUINO_ARCH_STM32

#include <Arduino.h>
#include <Utl.h>
#include <stddef.h>
#include <stdint.h>
#include <utl/attributes.h>

#ifndef STM32F411xE
#error "The settings are kept in sectors 6 and 7 of an STM32F411CE."
#endif

namespace firmware {

namespace {

constexpr uint32_t kFirstAddress{(FLASH_END + 1u) -
                                 (2u * Stm32Flash::kBytesPerSector)};

constexpr uint32_t AddressOf(uint8_t sector, size_t word) {
  return kFirstAddress + (sector * Stm32Flash::kBytesPerSector) +
         (word * sizeof(uint32_t));
}

}  // namespace

uint32_t Stm32Flash::Read(uint8_t sector, size_t word) {
  // T-9: the flash lies in the address space of the ARM, at a word's bound;
  // volatile, as Program() and Erase() change it behind the compiler's back.
  // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast,performance-no-int-to-ptr)
  return *reinterpret_cast<uint32_t const volatile*>(AddressOf(sector, word));
}

void Stm32Flash::Program(uint8_t sector, size_t word, uint32_t value) {
  utl::Discard(HAL_FLASH_Unlock());
  utl::Discard(HAL_FLASH_Program(FLASH_TYPEPROGRAM_WORD,
                                 AddressOf(sector, word), value));
  utl::Discard(HAL_FLASH_Lock());
}

void Stm32Flash::Erase(uint8_t sector) {
  FLASH_EraseInitTypeDef erase{};
  erase.TypeErase = FLASH_TYPEERASE_SECTORS;
  erase.Banks = FLASH_BANK_1;
  erase.Sector = FLASH_SECTOR_6 + sector;
  erase.NbSectors = 1u;
  // The Black Pill runs at 3.3 V.
  erase.VoltageRange = FLASH_VOLTAGE_RANGE_3;
  uint32_t failed_sector{0u};
  utl::Discard(HAL_FLASH_Unlock());
  utl::Discard(HAL_FLASHEx_Erase(&erase, &failed_sector));
  utl::Discard(HAL_FLASH_Lock());
}

}  // namespace firmware

#endif  // ARDUINO_ARCH_STM32

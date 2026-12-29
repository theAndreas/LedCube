// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*
 * Two sectors of flash for a FlashLog, as an STM32 has them: a word is
 * programmed only where it is erased, and only a whole sector is erased.
 */

#ifndef LEDCUBE_TEST_SUPPORT_FAKES_FLASHFAKE_H_
#define LEDCUBE_TEST_SUPPORT_FAKES_FLASHFAKE_H_

#include <Utl.h>
#include <stddef.h>
#include <stdint.h>
#include <utl/divide_up.h>

#include <algorithm>
#include <array>
#include <functional>

#include "extras/firmware/src/FlashAddress.h"
#include "extras/firmware/src/StoredSettings.h"

namespace firmware {

struct FlashFake {
  // Three records of the settings, each a block behind its number and that
  // inverted, whatever the count of the effects, and some words left over.
  static constexpr size_t kWordsPerRecord{
      2u + utl::DivideUp(sizeof(StoredSettings), sizeof(uint32_t))};
  static constexpr size_t kWordsPerSector{(3u * kWordsPerRecord) + 3u};
  static constexpr uint32_t kErased{0xFFFFFFFFu};

  using Sector = std::array<uint32_t, kWordsPerSector>;

  FlashFake() {
    sectors[0].fill(kErased);
    sectors[1].fill(kErased);
  }

  [[nodiscard]] uint32_t Read(FlashAddress address) const {
    return sectors.at(address.sector).at(address.word);
  }

  void Program(FlashAddress address, uint32_t value) {
    uint32_t& cell{sectors.at(address.sector).at(address.word)};
    if (cell != kErased) {
      programmed_twice++;
    }
    cell = takes_words ? value : 0u;
    programmed++;
  }

  void Erase(uint8_t sector) {
    if (on_erase) {
      on_erase();
    }
    // An erase cut short leaves the words from `erased_words` on.
    Sector& words{sectors.at(sector)};
    std::fill_n(words.begin(), erased_words, kErased);
    erased++;
  }

  std::array<Sector, 2u> sectors{};
  size_t programmed{0u};
  size_t programmed_twice{0u};
  size_t erased{0u};
  // Called as a sector is erased, to see what stands still meanwhile.
  std::function<void()> on_erase;
  // False for a worn flash, which reads back zeros.
  bool takes_words{true};
  // How many words an erase reaches, fewer where it is cut short or worn.
  size_t erased_words{kWordsPerSector};
};

}  // namespace firmware

#endif  // LEDCUBE_TEST_SUPPORT_FAKES_FLASHFAKE_H_

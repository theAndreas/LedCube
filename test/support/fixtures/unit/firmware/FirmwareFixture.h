// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*
 * What the tests of test/unit/firmware/ share: a cube that dims, and the
 * messages of the firmware on its show, answered into a string, with the
 * settings kept in the EEPROM of the mock.
 */

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_FIRMWARE_FIRMWAREFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_FIRMWARE_FIRMWAREFIXTURE_H_

#include <Arduino.h>
#include <avr/eeprom.h>
#include <gtest/gtest.h>
#include <stddef.h>
#include <stdint.h>
#include <utl/attributes.h>
#include <utl/command/command_answer.h>
#include <utl/status.h>
#include <utl/string_view.h>

#include <algorithm>
#include <array>
#include <initializer_list>
#include <memory>
#include <set>
#include <string>
#include <tuple>
#include <utility>

#include "extras/firmware/src/Animations.h"
#include "extras/firmware/src/EepromStorage.h"
#include "extras/firmware/src/Messages.h"
#include "extras/firmware/src/Persistence.h"
#include "extras/firmware/src/Settings.h"
#include "extras/firmware/src/Show.h"
#include "extras/firmware/src/StoredSettings.h"
#include "ledcube/Error.h"
#include "ledcube/Frame.h"
#include "ledcube/animation/Playlist.h"
#include "test/support/fakes/CubeFake.h"

namespace firmware {

// A cube as the firmware drives it: started, stopped and dimmed as well.
struct DimmingCubeFake : ledcube::CubeFake {
  utl::Status Start() {
    if (running) {
      return ledcube::Error::kWrongState;
    }
    running = true;
    return utl::Status::Ok();
  }
  utl::Status Stop() {
    if (!running) {
      return ledcube::Error::kWrongState;
    }
    running = false;
    return utl::Status::Ok();
  }
  utl::Status SetBrightness(uint8_t level) {
    brightness = level;
    return utl::Status::Ok();
  }

  uint8_t brightness{255u};
};

using TestShow = Show<DimmingCubeFake>;
using TestPersistence = Persistence<TestShow, EepromStorage>;

// What the firmware makes of the board: a cube, its show, the settings kept
// and the messages.
struct Board {
  DimmingCubeFake cube;
  TestShow show{cube};
  EepromStorage storage;
  TestPersistence persistence{show, storage};
  Messages<TestShow, TestPersistence> messages{show, persistence};
};

/*
 * The board as the firmware starts it on an EEPROM as a new part has it, and
 * as it starts it again after a reset, on the EEPROM as it is.
 */
class FirmwareTest : public ::testing::Test {
 protected:
  void SetUp() override {
    mock_eeprom.Erase();
    Restart();
  }

  // The firmware after a reset: the settings it starts with, and what the
  // EEPROM keeps loaded, the playlist shuffled by `seed` where it keeps so.
  void Restart(uint32_t seed = 1u) {
    TheSettings() = kDefaultSettings;
    board_ = std::make_unique<Board>();
    board_->persistence.Load(seed);
  }

  // The answer to `line`, read at `now` with 345 bytes free.
  std::string Send(char const* line, uint32_t now = 0u) {
    return SendLine(line, false, now);
  }

  // The answer to a line cut as too long.
  std::string SendTooLong(char const* line) { return SendLine(line, true, 0u); }

  // The picture of the first entry the playlist plays, once the transition into
  // it, of a second at the most, is over.
  ledcube::Frame FirstPicture() {
    utl::Discard(show().Update(0u));
    cube().waiting = false;
    utl::Discard(show().Update(1000u));
    return cube().frame;
  }

  DimmingCubeFake& cube() { return board_->cube; }
  TestShow& show() { return board_->show; }
  TestPersistence& persistence() { return board_->persistence; }

  // Updates the persistence at `now` until the EEPROM holds a whole block, and
  // returns that block: the first a write under way leaves.
  StoredSettings FirstWholeAt(uint32_t now) {
    StoredSettings stored{};
    bool whole{false};
    for (size_t pass{0u}; !whole && (pass <= sizeof(StoredSettings)); pass++) {
      persistence().Update(now);
      whole = ReadStored(stored);
    }
    return stored;
  }

  /*
   * Writes the settings the firmware starts with, then those `changes`, the
   * messages sent, leave, and returns after how many of the bytes of this
   * second write a cut would leave a block that is read though it is neither
   * the one before nor the new one.
   */
  size_t CountMixedBlocks(std::initializer_list<char const*> changes) {
    SaveAndChange(changes);
    KeepAt(2000u);
    auto const after{mock_eeprom.bytes};

    SaveAndChange(changes);
    auto const before{mock_eeprom.bytes};
    size_t mixed{0u};
    for (size_t pass{0u}; pass <= sizeof(StoredSettings); pass++) {
      persistence().Update(2000u);
      StoredSettings stored{};
      bool const known{(mock_eeprom.bytes == before) ||
                       (mock_eeprom.bytes == after)};
      if (!known && ReadStored(stored)) {
        mixed++;
      }
    }
    return mixed;
  }

  // Updates the persistence at `now` as often as loop() does until a whole
  // block is written, a byte at a time.
  void KeepAt(uint32_t now) {
    for (size_t pass{0u}; pass <= sizeof(StoredSettings); pass++) {
      persistence().Update(now);
    }
  }

 private:
  // A new board that has saved the settings it starts with and then read
  // `changes`, not yet written.
  void SaveAndChange(std::initializer_list<char const*> changes) {
    SetUp();
    Send("1 -A5");
    for (char const* const change : changes) {
      Send(change);
    }
  }

  std::string SendLine(char const* line, bool too_long, uint32_t now) {
    MockSerial out;
    utl::CommandAnswer answer{out};
    board_->messages.Handle(utl::string_view{line}, too_long,
                            Readings{now, 345u}, answer);
    return out.output;
  }

  std::unique_ptr<Board> board_;
};

// The time of a step of an effect, as the firmware starts, as answered.
inline std::string OwnSpeed(uint8_t effect) {
  return std::to_string(kDefaultSettings.effect_speeds[effect]);
}

// The animations of the firmware, as a tuple, to make each by its number.
using AnimationTuple = WithAnimations<std::tuple>;

// How many animations there are: the effects, the texts and the clocks.
inline constexpr size_t kAnimations{std::tuple_size_v<AnimationTuple>};

// Whether the effect of each number in `Numbers` starts at the time the
// settings as the firmware starts give it, its own.
template <size_t... Numbers>
bool StartAtTheirOwnTimes(std::index_sequence<Numbers...> /*numbers*/) {
  // Into an array first: GCC measures no decision of more than 64 conditions,
  // which a fold by && over the effects would be.
  std::array<uint16_t, sizeof...(Numbers)> const own{
      typename std::tuple_element_t<Numbers, AnimationTuple>::Base{}
          .GetMillisecondsPerStep()...};
  return std::equal(own.begin(), own.end(),
                    kDefaultSettings.effect_speeds.begin(),
                    kDefaultSettings.effect_speeds.end());
}

// The numbers of the animations the show plays, each once.
inline std::set<uint8_t> NumbersOfTheShow() {
  std::set<uint8_t> numbers;
  for (ledcube::PlaylistEntry const& entry : kShow) {
    numbers.insert(entry.animation);
  }
  return numbers;
}

// Whether any voxel of `frame` is lit.
inline bool IsLit(ledcube::Frame const& frame) {
  bool lit{false};
  for (uint8_t z{0u}; z < 8u; z++) {
    for (uint8_t y{0u}; y < 8u; y++) {
      lit = lit || (frame.GetVoxelsX(y, z) != 0u);
    }
  }
  return lit;
}

}  // namespace firmware

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_FIRMWARE_FIRMWAREFIXTURE_H_

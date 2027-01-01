// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What test/unit/firmware/FlashLogTest.cpp shares: a log in two fake sectors
// of three records each, and the firmware's settings kept in it.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_FIRMWARE_FLASHLOGFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_FIRMWARE_FLASHLOGFIXTURE_H_

#include <gtest/gtest.h>
#include <stddef.h>
#include <stdint.h>

#include "extras/firmware/src/FlashLog.h"
#include "extras/firmware/src/Persistence.h"
#include "extras/firmware/src/Settings.h"
#include "extras/firmware/src/StoredSettings.h"
#include "test/support/TestShow.h"
#include "test/support/fakes/DimmingCubeFake.h"
#include "test/support/fakes/FlashFake.h"

namespace firmware {

using TestLog = FlashLog<FlashFake>;

class FlashLogTest : public ::testing::Test {
 protected:
  // What a log that finds nothing returns, as no block is of brightness 0.
  static constexpr uint8_t kNothing{0u};

  // A sealed block told by its brightness.
  static StoredSettings BlockOf(uint8_t brightness) {
    StoredSettings stored{};
    stored.brightness = brightness;
    Seal(stored);
    return stored;
  }

  // Writes a block of `brightness` whole, erasing the log where it is full.
  static void Write(TestLog& log, uint8_t brightness) {
    log.Start(BlockOf(brightness));
    if (log.NeedsErase()) {
      log.Erase();
    }
    log.Finish();
  }

  // The brightness of the block a log finds after a reset.
  uint8_t KeptAfterAReset() {
    TestLog log{flash_};
    StoredSettings stored{};
    return log.Read(stored) ? stored.brightness : kNothing;
  }

  FlashFake& flash() { return flash_; }

 private:
  FlashFake flash_;
};

// The firmware's show and settings on such a log.
class FlashPersistenceTest : public FlashLogTest {
 protected:
  void SetUp() override { TheSettings() = kDefaultSettings; }
  void TearDown() override { TheSettings() = kDefaultSettings; }

  // Fills the first sector, so that the next write needs the other erased.
  void FillTheLog() {
    for (uint8_t slot{0u}; slot < TestLog::kSlots; slot++) {
      Write(log_, static_cast<uint8_t>(slot + 1u));
    }
  }

  DimmingCubeFake& cube() { return cube_; }
  TestShow& show() { return show_; }
  Persistence<TestShow, TestLog>& persistence() { return persistence_; }

 private:
  TestLog log_{flash()};
  DimmingCubeFake cube_;
  TestShow show_{cube_};
  Persistence<TestShow, TestLog> persistence_{show_, log_};
};

}  // namespace firmware

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_FIRMWARE_FLASHLOGFIXTURE_H_

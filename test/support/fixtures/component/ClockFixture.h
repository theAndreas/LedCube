// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/component/ClockTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_COMPONENT_CLOCKFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_COMPONENT_CLOCKFIXTURE_H_

#include <Utl.h>
#include <stdint.h>
#include <utl/attributes.h>

#include "ledcube/animation/Player.h"
#include "ledcube/effect/AnalogClock.h"
#include "ledcube/text/TimeOfDay.h"
#include "test/support/board.h"

namespace ledcube {

// A Player of the clock, as examples/AnalogClock has.
using ClockPlayer = Player<AnalogClock>;

class ClockTest : public CleanBoard {
 protected:
  /*
   * The loop() of examples/AnalogClock: it starts the clock on `player` with
   * `time` as it is then, which the sketch's clock sets, at the start and
   * each time it is done, and updates it on the cube of `board`.
   */
  static auto StartingTheClockAnewOnceDone(Board& board, ClockPlayer& player,
                                           TimeOfDay const& time) {
    return [&board, &player, &time](uint32_t now) {
      if (player.IsDone()) {
        player.Start<AnalogClock>(time);
      }
      utl::Discard(player.Update(board.cube(), now));
    };
  }
};

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_COMPONENT_CLOCKFIXTURE_H_

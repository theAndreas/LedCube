// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/text/TurningCharactersTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_TEXT_TURNINGCHARACTERSFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_TEXT_TURNINGCHARACTERSFIXTURE_H_

#include <stdint.h>

#include "ledcube/text/TurningCharacters.h"
#include "test/support/ring_rows.h"

namespace ledcube {

/*
 * 'L' and 'F', 4 columns wide and not symmetric, so that a row shows which
 * way a character reads, and 'A', each in the middle of a face, as a Row
 * from 0 on. Read from outside, a character on the front reads from y = 0 to
 * 7, on the back from y = 7 to 0.
 */
constexpr Row kLOnTheFront{{0u, 0u, 0xFEu, 0x02u, 0x02u, 0x02u, 0u, 0u}};
constexpr Row kFOnTheFront{{0u, 0u, 0xFEu, 0x90u, 0x90u, 0x80u, 0u, 0u}};
constexpr Row kAOnTheFront{{0u, 0u, 0x7Eu, 0x88u, 0x88u, 0x7Eu, 0u, 0u}};
constexpr Row kLOnTheBack{{0u, 0u, 0x02u, 0x02u, 0x02u, 0xFEu, 0u, 0u}};
constexpr Row kFOnTheBack{{0u, 0u, 0x80u, 0x90u, 0x90u, 0xFEu, 0u, 0u}};
// The same on the sides: read from outside, a character on the left reads from
// x = 7 to 0, on the right from x = 0 to 7.
constexpr Row kLOnTheLeft{{0u, 0u, 0x02u, 0x02u, 0x02u, 0xFEu, 0u, 0u}};
constexpr Row kFOnTheRight{{0u, 0u, 0xFEu, 0x90u, 0x90u, 0x80u, 0u, 0u}};
constexpr Row kDarkRow{{0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u}};

constexpr uint16_t kStep{60u};
// The steps a pair holds before it turns, and those of a quarter turn.
constexpr uint8_t kHold{8u};
constexpr uint8_t kQuarter{7u};
// The steps of a pair's round: from its first step to where the next takes
// its place.
constexpr uint8_t kRound{4u * (kHold + kQuarter - 1u)};

// Steps `text`, in flash or in RAM, `steps` times, as a Player does once
// each step's time.
template <typename Text>
void StepTimes(BasicTurningCharacters<Text>& text, uint8_t steps) {
  for (uint8_t step{0u}; step < steps; step++) {
    text.Step();
  }
}

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_TEXT_TURNINGCHARACTERSFIXTURE_H_

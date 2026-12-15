// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/BackAndForthTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_BACKANDFORTHFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_BACKANDFORTHFIXTURE_H_

#include <stdint.h>

#include "ledcube/effect/BackAndForth.h"

namespace ledcube::internal {

// Made of a `last` known only at run time, as an effect's member is made
// when the effect is, so that the constructor runs at all.
inline BackAndForth MadeTo(uint8_t last) { return BackAndForth{last}; }

}  // namespace ledcube::internal

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_BACKANDFORTHFIXTURE_H_

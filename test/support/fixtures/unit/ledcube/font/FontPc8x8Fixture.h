// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/font/FontPc8x8Test.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_FONT_FONTPC8X8FIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_FONT_FONTPC8X8FIXTURE_H_

#include <stdint.h>
#include <utl/array.h>

namespace ledcube {

using Glyph = utl::array<uint8_t, 8>;

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_FONT_FONTPC8X8FIXTURE_H_

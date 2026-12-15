// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/font/FontSprite5x8Test.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_FONT_FONTSPRITE5X8FIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_FONT_FONTSPRITE5X8FIXTURE_H_

#include <gtest/gtest.h>
#include <stdint.h>
#include <utl/array.h>

#include <ostream>
#include <string>

namespace ledcube {

using Columns = utl::array<uint8_t, 5>;

// A code point and the glyph the font has for it.
struct GlyphCase {
  char const* name;
  uint32_t code_point;
  uint8_t width;
  Columns columns;
};

// The case's name, which ctest shows: GoogleTest would print the struct's
// bytes, its pointer to the name among them, which differ from run to run.
inline void PrintTo(GlyphCase const& sample, std::ostream* out) {
  *out << sample.name;
}

inline std::string NameOfGlyph(
    ::testing::TestParamInfo<GlyphCase> const& info) {
  return info.param.name;
}

class ReadGlyphTest : public ::testing::TestWithParam<GlyphCase> {};

// A code point the font has no glyph for.
struct MissingCase {
  char const* name;
  uint32_t code_point;
};

inline void PrintTo(MissingCase const& sample, std::ostream* out) {
  *out << sample.name;
}

inline std::string NameOfMissing(
    ::testing::TestParamInfo<MissingCase> const& info) {
  return info.param.name;
}

class ReadGlyphMissingTest : public ::testing::TestWithParam<MissingCase> {};

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_FONT_FONTSPRITE5X8FIXTURE_H_

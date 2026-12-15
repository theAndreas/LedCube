// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/text/glyph_test.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_TEXT_GLYPH_FIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_TEXT_GLYPH_FIXTURE_H_

#include <gtest/gtest.h>
#include <stdint.h>
#include <utl/array.h>

#include <ostream>
#include <string>

#include "ledcube/font/FontSprite5x8.h"

namespace ledcube::internal {

// A glyph's column, bit 0 its top pixel, and the voxels it lights along z,
// bit z for the voxel at z, the top at 7.
struct ColumnCase {
  char const* name;
  uint8_t pixels;
  uint8_t layers;
};

inline void PrintTo(ColumnCase const& sample, std::ostream* out) {
  *out << sample.name;
}

inline std::string NameOfColumn(
    ::testing::TestParamInfo<ColumnCase> const& info) {
  return info.param.name;
}

class DrawGlyphColumnTest : public ::testing::TestWithParam<ColumnCase> {};

using Columns = utl::array<uint8_t, kSpriteColumns>;

}  // namespace ledcube::internal

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_TEXT_GLYPH_FIXTURE_H_

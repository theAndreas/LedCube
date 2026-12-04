// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/text/utf8.h"

#include <gtest/gtest.h>
#include <stddef.h>
#include <stdint.h>
#include <utl/flash_string_view.h>
#include <utl/string_view.h>

#include <ostream>
#include <string>

#include "Arduino.h"

namespace ledcube::internal {
namespace {

// A text, the code point decoded at its start, and the bytes it took.
struct DecodeCase {
  char const* name;
  char const* text;
  uint32_t code_point;
  size_t length;
};

// The case's name, which ctest shows: GoogleTest would print the struct's
// bytes, its pointers among them, which differ from run to run.
void PrintTo(DecodeCase const& sample, std::ostream* out) {
  *out << sample.name;
}

std::string NameOfDecode(::testing::TestParamInfo<DecodeCase> const& info) {
  return info.param.name;
}

class DecodeUtf8Test : public ::testing::TestWithParam<DecodeCase> {};

TEST_P(DecodeUtf8Test, DecodesTheCodePointAndMovesPastIt) {
  DecodeCase const& sample{GetParam()};
  // The mock's flash is RAM, as F() makes its texts there.
  utl::flash_string_view const text{
      reinterpret_cast<__FlashStringHelper const*>(sample.text)};
  size_t position{0u};

  uint32_t const code_point{DecodeUtf8(text, &position)};

  EXPECT_EQ(code_point, sample.code_point);
  EXPECT_EQ(position, sample.length);
}

// Each invalid sequence gives the replacement character and moves one byte
// on, so that the byte after it is decoded on its own.
INSTANTIATE_TEST_SUITE_P(
    Sequences, DecodeUtf8Test,
    ::testing::Values(
        DecodeCase{"Ascii", "A", 0x41u, 1u},
        DecodeCase{"TheLastAscii", "\x7F", 0x7Fu, 1u},
        DecodeCase{"TwoBytes", "\xC3\xA4", 0xE4u, 2u},
        DecodeCase{"TheFirstOfTwoBytes", "\xC2\x80", 0x80u, 2u},
        DecodeCase{"ThreeBytes", "\xE2\x82\xAC", 0x20ACu, 3u},
        DecodeCase{"TheFirstOfThreeBytes", "\xE0\xA0\x80", 0x800u, 3u},
        DecodeCase{"FourBytes", "\xF0\x9F\x98\x80", 0x1F600u, 4u},
        DecodeCase{"TheFirstOfFourBytes", "\xF0\x90\x80\x80", 0x10000u, 4u},
        DecodeCase{"TheLastOfUnicode", "\xF4\x8F\xBF\xBF", 0x10FFFFu, 4u},
        DecodeCase{"AContinuationAlone", "\x80", kReplacementCharacter, 1u},
        DecodeCase{"ALeadOfFiveBytes", "\xF8\x88\x80\x80\x80",
                   kReplacementCharacter, 1u},
        DecodeCase{"TheByteFF", "\xFF", kReplacementCharacter, 1u},
        DecodeCase{"CutAtTheEnd", "\xE2\x82", kReplacementCharacter, 1u},
        DecodeCase{"AnAsciiForAContinuation",
                   "\xC3"
                   "A",
                   kReplacementCharacter, 1u},
        DecodeCase{"AnAsciiForTheFirstOfTwoContinuations",
                   "\xE2"
                   "A\x82",
                   kReplacementCharacter, 1u},
        DecodeCase{"TheOverlongNull", "\xC0\x80", kReplacementCharacter, 1u},
        DecodeCase{"TheFirstLeadBeyondUnicode", "\xF5\x80\x80\x80",
                   kReplacementCharacter, 1u},
        DecodeCase{"OverlongTwoBytes", "\xC1\xBF", kReplacementCharacter, 1u},
        DecodeCase{"OverlongThreeBytes", "\xE0\x9F\xBF", kReplacementCharacter,
                   1u},
        DecodeCase{"OverlongFourBytes", "\xF0\x8F\xBF\xBF",
                   kReplacementCharacter, 1u},
        DecodeCase{"ASurrogate", "\xED\xA0\x80", kReplacementCharacter, 1u},
        DecodeCase{"TheLastSurrogate", "\xED\xBF\xBF", kReplacementCharacter,
                   1u},
        DecodeCase{"OneBeforeTheSurrogates", "\xED\x9F\xBF", 0xD7FFu, 3u},
        DecodeCase{"OneBeyondTheSurrogates", "\xEE\x80\x80", 0xE000u, 3u},
        DecodeCase{"BeyondUnicode", "\xF4\x90\x80\x80", kReplacementCharacter,
                   1u}),
    NameOfDecode);

TEST(DecodeUtf8Test, DecodesFromThePositionItIsGiven) {
  utl::flash_string_view const text{F("A\xC3\xB6Z")};
  size_t position{1u};

  uint32_t const code_point{DecodeUtf8(text, &position)};

  EXPECT_EQ(code_point, 0xF6u);
  EXPECT_EQ(position, 3u);
}

// The view's end cuts the sequence, not the text's '\0' beyond it.
TEST(DecodeUtf8Test, StopsAtTheEndOfTheView) {
  utl::flash_string_view const text{F("\xC3\xA4"), 1u};
  size_t position{0u};

  uint32_t const code_point{DecodeUtf8(text, &position)};

  EXPECT_EQ(code_point, kReplacementCharacter);
  EXPECT_EQ(position, 1u);
}

TEST(DecodeUtf8Test, DecodesATextInRam) {
  utl::string_view const text{"A\xC3\xB6Z", 4u};
  size_t position{1u};

  uint32_t const code_point{DecodeUtf8(text, &position)};

  EXPECT_EQ(code_point, 0xF6u);
  EXPECT_EQ(position, 3u);
}

// The view's end cuts the sequence in RAM as in flash.
TEST(DecodeUtf8Test, StopsAtTheEndOfAViewInRam) {
  utl::string_view const text{"\xC3\xA4", 1u};
  size_t position{0u};

  uint32_t const code_point{DecodeUtf8(text, &position)};

  EXPECT_EQ(code_point, kReplacementCharacter);
  EXPECT_EQ(position, 1u);
}

}  // namespace
}  // namespace ledcube::internal

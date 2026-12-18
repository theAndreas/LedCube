// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/hardware/bam.h"

#include <avr/io.h>
#include <gtest/gtest.h>
#include <stdint.h>

#include <string>
#include <vector>

#include "ledcube/picture/Picture.h"
#include "test/support/fixtures/unit/ledcube/hardware/bam_fixture.h"

namespace ledcube::internal {
namespace {

/*!
 * Test that ToCounts() rounds up to whole counts of 8 cycles, where the
 * compiler computes it: none for none, one for one cycle, one for 8 and two
 * for 9.
 */
TEST(BamCountsTest, RoundsCyclesUpToWholeCounts) {
  static_assert(ToCounts(0u) == 0u, "no cycles take no count");
  static_assert(ToCounts(1u) == 1u, "a cycle takes a count");
  static_assert(ToCounts(8u) == 1u, "8 cycles take a count");
  static_assert(ToCounts(9u) == 2u, "9 cycles take two");

  EXPECT_EQ(ToCounts(9u), 2u);
}

/*!
 * Test that ShowLongSlice() latches plane 3, moves the match on by its slice,
 * 8 slices of plane 0 of 20 counts, and shifts in plane 2 of the layer, the
 * plane it returns.
 */
TEST_F(BamTest, ShowsAPlaneForItsSliceAndShiftsInTheNextLower) {
  Picture const picture{};
  OCR1B = 100u;

  uint8_t const next{
      ShowLongSlice<SliceRecordingChain>(picture, 5u, LongSlice{3u, 20u})};

  EXPECT_EQ(next, 2u);
  EXPECT_EQ(OCR1B, 260u);
  EXPECT_EQ(ChainSteps(), (std::vector<std::string>{"latch", "shift"}));
  EXPECT_EQ(LastShifted().frame, &picture.GetBitPlane(2u));
  EXPECT_EQ(LastShifted().layer, 5u);
}

}  // namespace
}  // namespace ledcube::internal

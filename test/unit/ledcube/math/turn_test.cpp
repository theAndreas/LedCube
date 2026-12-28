// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/math/turn.h"

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/math/sine.h"

namespace ledcube {
namespace {

/*!
 * Test that no turn leaves a point where it is.
 */
TEST(TurnTest, LeavesAPointWithoutATurn) {
  internal::PlanePoint const turned{
      internal::Turned(internal::PlanePoint{100, -50}, 0u)};

  EXPECT_EQ(turned.u, 100);
  EXPECT_EQ(turned.v, -50);
}

/*!
 * Test that a quarter turn takes u to v, and v to u on the other side.
 */
TEST(TurnTest, TurnsFromUTowardV) {
  internal::PlanePoint const turned{
      internal::Turned(internal::PlanePoint{100, 50}, kQuarterTurn)};

  EXPECT_EQ(turned.u, -50);
  EXPECT_EQ(turned.v, 100);
}

/*!
 * Test that an eighth of a turn, whose sine and cosine are 90 of 127, truncates
 * toward 0: 100 along u gives 70.9 along each, seen as 70, and -70 for -100.
 */
TEST(TurnTest, TruncatesTowardZero) {
  internal::PlanePoint const ahead{
      internal::Turned(internal::PlanePoint{100, 0}, 32u)};
  internal::PlanePoint const behind{
      internal::Turned(internal::PlanePoint{-100, 0}, 32u)};

  EXPECT_EQ(ahead.u, 70);
  EXPECT_EQ(ahead.v, 70);
  EXPECT_EQ(behind.u, -70);
  EXPECT_EQ(behind.v, -70);
}

/*!
 * Test that the farthest points stay within 16 bits: 128 along both axes, the
 * other way after half a turn, and 181 along v alone after an eighth of one.
 */
TEST(TurnTest, TurnsTheFarthestPoint) {
  internal::PlanePoint const half{
      internal::Turned(internal::PlanePoint{128, 128}, kHalfTurn)};
  internal::PlanePoint const eighth{
      internal::Turned(internal::PlanePoint{128, 128}, 32u)};

  EXPECT_EQ(half.u, -128);
  EXPECT_EQ(half.v, -128);
  EXPECT_EQ(eighth.u, 0);
  EXPECT_EQ(eighth.v, 181);
}

}  // namespace
}  // namespace ledcube

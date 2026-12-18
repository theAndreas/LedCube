// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/picture/level_test.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_PICTURE_LEVEL_FIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_PICTURE_LEVEL_FIXTURE_H_

#include <gtest/gtest.h>
#include <stdint.h>

namespace ledcube::internal {

class LevelStepTest : public ::testing::TestWithParam<uint8_t> {};

class LevelCodeTest : public ::testing::TestWithParam<uint8_t> {};

}  // namespace ledcube::internal

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_PICTURE_LEVEL_FIXTURE_H_

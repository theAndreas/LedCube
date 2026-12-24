// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/FillingBoxTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_FILLINGBOXFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_FILLINGBOXFIXTURE_H_

#include <stdint.h>

#include <set>

#include "ledcube/Frame.h"
#include "ledcube/effect/FillingBox.h"
#include "test/support/frames.h"
#include "test/support/stepping.h"

namespace ledcube {

// The numbers of voxels that `boxes` boxes, made one after another, light after
// their first step.
inline std::set<uint16_t> SizesAtTheFirstStep(uint8_t boxes) {
  std::set<uint16_t> sizes;
  for (uint8_t i{0u}; i < boxes; i++) {
    FillingBox box;
    box.Step();
    Frame frame;
    box.Draw(frame);
    sizes.insert(CountLit(frame));
  }
  return sizes;
}

// How many of `boxes` boxes, made one after another, end as they were after
// their first step.
inline uint8_t CountEndingWhereTheyBegan(uint8_t boxes) {
  uint8_t same{0u};
  for (uint8_t i{0u}; i < boxes; i++) {
    FillingBox box;
    box.Step();
    Frame first;
    box.Draw(first);
    StepBy(box, 14u);
    Frame last;
    box.Draw(last);
    bool const alike{CountDiffering(first, last) == 0u};
    same = static_cast<uint8_t>(same + (alike ? 1u : 0u));
  }
  return same;
}

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_FILLINGBOXFIXTURE_H_

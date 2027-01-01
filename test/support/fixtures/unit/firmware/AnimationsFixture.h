// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What test/unit/firmware/AnimationsTest.cpp uses beside its tests: the
// animations of the firmware by their numbers, and those its show plays.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_FIRMWARE_ANIMATIONSFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_FIRMWARE_ANIMATIONSFIXTURE_H_

#include <stddef.h>
#include <stdint.h>

#include <algorithm>
#include <array>
#include <set>
#include <tuple>
#include <utility>

#include "extras/firmware/src/Animations.h"
#include "extras/firmware/src/Settings.h"
#include "ledcube/Frame.h"
#include "ledcube/animation/Playlist.h"

namespace firmware {

// The animations of the firmware, as a tuple, to make each by its number.
using AnimationTuple = WithAnimations<std::tuple>;

// How many animations there are: the effects, the texts and the clocks.
inline constexpr size_t kAnimations{std::tuple_size_v<AnimationTuple>};

// Whether the effect of each number in `Numbers` starts at the time the
// settings as the firmware starts give it, its own.
template <size_t... Numbers>
bool StartAtTheirOwnTimes(std::index_sequence<Numbers...> /*numbers*/) {
  // Into an array first: GCC measures no decision of more than 64 conditions,
  // which a fold by && over the effects would be.
  std::array<uint16_t, sizeof...(Numbers)> const own{
      typename std::tuple_element_t<Numbers, AnimationTuple>::Base{}
          .GetMillisecondsPerStep()...};
  return std::equal(own.begin(), own.end(),
                    kDefaultSettings.effect_speeds.begin(),
                    kDefaultSettings.effect_speeds.end());
}

// The numbers of the animations the show plays, each once.
inline std::set<uint8_t> NumbersOfTheShow() {
  std::set<uint8_t> numbers;
  for (ledcube::PlaylistEntry const& entry : kShow) {
    numbers.insert(entry.animation);
  }
  return numbers;
}

// Whether any voxel of `frame` is lit.
inline bool IsLit(ledcube::Frame const& frame) {
  bool lit{false};
  for (uint8_t z{0u}; z < 8u; z++) {
    for (uint8_t y{0u}; y < 8u; y++) {
      lit = lit || (frame.GetVoxelsX(y, z) != 0u);
    }
  }
  return lit;
}

}  // namespace firmware

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_FIRMWARE_ANIMATIONSFIXTURE_H_

// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/BubblesTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_BUBBLESFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_BUBBLESFIXTURE_H_

#include <Utl.h>
#include <gtest/gtest.h>
#include <stdint.h>
#include <utl/bit.h>

#include <algorithm>

#include "ledcube/Frame.h"
#include "ledcube/effect/Bubbles.h"
#include "ledcube/effect/random.h"
#include "test/support/frames.h"

namespace ledcube {

// The corner of a bubble at `x` and `y`.
constexpr uint8_t CornerOf(uint8_t x, uint8_t y) {
  return static_cast<uint8_t>(x + (kLedsPerSide * y));
}

inline void StepBy(Bubbles& bubbles, uint16_t steps) {
  for (uint16_t i{0u}; i < steps; i++) {
    bubbles.Step();
  }
}

// What bubbles that came anew took: the corners, corner c as bit c, and the
// layers below the cube, layer -2 - i as bit i.
struct BubblesAnew {
  uint64_t corners;
  uint8_t layers_below;
};

// Adds the corner and the layer below the cube of `bubble` to `anew`.
inline BubblesAnew Adding(BubblesAnew anew, internal::Bubble bubble) {
  auto const below{static_cast<uint8_t>(-2 - bubble.layer)};
  return BubblesAnew{utl::Bit<uint64_t>::SetBit(anew.corners, bubble.corner),
                     utl::Bit<uint8_t>::SetBit(anew.layers_below, below)};
}

// What `times` bubbles made anew took.
inline BubblesAnew BubblesComingAnew(uint16_t times) {
  BubblesAnew anew{0u, 0u};
  for (uint16_t i{0u}; i < times; i++) {
    anew = Adding(anew, internal::NewBubble());
  }
  return anew;
}

// What a bubble at corner x 0, y 0 took, `times` times risen out of the top.
inline BubblesAnew BubblesRisenOut(uint16_t times) {
  BubblesAnew anew{0u, 0u};
  for (uint16_t i{0u}; i < times; i++) {
    anew = Adding(anew, internal::Risen({0u, 7}, internal::Wobble::kNone));
  }
  return anew;
}

// How often each wobble came of `times` drawn.
struct Wobbles {
  uint16_t none;
  uint16_t plus_x;
  uint16_t minus_x;
  uint16_t plus_y;
  uint16_t minus_y;
};

inline Wobbles DrawingWobbles(uint16_t times) {
  Wobbles wobbles{0u, 0u, 0u, 0u, 0u};
  for (uint16_t i{0u}; i < times; i++) {
    internal::Wobble const wobble{internal::WobbleOfChance()};
    if (wobble == internal::Wobble::kNone) {
      wobbles.none++;
    } else if (wobble == internal::Wobble::kPlusX) {
      wobbles.plus_x++;
    } else if (wobble == internal::Wobble::kMinusX) {
      wobbles.minus_x++;
    } else if (wobble == internal::Wobble::kPlusY) {
      wobbles.plus_y++;
    } else {
      wobbles.minus_y++;
    }
  }
  return wobbles;
}

// The most voxels the bubbles lit at a step, and the layers they lit over
// all steps, layer z as bit z.
struct BubblesShown {
  uint16_t most_lit;
  uint8_t layers;
};

inline BubblesShown BubblesShownOver(Bubbles& bubbles, uint16_t steps) {
  BubblesShown shown{0u, 0u};
  Frame frame;
  for (uint16_t step{0u}; step < steps; step++) {
    bubbles.Step();
    bubbles.Draw(frame);
    shown.most_lit = std::max(shown.most_lit, CountLit(frame));
    shown.layers = utl::Bit<uint8_t>::Combine(shown.layers, LitLayers(frame));
  }
  return shown;
}

/*
 * Whether `after` shows what `before` shows in layers 0 to 6 a layer higher,
 * in layers 1 to 7, as bubbles that rise straight do a step later; what comes
 * up in layer 0 does not count.
 */
inline bool IsRisenStraight(Frame const& before, Frame const& after) {
  constexpr uint8_t kAboveTheBottom{0xFEu};
  for (uint8_t x{0u}; x < kLedsPerSide; x++) {
    for (uint8_t y{0u}; y < kLedsPerSide; y++) {
      uint8_t const risen{
          utl::Bit<uint8_t>::ShiftUp(before.GetVoxelsZ(x, y), 1u)};
      uint8_t const shown{utl::Bit<uint8_t>::ReadBitGroup(
          after.GetVoxelsZ(x, y), kAboveTheBottom)};
      if (shown != risen) {
        return false;
      }
    }
  }
  return true;
}

// Steps `bubbles` `steps` times and returns at how many it did not show what
// it showed the step before a layer higher: the steps a bubble wobbled at.
inline uint16_t StepsWobbledOver(Bubbles& bubbles, uint16_t steps) {
  uint16_t wobbled{0u};
  Frame before;
  Frame after;
  for (uint16_t step{0u}; step < steps; step++) {
    bubbles.Draw(before);
    bubbles.Step();
    bubbles.Draw(after);
    if (!IsRisenStraight(before, after)) {
      wobbled++;
    }
  }
  return wobbled;
}

// Seeds the effects with each of 1 to `seeds` and returns with how many the
// first step of new bubbles showed a voxel.
inline uint16_t SeedsShowingAtTheFirstStep(uint32_t seeds) {
  uint16_t showing{0u};
  Frame frame;
  for (uint32_t seed{1u}; seed <= seeds; seed++) {
    SeedEffects(seed);
    Bubbles bubbles;
    bubbles.Step();
    bubbles.Draw(frame);
    if (CountLit(frame) != 0u) {
      showing++;
    }
  }
  return showing;
}

// Each test seeds the effects with 1.
class BubblesTest : public ::testing::Test {
 protected:
  void SetUp() override { SeedEffects(1u); }
};

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_BUBBLESFIXTURE_H_

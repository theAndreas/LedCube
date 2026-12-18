// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/FireTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_FIREFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_FIREFIXTURE_H_

#include <Utl.h>
#include <gtest/gtest.h>
#include <stdint.h>
#include <utl/bit.h>

#include <vector>

#include "ledcube/Frame.h"
#include "ledcube/effect/Fire.h"
#include "ledcube/effect/random.h"
#include "ledcube/picture/Picture.h"

namespace ledcube {

inline void StepBy(Fire& fire, uint16_t steps) {
  for (uint16_t i{0u}; i < steps; i++) {
    fire.Step();
  }
}

// The voxels of the column at `x` and `y` above the embers of the bottom
// layer, a bit each: the sparks in it.
inline uint8_t SparksAt(Frame const& frame, uint8_t x, uint8_t y) {
  constexpr uint8_t kAboveTheBottom{0xFEu};
  return utl::Bit<uint8_t>::ReadBitGroup(frame.GetVoxelsZ(x, y),
                                         kAboveTheBottom);
}

// The voxels lit in layer `z` of `frame`.
inline uint8_t CountLitInLayer(Frame const& frame, uint8_t z) {
  uint8_t lit{0u};
  for (uint8_t y{0u}; y < kLedsPerSide; y++) {
    for (uint8_t x{0u}; x < kLedsPerSide; x++) {
      lit = static_cast<uint8_t>(lit + frame.GetVoxel(x, y, z));
    }
  }
  return lit;
}

// Steps `fire` `steps` times and returns how many voxels each layer above the
// bottom, 1 to 7, showed lit over them all.
inline std::vector<uint16_t> SparksPerLayer(Fire& fire, uint16_t steps) {
  std::vector<uint16_t> counts(kLastCoordinate, 0u);
  Frame frame;
  for (uint16_t step{0u}; step < steps; step++) {
    fire.Step();
    fire.Draw(frame);
    for (uint8_t z{1u}; z < kLedsPerSide; z++) {
      uint8_t const lit{CountLitInLayer(frame, z)};
      counts[z - 1u] = static_cast<uint16_t>(counts[z - 1u] + lit);
    }
  }
  return counts;
}

// The voxels lit in `picture`, at any level.
inline uint16_t CountLit(Picture const& picture) {
  uint16_t lit{0u};
  for (uint8_t z{0u}; z < kLedsPerSide; z++) {
    for (uint8_t y{0u}; y < kLedsPerSide; y++) {
      for (uint8_t x{0u}; x < kLedsPerSide; x++) {
        lit = static_cast<uint16_t>(
            lit + ((picture.GetVoxel(x, y, z) != 0u) ? 1u : 0u));
      }
    }
  }
  return lit;
}

// The voxels lit in `frame` and dark in `picture`, or the other way round.
inline uint16_t CountUnlike(Frame const& frame, Picture const& picture) {
  uint16_t unlike{0u};
  for (uint8_t z{0u}; z < kLedsPerSide; z++) {
    for (uint8_t y{0u}; y < kLedsPerSide; y++) {
      for (uint8_t x{0u}; x < kLedsPerSide; x++) {
        bool const in_frame{frame.GetVoxel(x, y, z) != 0u};
        bool const in_picture{picture.GetVoxel(x, y, z) != 0u};
        unlike = static_cast<uint16_t>(unlike +
                                       ((in_frame != in_picture) ? 1u : 0u));
      }
    }
  }
  return unlike;
}

// Steps `fire` `steps` times and returns how many voxels its frame and its
// picture showed unlike over them all, lit in one and dark in the other.
inline uint16_t CountUnlikeOver(Fire& fire, uint16_t steps) {
  uint16_t unlike{0u};
  for (uint16_t step{0u}; step < steps; step++) {
    fire.Step();
    Frame frame;
    fire.Draw(frame);
    Picture picture;
    fire.Draw(picture);
    unlike = static_cast<uint16_t>(unlike + CountUnlike(frame, picture));
  }
  return unlike;
}

// The levels of the embers of the row at `y` of `picture`, from x 0 on.
inline std::vector<uint8_t> EmbersAt(Picture const& picture, uint8_t y) {
  std::vector<uint8_t> levels{};
  for (uint8_t x{0u}; x < kLedsPerSide; x++) {
    levels.push_back(picture.GetVoxel(x, y, 0u));
  }
  return levels;
}

// Steps `fire` `steps` times and returns how many embers a picture showed at
// each level, 0 to kMaxLevel, over them all.
inline std::vector<uint16_t> EmbersPerLevel(Fire& fire, uint16_t steps) {
  std::vector<uint16_t> counts(kMaxLevel + 1u, 0u);
  for (uint16_t step{0u}; step < steps; step++) {
    fire.Step();
    Picture picture;
    fire.Draw(picture);
    for (uint8_t y{0u}; y < kLedsPerSide; y++) {
      for (uint8_t const level : EmbersAt(picture, y)) {
        counts[level] = static_cast<uint16_t>(counts[level] + 1u);
      }
    }
  }
  return counts;
}

/*
 * Each test seeds the effects with 1: at the first step the embers are lit as
 * the rows 0x19, 0x1F, 0xEE, 0xDE, 0x1C, 0xE1, 0x41 and 0x7E of y 0 to 7, each
 * at a level of chance, and one spark comes in at layer 1, at x 6 and y 5.
 */
class FireTest : public ::testing::Test {
 protected:
  void SetUp() override { SeedEffects(1u); }
};

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_FIREFIXTURE_H_

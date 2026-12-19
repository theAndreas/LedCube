// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/SoundWaveTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_SOUNDWAVEFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_SOUNDWAVEFIXTURE_H_

#include <Utl.h>
#include <gtest/gtest.h>
#include <stdint.h>
#include <utl/array.h>
#include <utl/bit.h>

#include <algorithm>

#include "ledcube/Frame.h"
#include "ledcube/effect/SoundWave.h"
#include "ledcube/effect/random.h"
#include "test/support/frames.h"

namespace ledcube {

// The edges a wave spreads from, by their number: x 0 or 7 by bit 0, y 0 or
// 7 by bit 1.
constexpr uint8_t kEdgeAtX0Y0{0u};
constexpr uint8_t kEdgeAtX7Y0{1u};
constexpr uint8_t kEdgeAtX0Y7{2u};
constexpr uint8_t kEdgeAtX7Y7{3u};

// The radii of a wave, 0 at its edge to 10 past the opposite edge.
constexpr uint8_t kRadii{11u};

// The columns of a layer.
constexpr uint8_t kColumns{kLedsPerSide * kLedsPerSide};

// The upright edges of the cube.
constexpr uint8_t kEdges{4u};

inline void StepBy(SoundWave& wave, uint16_t steps) {
  for (uint16_t i{0u}; i < steps; i++) {
    wave.Step();
  }
}

// What waves that came anew took: the edges, edge e as bit e, the heights,
// height h as bit h - 1, and the radii, radius r as bit r.
struct WavesAnew {
  uint8_t edges;
  uint8_t heights;
  uint16_t radii;
};

// Adds the edge, the height and the radius of `wave` to `anew`.
inline WavesAnew Adding(WavesAnew anew, internal::Wave wave) {
  auto const height_bit{static_cast<uint8_t>(wave.height - 1u)};
  return WavesAnew{utl::Bit<uint8_t>::SetBit(anew.edges, wave.edge),
                   utl::Bit<uint8_t>::SetBit(anew.heights, height_bit),
                   utl::Bit<uint16_t>::SetBit(anew.radii, wave.radius)};
}

// What `times` waves made anew took.
inline WavesAnew WavesComingAnew(uint16_t times) {
  WavesAnew anew{0u, 0u, 0u};
  for (uint16_t i{0u}; i < times; i++) {
    anew = Adding(anew, internal::NewWave());
  }
  return anew;
}

// What `wave` took, `times` times spread.
inline WavesAnew WavesSpreadFrom(internal::Wave wave, uint16_t times) {
  WavesAnew anew{0u, 0u, 0u};
  for (uint16_t i{0u}; i < times; i++) {
    anew = Adding(anew, internal::Spread(wave));
  }
  return anew;
}

// The columns of the bottom layer that the waves of the radii 0 to 10 from
// `edge`, a wall of a layer, lit other than once.
inline uint8_t ColumnsNotLitOnce(uint8_t edge) {
  utl::array<uint8_t, kColumns> times{};
  Frame frame;
  for (uint8_t radius{0u}; radius < kRadii; radius++) {
    frame.ClearVoxels();
    internal::DrawWave({edge, 1u, radius}, frame);
    for (uint8_t y{0u}; y < kLedsPerSide; y++) {
      for (uint8_t x{0u}; x < kLedsPerSide; x++) {
        auto const column{static_cast<uint8_t>(x + (kLedsPerSide * y))};
        times[column] =
            static_cast<uint8_t>(times[column] + frame.GetVoxel(x, y, 0u));
      }
    }
  }
  uint8_t not_once{0u};
  for (uint8_t const time : times) {
    if (time != 1u) {
      not_once++;
    }
  }
  return not_once;
}

// The fewest voxels the wave from `edge` of a wall of a layer lit at any of
// its radii.
inline uint16_t FewestLitAtARadius(uint8_t edge) {
  uint16_t fewest{kColumns};
  Frame frame;
  for (uint8_t radius{0u}; radius < kRadii; radius++) {
    frame.ClearVoxels();
    internal::DrawWave({edge, 1u, radius}, frame);
    fewest = std::min(fewest, CountLit(frame));
  }
  return fewest;
}

// The x and the y of the edge column `edge`.
constexpr uint8_t EdgeX(uint8_t edge) {
  return utl::Bit<uint8_t>::ReadBit(edge, 0u) ? kLastCoordinate : 0u;
}

constexpr uint8_t EdgeY(uint8_t edge) {
  return utl::Bit<uint8_t>::ReadBit(edge, 1u) ? kLastCoordinate : 0u;
}

// The edge columns `frame` lights a voxel in, edge e as bit e.
inline uint8_t EdgesLit(Frame const& frame) {
  uint8_t edges{0u};
  for (uint8_t edge{0u}; edge < kEdges; edge++) {
    if (frame.GetVoxelsZ(EdgeX(edge), EdgeY(edge)) != 0u) {
      edges = utl::Bit<uint8_t>::SetBit(edges, edge);
    }
  }
  return edges;
}

// Whether `column`, the voxels of a column along z, is a wall from the bottom
// up: one to eight voxels from layer 0 on, with none dark between them.
inline bool IsAWallFromTheBottom(uint8_t column) {
  for (uint8_t dark{0u}; dark < kLedsPerSide; dark++) {
    if (column == utl::Bit<uint8_t>::ShiftDown(internal::kRowLit, dark)) {
      return true;
    }
  }
  return false;
}

// Whether `frame` lights a wall from the bottom up at a single edge column,
// `edges` the edge columns it lights, and nothing beside it.
inline bool IsAWallAtASingleEdge(Frame const& frame, uint8_t edges) {
  for (uint8_t edge{0u}; edge < kEdges; edge++) {
    if (edges == utl::Bit<uint8_t>::ToMask(edge)) {
      uint8_t const column{frame.GetVoxelsZ(EdgeX(edge), EdgeY(edge))};
      Frame wall;
      wall.SetVoxelsZ(EdgeX(edge), EdgeY(edge), column);
      return IsAWallFromTheBottom(column) &&
             (CountDiffering(frame, wall) == 0u);
    }
  }
  return false;
}

/*
 * What the first step of each of a number of waves showed: the edge columns
 * lit, edge e as bit e; the layers lit, layer z as bit z; and at how many of
 * those steps the frame was other than a wall from the bottom up at a single
 * edge column.
 */
struct WaveStarts {
  uint8_t edges;
  uint8_t layers;
  uint16_t others;
};

// Steps `wave` through `waves` waves, from the first step of the first.
inline WaveStarts WaveStartsOver(SoundWave& wave, uint16_t waves) {
  WaveStarts starts{0u, 0u, 0u};
  Frame frame;
  for (uint16_t i{0u}; i < waves; i++) {
    wave.Step();
    wave.Draw(frame);
    uint8_t const edges{EdgesLit(frame)};
    if (!IsAWallAtASingleEdge(frame, edges)) {
      starts.others++;
    }
    starts.edges = utl::Bit<uint8_t>::Combine(starts.edges, edges);
    starts.layers = utl::Bit<uint8_t>::Combine(starts.layers, LitLayers(frame));
    StepBy(wave, kRadii - 1u);
  }
  return starts;
}

// Each test seeds the effects with 1.
class SoundWaveTest : public ::testing::Test {
 protected:
  void SetUp() override { SeedEffects(1u); }
};

// A wave from each of the four edges.
class WaveFromAnEdgeTest : public ::testing::TestWithParam<uint8_t> {};

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_SOUNDWAVEFIXTURE_H_

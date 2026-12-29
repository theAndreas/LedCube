// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Sailboat.h"

#include <Utl.h>
#include <avr/pgmspace.h>
#include <stdint.h>
#include <utl/array.h>
#include <utl/flash_span.h>

#include "ledcube/Frame.h"
#include "ledcube/math/sine.h"
#include "ledcube/math/turn.h"

namespace ledcube {
namespace {

using Settings = internal::SailboatSettings;

// Places are in 16ths of a voxel.
constexpr int16_t kParts{16};
constexpr int16_t kHalf{kParts / 2};
constexpr int16_t kMiddle{(kLastCoordinate * kParts) / 2};

// The height of the water at rest, and how high a wave rises above it.
constexpr int16_t kLevel{14};
constexpr int16_t kWaveHeight{16};
constexpr uint8_t kAnglePerVoxel{(2u * kHalfTurn) / kLedsPerSide};
constexpr uint8_t kAngleOfTheMiddle{kHalfTurn - (kAnglePerVoxel / 2u)};

// By how much the boat pitches on the flank of a wave, in 256ths of a turn.
constexpr int16_t kPitch{12};

// The boat is two voxels wide, and its keel dips into the water.
constexpr uint8_t kPort{3u};
constexpr uint8_t kStarboard{4u};
constexpr int16_t kKeel{10};
// Its rows of points, half a voxel apart so that a pitch leaves no gap.
constexpr int16_t kStride{kHalf};

/*
 * A row of points of the boat, in strides: how high it lies above the keel, and
 * from where to where it runs along the boat, 0 its middle.
 */
struct Row {
  int8_t height;
  int8_t start;
  int8_t end;
};

// The hull, wider at its rim, and the sail, up to its tip.
constexpr utl::array<Row, 2> kHull PROGMEM{{{0, -4, 4}, {2, -6, 6}}};
constexpr utl::array<Row, 7> kSail PROGMEM{{{3, 0, 0},
                                            {4, -1, 4},
                                            {5, -1, 3},
                                            {6, -1, 2},
                                            {7, -1, 2},
                                            {8, -1, 1},
                                            {9, -1, 0}}};

// The height of the water at `angle` of a wave.
int16_t WaterAt(uint8_t angle) {
  return static_cast<int16_t>(
      kLevel + ((kWaveHeight * Sine(angle)) / internal::kWavePeak));
}

constexpr uint8_t ToVoxel(int16_t place) {
  return static_cast<uint8_t>((place + kHalf) / kParts);
}

// How the boat lies: the height of its keel, and the angle of its pitch.
struct Lie {
  int16_t keel;
  uint8_t pitch;
};

// Lights `row` of the boat in the plane at `y`.
void DrawRow(Frame& frame, Row row, Lie lie, uint8_t y) {
  for (int8_t i{row.start}; i <= row.end; i++) {
    internal::PlanePoint const aboard{
        static_cast<int16_t>(i * kStride),
        static_cast<int16_t>(row.height * kStride)};
    internal::PlanePoint const place{internal::Turned(aboard, lie.pitch)};
    auto const z{static_cast<uint8_t>((lie.keel + place.v + kHalf) / kParts)};
    frame.SetVoxel(ToVoxel(static_cast<int16_t>(kMiddle + place.u)), y, z);
  }
}

// Lights the surface of the water, whose wave stands at `phase`.
void DrawWater(Frame& frame, uint8_t phase) {
  for (uint_fast8_t i{0u}; i < kLedsPerSide; i++) {
    auto const x{static_cast<uint8_t>(i)};
    auto const angle{static_cast<uint8_t>((x * kAnglePerVoxel) - phase)};
    uint8_t const z{ToVoxel(WaterAt(angle))};
    for (uint_fast8_t y{0u}; y < kLedsPerSide; y++) {
      frame.SetVoxel(x, static_cast<uint8_t>(y), z);
    }
  }
}

}  // namespace

Sailboat::Sailboat(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void Sailboat::Step() {
  phase_ = static_cast<uint8_t>(phase_ + Settings::kAnglePerStep);
}

void Sailboat::Draw(Frame& frame) const {
  frame.ClearVoxels();
  DrawWater(frame, phase_);
  auto const angle{static_cast<uint8_t>(kAngleOfTheMiddle - phase_)};
  // It pitches as steeply as the wave under it.
  auto const pitch{
      static_cast<uint8_t>((kPitch * Cosine(angle)) / internal::kWavePeak)};
  int16_t keel{WaterAt(angle)};
  keel += kKeel;
  Lie const lie{keel, pitch};
  for (Row const row : utl::flash_span<Row>{kHull}) {
    DrawRow(frame, row, lie, kPort);
    DrawRow(frame, row, lie, kStarboard);
  }
  for (Row const row : utl::flash_span<Row>{kSail}) {
    DrawRow(frame, row, lie, kPort);
  }
}

}  // namespace ledcube

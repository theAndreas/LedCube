// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/VibratingPlate.h"

#include <Utl.h>
#include <avr/pgmspace.h>
#include <stdint.h>
#include <utl/array.h>
#include <utl/flash_span.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/columns.h"
#include "ledcube/math/sine.h"

namespace ledcube {
namespace {

using Settings = internal::VibratingPlateSettings;

// Half waves along a side of the plate.
struct HalfWaves {
  uint8_t count;
};

/*
 * A figure of a square plate with free edges: `waves` along one side and
 * `waves_across` along the other, and the same with the sides swapped,
 * added or, where `is_difference`, taken away.
 */
struct Figure {
  HalfWaves waves;
  HalfWaves waves_across;
  bool is_difference;
};

// Up to two half waves a side, as more of them do not read on 8 voxels.
constexpr uint8_t kFigures{5u};
constexpr utl::array<Figure, kFigures> kFigureTable PROGMEM{
    {{{1u}, {1u}, false},
     {{2u}, {0u}, true},
     {{2u}, {1u}, false},
     {{2u}, {0u}, false},
     {{2u}, {2u}, false}}};

// Half a turn of the swell from flat to flat, a 256th of a turn a step.
constexpr uint8_t kStepsPerFigure{kHalfTurn};

// The product of two values of Sine() or Cosine(), where 127 stands for 1.
int8_t Product(int8_t a, int8_t b) {
  return static_cast<int8_t>((a * b) / internal::kWavePeak);
}

// The wave of `waves` at `coordinate`, whose voxel lies half
// a voxel within the edge.
int8_t WaveAt(HalfWaves waves, uint8_t coordinate) {
  constexpr uint8_t kAnglePerHalfVoxel{kHalfTurn / (2u * kLedsPerSide)};
  auto const half_voxels{static_cast<uint8_t>((2u * coordinate) + 1u)};
  return Cosine(
      static_cast<uint8_t>(waves.count * half_voxels * kAnglePerHalfVoxel));
}

// How far `column` of the plate swings in `figure`, -127 to 127.
int8_t ReachAt(Figure figure, Voxel column) {
  int8_t const one{Product(WaveAt(figure.waves, column.x),
                           WaveAt(figure.waves_across, column.y))};
  int8_t const other{Product(WaveAt(figure.waves_across, column.x),
                             WaveAt(figure.waves, column.y))};
  auto const both{figure.is_difference ? (one - other) : (one + other)};
  return static_cast<int8_t>(both / 2);
}

// How far the plate is swung out at `step`, -127 to 127.
int8_t SwingAt(uint8_t step) {
  constexpr uint8_t kSwingPerStep{2u * Settings::kSwingsPerFigure};
  static_assert(kSwingPerStep <= (kQuarterTurn / 2u),
                "a swing of 8 steps or more, so that it reads as one");
  int8_t const swing{Sine(static_cast<uint8_t>(step * kSwingPerStep))};
  return Product(Sine(step), swing);
}

}  // namespace

VibratingPlate::VibratingPlate(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void VibratingPlate::Step() {
  step_++;
  if (step_ == kStepsPerFigure) {
    step_ = 0u;
    figure_ = static_cast<uint8_t>((figure_ + 1u) % kFigures);
  }
}

void VibratingPlate::Draw(Frame& frame) const {
  frame.ClearVoxels();
  Figure const figure{utl::flash_span<Figure>{kFigureTable}[figure_]};
  int8_t const swing{SwingAt(step_)};
  internal::ForEachColumn([&frame, figure, swing](Voxel column) {
    int8_t const height{Product(ReachAt(figure, column), swing)};
    frame.SetVoxel(column.x, column.y, ToCoordinate(height));
  });
}

}  // namespace ledcube

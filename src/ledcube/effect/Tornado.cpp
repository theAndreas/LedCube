// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Tornado.h"

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/math/sine.h"

namespace ledcube {
namespace {

constexpr uint8_t kAnglePerStep{8u};
/*
 * Half a turn over the cube's 8 layers. An eighth, a turn over them, would put
 * each voxel halfway between two strands of the layer below, a lattice rather
 * than a spiral.
 */
constexpr uint8_t kAnglePerLayer{16u};
constexpr uint8_t kStrands{4u};
constexpr uint8_t kAngleBetweenStrands{kQuarterTurn};
// The middle of the cube, 3.5, in 254ths of a voxel, as Sine() gives them.
constexpr int16_t kMiddle{internal::kWavePeak * kLastCoordinate};

/*
 * The coordinate of `wave`, a value of Sine() or Cosine(), on a circle of
 * `diameter` voxels about the middle, 3.5, rounded: the middle and the half
 * step that rounds in 254ths of a voxel, at most 889 + 889 + 127, 1905, within
 * an int of 16 bits (T-19). For a diameter of 7 it is ToCoordinate().
 */
uint8_t ToCoordinateOnACircle(int8_t wave, uint8_t diameter) {
  int_fast16_t const offset{static_cast<int_fast16_t>(diameter * wave)};
  auto const scaled{
      static_cast<int_fast16_t>(kMiddle + offset + internal::kWavePeak)};
  return static_cast<uint8_t>(scaled / internal::kWaveRange);
}

// Lights the voxel of layer `z` at `angle` on the circle of a diameter of `z`.
void LightOnTheFunnel(Frame& frame, uint8_t angle, uint8_t z) {
  uint8_t const x{ToCoordinateOnACircle(Cosine(angle), z)};
  uint8_t const y{ToCoordinateOnACircle(Sine(angle), z)};
  frame.SetVoxelFast(x, y, z);
}

}  // namespace

void Tornado::Step() { phase_ = static_cast<uint8_t>(phase_ + kAnglePerStep); }

void Tornado::Draw(Frame& frame) const {
  frame.ClearVoxels();
  for (uint_fast8_t z{0u}; z < kLedsPerSide; z++) {
    auto const layer{static_cast<uint8_t>(z)};
    auto const twist{static_cast<uint8_t>(layer * kAnglePerLayer)};
    for (uint_fast8_t strand{0u}; strand < kStrands; strand++) {
      auto const apart{static_cast<uint8_t>(strand * kAngleBetweenStrands)};
      auto const angle{static_cast<uint8_t>(phase_ + twist + apart)};
      LightOnTheFunnel(frame, angle, layer);
    }
  }
}

}  // namespace ledcube

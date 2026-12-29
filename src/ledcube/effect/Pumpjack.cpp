// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Pumpjack.h"

#include <Utl.h>
#include <stdint.h>
#include <utl/attributes.h>

#include "ledcube/Frame.h"
#include "ledcube/graphics/draw.h"
#include "ledcube/math/sine.h"

namespace ledcube {
namespace {

using Settings = internal::PumpjackSettings;

// The two rows along y of the beam, and those of the stand's legs beside it.
constexpr uint8_t kBeam{3u};
constexpr uint8_t kBesideTheBeam{4u};
constexpr uint8_t kNearLegs{2u};
constexpr uint8_t kFarLegs{5u};

// The beam's height in the middle, and how far its ends go up and down.
constexpr uint8_t kPivot{5u};
constexpr uint8_t kNod{2u};
static_assert((kPivot + kNod) <= kLastCoordinate, "a beam within the cube");

// Where the legs of the stand meet, and how far apart they are on the floor.
constexpr uint8_t kTopOfTheLegs{3u};
constexpr uint8_t kNearFoot{2u};
constexpr uint8_t kFarFoot{5u};

// The height of an end of the beam at a wave of its nod.
uint8_t HeightOfTheEnd(int8_t wave) {
  // Above 0 before the division, which rounds to the nearest voxel then.
  int16_t const nod{static_cast<int16_t>(wave * kNod)};
  constexpr int16_t kZero{kPivot * internal::kWavePeak};
  constexpr int16_t kHalf{internal::kWavePeak / 2};
  return static_cast<uint8_t>((kZero + nod + kHalf) / internal::kWavePeak);
}

// Lights the stand in the row `y`: two legs that lean against each other.
void DrawLegs(Frame& frame, uint8_t y) {
  // None of them can fail: they lie within the cube.
  utl::Discard(DrawLine(frame, Voxel{kNearFoot, y, 0u},
                        Voxel{kTopOfTheLegs, y, kPivot}));
  utl::Discard(DrawLine(frame, Voxel{kFarFoot, y, 0u},
                        Voxel{kTopOfTheLegs + 1u, y, kPivot}));
}

}  // namespace

Pumpjack::Pumpjack(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void Pumpjack::Step() {
  angle_ = static_cast<uint8_t>(angle_ + Settings::kAnglePerStep);
}

void Pumpjack::Draw(Frame& frame) const {
  frame.ClearVoxels();
  DrawLegs(frame, kNearLegs);
  DrawLegs(frame, kFarLegs);
  int8_t const wave{Sine(angle_)};
  uint8_t const weight{HeightOfTheEnd(wave)};
  auto const head{static_cast<uint8_t>((2u * kPivot) - weight)};
  for (uint8_t y{kBeam}; y <= kBesideTheBeam; y++) {
    // Cannot fail: the beam lies within the cube.
    utl::Discard(
        DrawLine(frame, Voxel{0u, y, head}, Voxel{kLastCoordinate, y, weight}));
    // The pump's head and the weight that balances it hang from its ends.
    frame.SetVoxel(0u, y, static_cast<uint8_t>(head - 1u));
    frame.SetVoxel(kLastCoordinate, y, static_cast<uint8_t>(weight - 1u));
  }
  for (uint8_t z{0u}; z < head; z++) {
    frame.SetVoxel(0u, kBeam, z);
  }
}

}  // namespace ledcube

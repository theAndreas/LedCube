// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Candle.h"

#include <Utl.h>
#include <stdint.h>
#include <utl/attributes.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/random.h"
#include "ledcube/graphics/draw.h"

namespace ledcube {
namespace {

using Settings = internal::CandleSettings;

// The radius of the candle, in half voxels, as DrawCircle() takes it.
constexpr uint8_t kRadius{4u};

// The flame leans by a voxel to either side at the most: three places.
constexpr uint8_t kLeans{3u};
constexpr uint8_t kLeastLean{internal::kFlameUpright - 1u};

// The corner of a flame that leans by chance, along an axis.
uint8_t LeanOfChance() {
  return static_cast<uint8_t>(kLeastLean + internal::DrawnBelow(kLeans));
}

// Lights a layer of the flame: 2 x 2 voxels from `corner` on.
void DrawLayerOfTheFlame(Frame& frame, Voxel corner) {
  Voxel const opposite{static_cast<uint8_t>(corner.x + 1u),
                       static_cast<uint8_t>(corner.y + 1u), corner.z};
  // Cannot fail: the flame lies within the cube.
  utl::Discard(DrawBox(frame, corner, opposite, BoxStyle::kFilled));
}

}  // namespace

Candle::Candle(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void Candle::Step() {
  burnt_++;
  if (burnt_ == Settings::kStepsPerLayer) {
    burnt_ = 0u;
    layers_--;
  }
  if (layers_ == 0u) {
    layers_ = internal::kLayersOfACandle;
  }
  if (internal::HappensOneIn(Settings::kStepsPerFlicker)) {
    flame_x_ = LeanOfChance();
    flame_y_ = LeanOfChance();
    is_tall_ = internal::HappensOneIn(2u);
  }
}

void Candle::Draw(Frame& frame) const {
  frame.ClearVoxels();
  for (uint8_t z{0u}; z < layers_; z++) {
    // Cannot fail: the candle lies within the cube.
    utl::Discard(
        DrawCircle(frame, Plane{Axis::kZ, z}, kRadius, CircleStyle::kFilled));
  }
  constexpr uint8_t kUpright{internal::kFlameUpright};
  uint8_t z{layers_};
  // The wick, and from it upward the flame, which leans above its first layer.
  frame.SetVoxel(kUpright, kUpright, z);
  z++;
  DrawLayerOfTheFlame(frame, Voxel{kUpright, kUpright, z});
  z++;
  if (is_tall_) {
    DrawLayerOfTheFlame(frame, Voxel{flame_x_, flame_y_, z});
    z++;
  }
  frame.SetVoxel(flame_x_, flame_y_, z);
}

}  // namespace ledcube

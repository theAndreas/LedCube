// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/DigitalRain.h"

#include <Utl.h>
#include <avr/pgmspace.h>
#include <stdint.h>
#include <utl/array.h>
#include <utl/flash_span.h>

#include "ledcube/Frame.h"
#include "ledcube/picture/Picture.h"

namespace ledcube {
namespace {

using Settings = internal::DigitalRainSettings;

// The voxels of a streak on a picture, and their levels from its head up, in
// flash (AVR-1).
constexpr uint8_t kFadeLength{5u};
constexpr utl::array<uint8_t, kFadeLength> kFade PROGMEM{
    {kMaxLevel, 6u, 3u, 2u, 1u}};

// Sets `voxel` of `picture` to `level`, unless it is brighter already.
void Brighten(Picture& picture, Voxel const& voxel, uint8_t level) {
  if (level > picture.GetVoxel(voxel.x, voxel.y, voxel.z)) {
    picture.SetVoxel(voxel.x, voxel.y, voxel.z, Pen{level});
  }
}

}  // namespace

DigitalRain::DigitalRain(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void DigitalRain::Step() { drops_.Step(); }

void DigitalRain::Draw(Frame& frame) const {
  frame.ClearVoxels();
  drops_.ForEachInCube([&frame](Voxel const& head) {
    for (uint_fast8_t i{0u}; i < Settings::kLength; i++) {
      auto const z{static_cast<uint8_t>(head.z + i)};
      if (z < kLedsPerSide) {
        frame.SetVoxel(head.x, head.y, z);
      }
    }
  });
}

void DigitalRain::Draw(Picture& picture) const {
  picture.ClearVoxels();
  utl::flash_span<uint8_t> const fade{kFade};
  drops_.ForEachInCube([&picture, &fade](Voxel const& head) {
    for (uint_fast8_t i{0u}; i < kFadeLength; i++) {
      auto const z{static_cast<uint8_t>(head.z + i)};
      if (z < kLedsPerSide) {
        Brighten(picture, Voxel{head.x, head.y, z}, fade[i]);
      }
    }
  });
}

}  // namespace ledcube

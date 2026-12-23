// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Heartbeat.h"

#include <Utl.h>
#include <avr/pgmspace.h>
#include <stdint.h>
#include <utl/array.h>
#include <utl/flash_span.h>

#include "ledcube/Frame.h"
#include "ledcube/graphics/draw.h"

namespace ledcube {
namespace {

constexpr uint8_t kPictures{21u};

// The radius of each picture, in half voxels: "ba" up to 7 and back, "dum" up
// to 6 and back, then the rest at 3.
constexpr utl::array<uint8_t, kPictures> kRadii PROGMEM{
    {3u, 5u, 7u, 7u, 5u, 3u, 5u, 6u, 5u, 3u, 3u,
     3u, 3u, 3u, 3u, 3u, 3u, 3u, 3u, 3u, 3u}};

constexpr uint8_t kLastPicture{kPictures - 1u};

}  // namespace

Heartbeat::Heartbeat(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void Heartbeat::Step() {
  if (picture_ < kLastPicture) {
    picture_ = static_cast<uint8_t>(picture_ + 1u);
  }
}

void Heartbeat::Draw(Frame& frame) const {
  frame.ClearVoxels();
  uint8_t const radius{utl::flash_span<uint8_t>{kRadii}[picture_]};
  // Cannot fail: the style is named.
  DrawSphere(frame, radius, SphereStyle::kShell);
}

bool Heartbeat::IsDone() const { return picture_ == kLastPicture; }

}  // namespace ledcube

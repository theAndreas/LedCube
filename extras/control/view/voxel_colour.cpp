// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "extras/control/view/voxel_colour.h"

#include <stdint.h>

#include "ledcube/hardware/brightness.h"

namespace control {

namespace {

// A channel of a dark and of a lit voxel.
struct Channel {
  uint8_t dark;
  uint8_t lit;
};

// The channel `share` of the way from dark to lit, in 255ths.
uint8_t Between(Channel channel, uint8_t share) {
  int const span{static_cast<int>(channel.lit) -
                 static_cast<int>(channel.dark)};
  int const step{(span * share) / ledcube::kMaxFineBrightness};
  return static_cast<uint8_t>(channel.dark + step);
}

}  // namespace

Rgb VoxelColour(bool lit, uint8_t brightness) {
  if (!lit) {
    return kDark;
  }
  return Rgb{Between(Channel{kDark.red, kLit.red}, brightness),
             Between(Channel{kDark.green, kLit.green}, brightness),
             Between(Channel{kDark.blue, kLit.blue}, brightness)};
}

}  // namespace control

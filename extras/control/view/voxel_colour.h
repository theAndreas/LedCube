// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// The colours the window draws the cube in, as the simulator in the browser
// does.

#ifndef LEDCUBE_EXTRAS_CONTROL_VIEW_VOXEL_COLOUR_H_
#define LEDCUBE_EXTRAS_CONTROL_VIEW_VOXEL_COLOUR_H_

#include <stdint.h>

namespace control {

// A colour, by its red, green and blue, 0 to 255 each.
struct Rgb {
  uint8_t red;
  uint8_t green;
  uint8_t blue;

  friend bool operator==(Rgb a, Rgb b) {
    return (a.red == b.red) && (a.green == b.green) && (a.blue == b.blue);
  }
  friend bool operator!=(Rgb a, Rgb b) { return !(a == b); }
};

// Behind the cube, a dark voxel, and one lit at the full brightness.
inline constexpr Rgb kBackground{0x0Bu, 0x0Fu, 0x14u};
inline constexpr Rgb kDark{0x26u, 0x30u, 0x3Cu};
inline constexpr Rgb kLit{0x5Eu, 0xC8u, 0xFFu};

/*
 * Returns the colour of a voxel: kDark unless `lit`, else between kDark and
 * kLit by `brightness`, the level of message 2, 0 to 255. The level is the
 * brightness as the eye sees it, so the colour steps by it alike.
 */
Rgb VoxelColour(bool lit, uint8_t brightness);

}  // namespace control

#endif  // LEDCUBE_EXTRAS_CONTROL_VIEW_VOXEL_COLOUR_H_

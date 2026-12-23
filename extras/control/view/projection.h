// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// Where the voxels of the cube lie in a window that shows it in 3D, seen
// from a point the user turns about it.

#ifndef LEDCUBE_EXTRAS_CONTROL_VIEW_PROJECTION_H_
#define LEDCUBE_EXTRAS_CONTROL_VIEW_PROJECTION_H_

#include <stdint.h>

#include <vector>

namespace control {

/*
 * The angles the cube is turned by, in radians: `yaw` about the vertical
 * axis, positive to turn it to the right, so that its left side comes into
 * view, and `pitch` about the horizontal, positive to tip its top towards
 * the eye. A float, as the window draws in pixels on
 * the host alone, where sin() and cos() take one (H-7).
 */
struct ViewAngles {
  float yaw;
  float pitch;
};

// A little to the right and above the front, as the simulator in the browser
// starts.
inline constexpr ViewAngles kFirstView{-0.4F, 0.35F};

// The size of the window, in pixels.
struct Viewport {
  int width;
  int height;
};

// How far the pointer moved while it dragged, in pixels.
struct Drag {
  int right;
  int down;
};

/*
 * A voxel as the window draws it: its centre and radius in pixels, its
 * distance from the eye in the cube's units, by which the voxels are drawn
 * from the back to the front, and its position in the cube.
 */
struct ProjectedVoxel {
  float x;
  float y;
  float radius;
  float distance;
  uint8_t voxel_x;
  uint8_t voxel_y;
  uint8_t voxel_z;
};

/*
 * Returns the 512 voxels seen at `view` in `viewport`, the farthest first, so
 * that each nearer one is drawn over those behind it. The cube is seen as the
 * library names its sides: its front at x = 0, its left at y = 0 and its top
 * at z = 7, filling most of the shorter side of the viewport.
 */
std::vector<ProjectedVoxel> ProjectVoxels(ViewAngles view, Viewport viewport);

/*
 * Returns `view` turned by `drag`, as the pointer takes the cube along: to
 * the right by a drag to the right, its top towards the eye by a drag down.
 * The pitch is held within a quarter turn either way, so that the top stays
 * up.
 */
ViewAngles Turn(ViewAngles view, Drag drag);

}  // namespace control

#endif  // LEDCUBE_EXTRAS_CONTROL_VIEW_PROJECTION_H_

// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "extras/control/view/projection.h"

#include <stdint.h>

#include <algorithm>
#include <cmath>
#include <vector>

#include "ledcube/Frame.h"

namespace control {

namespace {

// The middle of a side, between its fourth and fifth voxel.
constexpr float kCentre{(static_cast<float>(ledcube::kLedsPerSide) - 1.0F) /
                        2.0F};
// How far the eye is from the middle of the cube, in the distance of two
// voxels: far enough that the back looks only a little smaller.
constexpr float kEyeDistance{20.0F};
// The share of the shorter side of the viewport the cube's side takes.
constexpr float kFill{0.6F};
// A voxel's radius, in the distance of two voxels, as the browser draws it.
constexpr float kLedRadius{0.14F};
// How far a pixel of a drag turns the cube.
constexpr float kRadiansPerPixel{0.01F};
constexpr float kQuarterTurn{1.5707964F};

// A point in the cube's units about its middle: to the right, up, and
// towards the eye.
struct Point {
  float right;
  float up;
  float towards;
};

// The voxel at `x`, `y` and `z` as the library names its sides: x from the
// front to the back, y from the left to the right, z up.
Point Place(uint8_t x, uint8_t y, uint8_t z) {
  return Point{static_cast<float>(y) - kCentre, static_cast<float>(z) - kCentre,
               kCentre - static_cast<float>(x)};
}

// `point` turned by `view`: first about the vertical axis, then tipped.
Point Rotate(Point point, ViewAngles view) {
  float const yaw_sin{std::sin(view.yaw)};
  float const yaw_cos{std::cos(view.yaw)};
  float const right{(point.right * yaw_cos) + (point.towards * yaw_sin)};
  float const turned{(point.towards * yaw_cos) - (point.right * yaw_sin)};
  float const pitch_sin{std::sin(view.pitch)};
  float const pitch_cos{std::cos(view.pitch)};
  float const up{(point.up * pitch_cos) - (turned * pitch_sin)};
  float const towards{(turned * pitch_cos) + (point.up * pitch_sin)};
  return Point{right, up, towards};
}

// The voxel at `point`, seen in perspective, at `pixels` of the viewport for
// a unit at the middle of the cube.
ProjectedVoxel See(Point point, Viewport viewport, float pixels) {
  float const distance{kEyeDistance - point.towards};
  float const scale{pixels * (kEyeDistance / distance)};
  float const middle_x{static_cast<float>(viewport.width) / 2.0F};
  float const middle_y{static_cast<float>(viewport.height) / 2.0F};
  return ProjectedVoxel{middle_x + (point.right * scale),
                        middle_y - (point.up * scale),
                        kLedRadius * scale,
                        distance,
                        0u,
                        0u,
                        0u};
}

}  // namespace

std::vector<ProjectedVoxel> ProjectVoxels(ViewAngles view, Viewport viewport) {
  int const shorter{std::min(viewport.width, viewport.height)};
  float const pixels{(static_cast<float>(shorter) * kFill) /
                     static_cast<float>(ledcube::kLedsPerSide)};
  std::vector<ProjectedVoxel> voxels;
  for (uint8_t z{0u}; z < ledcube::kLedsPerSide; z++) {
    for (uint8_t y{0u}; y < ledcube::kLedsPerSide; y++) {
      for (uint8_t x{0u}; x < ledcube::kLedsPerSide; x++) {
        ProjectedVoxel voxel{
            See(Rotate(Place(x, y, z), view), viewport, pixels)};
        voxel.voxel_x = x;
        voxel.voxel_y = y;
        voxel.voxel_z = z;
        voxels.push_back(voxel);
      }
    }
  }
  std::stable_sort(voxels.begin(), voxels.end(),
                   [](ProjectedVoxel const& a, ProjectedVoxel const& b) {
                     return a.distance > b.distance;
                   });
  return voxels;
}

ViewAngles Turn(ViewAngles view, Drag drag) {
  float const yaw{view.yaw +
                  (static_cast<float>(drag.right) * kRadiansPerPixel)};
  float const pitch{view.pitch +
                    (static_cast<float>(drag.down) * kRadiansPerPixel)};
  return ViewAngles{yaw, std::clamp(pitch, -kQuarterTurn, kQuarterTurn)};
}

}  // namespace control

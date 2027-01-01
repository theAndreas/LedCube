// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief A voxel's coordinates by the index of their axis, for the library's
 *        own loops over the axes.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_GRAPHICS_POINT_H_
#define LEDCUBE_SRC_LEDCUBE_GRAPHICS_POINT_H_

#include <Utl.h>
#include <stdint.h>
#include <utl/array.h>
#include <utl/utility.h>

#include "ledcube/Frame.h"

namespace ledcube {
namespace internal {

// The axes of the cube.
constexpr uint8_t kAxes{3u};

// x at the index of Axis::kX, y of kY, z of kZ.
using Point = utl::array<uint8_t, kAxes>;

static_assert(utl::to_underlying(Axis::kX) == 0u, "Axis: kX is 0");
static_assert(utl::to_underlying(Axis::kY) == 1u, "Axis: kY is 1");
static_assert(utl::to_underlying(Axis::kZ) == 2u, "Axis: kZ is 2");

constexpr Point PointOf(Voxel voxel) {
  return Point{{voxel.x, voxel.y, voxel.z}};
}

constexpr Voxel VoxelAt(Point const& point) {
  return Voxel{point[0u], point[1u], point[2u]};
}

// Whether `a` and `b` are the same voxel.
constexpr bool IsSame(Voxel a, Voxel b) {
  return (a.x == b.x) && (a.y == b.y) && (a.z == b.z);
}

// A voxel of a plane, by its coordinates along the plane's two axes.
struct PlaneVoxel {
  uint8_t u;
  uint8_t v;
};

/*
 * The voxel of the cube at `voxel` of the plane at `depth` across `axis`: the
 * plane's two axes follow `axis` in the order x, y, z, x. Pre: `axis` is
 * named, and `voxel` and `depth` lie within the cube.
 */
Point ToCube(Axis axis, PlaneVoxel voxel, uint8_t depth);

// Whether the voxel at `point` is lit. Pre: `point` lies within the cube.
bool IsLit(Frame const& frame, Point point);

// Lights the voxel at `point`, or darkens it. Pre: `point` lies within the
// cube.
void Light(Frame& frame, Point point, bool lit);

}  // namespace internal
}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_GRAPHICS_POINT_H_

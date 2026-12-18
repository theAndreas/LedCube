// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/TurningWireframe.h"

#include <Utl.h>
#include <avr/pgmspace.h>
#include <stdint.h>
#include <utl/array.h>
#include <utl/flash_span.h>

#include "ledcube/Frame.h"
#include "ledcube/graphics/draw.h"
#include "ledcube/math/sine.h"

namespace ledcube {
namespace {

// A corner of a body, from the center of the cube, 127 for 3.5 voxels, as
// Sine() gives 127 for 1, so that ToCoordinate() places it.
struct Corner {
  int8_t x;
  int8_t y;
  int8_t z;
};

// An edge, between the corners of its body at these indices.
struct Edge {
  uint8_t from;
  uint8_t to;
};

constexpr uint8_t kMostCorners{8u};
constexpr uint8_t kEdgesPerBody{12u};

// A body: its corners, of which the first `corner_count` are its own, and its
// edges.
struct Body {
  utl::array<Corner, kMostCorners> corners;
  uint8_t corner_count;
  utl::array<Edge, kEdgesPerBody> edges;
};

/*
 * A turn by Sine() and Cosine() lengthens what it turns by at most
 * sqrt(63 * 63 + 111 * 111) / 127, as the table rounds, 0.5 %, and the
 * division, which truncates, shortens it. A corner whose squared distance
 * from the center is at most 16061, 126.7, so lies less than 128 from it
 * after both turns: each coordinate within an int8_t, and within the cube by
 * ToCoordinate().
 */
constexpr int16_t kMostSquaredDistance{16061};

// The cube's corners at 127 / sqrt(3), so that they lie 3.5 voxels from the
// center, at 1 and 6 while square to the axes.
constexpr int8_t kCubeCorner{73};
// The octahedron's at 126 rather than 127, which the bound above excludes:
// both lie at 0 and 7.
constexpr int8_t kOctahedronCorner{126};

static_assert((3 * kCubeCorner * kCubeCorner) <= kMostSquaredDistance,
              "the cube's corners stay within the cube however it turns");
static_assert((kOctahedronCorner * kOctahedronCorner) <= kMostSquaredDistance,
              "the octahedron's corners stay within the cube however it turns");

constexpr int8_t kCubeNear{-kCubeCorner};
constexpr int8_t kOctahedronNear{-kOctahedronCorner};

/*
 * The cube's corners with x in bit 0 of the index, y in bit 1 and z in bit 2,
 * its edges between those that differ in one bit; the octahedron's corners on
 * the axes, two unused after them, its edges between any two not opposite.
 */
constexpr utl::array<Body, 2u> kBodyTable PROGMEM{
    {{{{{kCubeNear, kCubeNear, kCubeNear},
        {kCubeCorner, kCubeNear, kCubeNear},
        {kCubeNear, kCubeCorner, kCubeNear},
        {kCubeCorner, kCubeCorner, kCubeNear},
        {kCubeNear, kCubeNear, kCubeCorner},
        {kCubeCorner, kCubeNear, kCubeCorner},
        {kCubeNear, kCubeCorner, kCubeCorner},
        {kCubeCorner, kCubeCorner, kCubeCorner}}},
      8u,
      {{{0u, 1u},
        {2u, 3u},
        {4u, 5u},
        {6u, 7u},
        {0u, 2u},
        {1u, 3u},
        {4u, 6u},
        {5u, 7u},
        {0u, 4u},
        {1u, 5u},
        {2u, 6u},
        {3u, 7u}}}},
     {{{{kOctahedronCorner, 0, 0},
        {kOctahedronNear, 0, 0},
        {0, kOctahedronCorner, 0},
        {0, kOctahedronNear, 0},
        {0, 0, kOctahedronCorner},
        {0, 0, kOctahedronNear},
        {0, 0, 0},
        {0, 0, 0}}},
      6u,
      {{{0u, 2u},
        {0u, 3u},
        {0u, 4u},
        {0u, 5u},
        {1u, 2u},
        {1u, 3u},
        {1u, 4u},
        {1u, 5u},
        {2u, 4u},
        {2u, 5u},
        {3u, 4u},
        {3u, 5u}}}}}};

// The 256ths of a turn about x and about z of a step: 3 and 2 turns in a
// round of 256 steps, so that the body tumbles rather than spins.
constexpr uint8_t kTiltPerStep{3u};
constexpr uint8_t kTurnPerStep{2u};

// Two coordinates of a corner, in the plane of a turn.
struct InPlane {
  int8_t first;
  int8_t second;
};

/*
 * `point` turned by `angle`, from its first axis toward its second. Each
 * product is at most 127 * 127, their sum 32258, within an int of 16 bits
 * (T-19).
 */
InPlane Turn(InPlane point, uint8_t angle) {
  int8_t const cosine{Cosine(angle)};
  int8_t const sine{Sine(angle)};
  auto const first{static_cast<int_fast16_t>((point.first * cosine) -
                                             (point.second * sine))};
  auto const second{static_cast<int_fast16_t>((point.first * sine) +
                                              (point.second * cosine))};
  return InPlane{static_cast<int8_t>(first / internal::kWavePeak),
                 static_cast<int8_t>(second / internal::kWavePeak)};
}

// `corner` after `steps`: tilted about x, from y toward z, then turned about
// z, from x toward y.
Corner Turned(Corner corner, uint8_t steps) {
  auto const tilt{static_cast<uint8_t>(steps * kTiltPerStep)};
  auto const turn{static_cast<uint8_t>(steps * kTurnPerStep)};
  InPlane const tilted{Turn(InPlane{corner.y, corner.z}, tilt)};
  InPlane const turned{Turn(InPlane{corner.x, tilted.first}, turn)};
  return Corner{turned.first, turned.second, tilted.second};
}

Voxel ToVoxel(Corner corner) {
  return Voxel{ToCoordinate(corner.x), ToCoordinate(corner.y),
               ToCoordinate(corner.z)};
}

}  // namespace

void TurningWireframe::Step() {
  if (IsDone()) {
    return;
  }
  // After 256 steps the count wraps to 0, and both angles, whole multiples of
  // it, stand at 0 again: the round is over.
  step_ = static_cast<uint8_t>(step_ + 1u);
  if (step_ == 0u) {
    body_++;
  }
}

void TurningWireframe::Draw(Frame& frame) const {
  frame.ClearVoxels();
  if (IsDone()) {
    return;
  }
  static_assert(kBodyTable.size() == kBodies, "a body each");
  Body const body{utl::flash_span<Body>{kBodyTable}[body_]};
  utl::array<Voxel, kMostCorners> voxels{};
  for (uint_fast8_t i{0u}; i < body.corner_count; i++) {
    voxels[i] = ToVoxel(Turned(body.corners[i], step_));
  }
  for (Edge const& edge : body.edges) {
    // Cannot fail: every corner lies within the cube, by the bound above.
    DrawLine(frame, voxels[edge.from], voxels[edge.to]);
  }
}

}  // namespace ledcube

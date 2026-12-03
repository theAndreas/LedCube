// Copyright 2017 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/transform.h"

#include <Utl.h>
#include <stdint.h>
#include <utl/array.h>
#include <utl/bit.h>

#include "ledcube/Error.h"
#include "ledcube/Frame.h"

namespace ledcube {
namespace {

// A voxel of a plane, by its coordinates along the plane's two axes.
struct PlaneVoxel {
  uint8_t u;
  uint8_t v;
};

// The axes, which ToCube() takes by their values 0 to 2.
constexpr uint8_t kAxes{3u};
constexpr uint8_t kCircles{kLedsPerSide / 2u};
using Point = utl::array<uint8_t, kAxes>;

// ToCube() takes the axes as the indices of x, y and z.
static_assert(static_cast<uint8_t>(Axis::kX) == 0u, "Axis: kX is 0");
static_assert(static_cast<uint8_t>(Axis::kY) == 1u, "Axis: kY is 1");
static_assert(static_cast<uint8_t>(Axis::kZ) == 2u, "Axis: kZ is 2");

constexpr bool IsNamed(RotationDirection direction) {
  return (direction == RotationDirection::kClockwise) ||
         (direction == RotationDirection::kCounterclockwise);
}

// The steps along an edge of the circle whose voxels start at `first`.
constexpr uint8_t EdgeLength(uint8_t first) {
  return static_cast<uint8_t>(kLastCoordinate - (2u * first));
}

// The axis after `axis` in the order x, y, z, x, by a comparison: the AVR
// computes a % in a call of a division, some 200 cycles.
constexpr uint8_t NextAxis(uint8_t axis) {
  return ((axis + 1u) < kAxes) ? static_cast<uint8_t>(axis + 1u) : uint8_t{0u};
}

// Where a quarter turn takes `voxel` of a plane: clockwise each voxel moves
// on as ShiftCircle() moves it, by an edge of its circle.
constexpr PlaneVoxel Turned(PlaneVoxel voxel, bool clockwise) {
  return clockwise
             ? PlaneVoxel{static_cast<uint8_t>(kLastCoordinate - voxel.v),
                          voxel.u}
             : PlaneVoxel{voxel.v,
                          static_cast<uint8_t>(kLastCoordinate - voxel.u)};
}

// The voxel at `index` along the circle whose voxels start at `first`: up its
// first edge, along the far one, down the last and back along the near one.
PlaneVoxel CircleVoxel(uint8_t first, uint8_t index) {
  uint8_t const edge_length{EdgeLength(first)};
  uint8_t const last{static_cast<uint8_t>(first + edge_length)};
  uint8_t const along{static_cast<uint8_t>(index % edge_length)};
  uint8_t const up{static_cast<uint8_t>(first + along)};
  uint8_t const down{static_cast<uint8_t>(last - along)};
  switch (index / edge_length) {
    case 0u:
      return PlaneVoxel{first, up};
    case 1u:
      return PlaneVoxel{up, last};
    case 2u:
      return PlaneVoxel{last, down};
    default:
      return PlaneVoxel{down, first};
  }
}

// The voxel of the cube at `voxel` of the plane at `depth` across `axis`: the
// plane's two axes follow `axis` in the order x, y, z, x.
Point ToCube(Axis axis, PlaneVoxel voxel, uint8_t depth) {
  uint8_t const across{static_cast<uint8_t>(axis)};
  uint8_t const first{NextAxis(across)};
  Point point{};
  point[across] = depth;
  point[first] = voxel.u;
  point[NextAxis(first)] = voxel.v;
  return point;
}

bool IsLit(Frame const& frame, Point point) {
  return frame.GetVoxelFast(point[0], point[1], point[2]) != 0u;
}

void Light(Frame& frame, Point point, bool lit) {
  frame.WriteVoxelFast(point[0], point[1], point[2], lit);
}

// The circle of a plane: where it starts, and which plane across which axis.
struct Circle {
  Axis axis;
  uint8_t first;
  uint8_t depth;
};

// Turns `circle` of `frame` in place: the state of its first voxel is kept,
// each voxel then takes the state of the one that follows it in the turn, and
// the last the kept one. A step of 1 or of the length less 1 meets every voxel
// once.
void TurnCircle(Frame& frame, Circle circle, bool clockwise) {
  uint8_t const length{static_cast<uint8_t>(4u * EdgeLength(circle.first))};
  // Clockwise each voxel takes the state of the next along the circle,
  // counterclockwise that of the one before.
  uint8_t const step{clockwise ? uint8_t{1u}
                               : static_cast<uint8_t>(length - 1u)};
  Point target{
      ToCube(circle.axis, CircleVoxel(circle.first, 0u), circle.depth)};
  bool const kept{IsLit(frame, target)};
  uint8_t index{0u};
  for (uint8_t moved{1u}; moved < length; moved++) {
    index = static_cast<uint8_t>((index + step) % length);
    Point const source{
        ToCube(circle.axis, CircleVoxel(circle.first, index), circle.depth)};
    Light(frame, target, IsLit(frame, source));
    target = source;
  }
  Light(frame, target, kept);
}

}  // namespace

void ShiftForward(Frame& frame, bool rotate) {
  for (uint8_t z{0u}; z < kLedsPerSide; z++) {
    for (uint8_t y{0u}; y < kLedsPerSide; y++) {
      uint8_t const row{frame.GetVoxelsXFast(y, z)};
      frame.SetVoxelsXFast(y, z, utl::Bit<uint8_t>::ShiftDown(row, 1u));
      if (rotate) {
        frame.WriteVoxelFast(kLastCoordinate, y, z,
                             utl::Bit<uint8_t>::ReadBit(row, 0u));
      }
    }
  }
}

void ShiftBackward(Frame& frame, bool rotate) {
  for (uint8_t z{0u}; z < kLedsPerSide; z++) {
    for (uint8_t y{0u}; y < kLedsPerSide; y++) {
      uint8_t const row{frame.GetVoxelsXFast(y, z)};
      frame.SetVoxelsXFast(y, z, utl::Bit<uint8_t>::ShiftUp(row, 1u));
      if (rotate) {
        frame.WriteVoxelFast(0u, y, z,
                             utl::Bit<uint8_t>::ReadBit(row, kLastCoordinate));
      }
    }
  }
}

void ShiftUpward(Frame& frame, bool rotate) {
  for (uint8_t y{0u}; y < kLedsPerSide; y++) {
    uint8_t const top{frame.GetVoxelsXFast(y, kLastCoordinate)};
    // From the top down, so that each layer is read before it is written.
    for (uint8_t z{kLastCoordinate}; z > 0u; z--) {
      frame.SetVoxelsXFast(
          y, z, frame.GetVoxelsXFast(y, static_cast<uint8_t>(z - 1u)));
    }
    frame.SetVoxelsXFast(y, 0u, rotate ? top : uint8_t{0u});
  }
}

void ShiftDownward(Frame& frame, bool rotate) {
  for (uint8_t y{0u}; y < kLedsPerSide; y++) {
    uint8_t const bottom{frame.GetVoxelsXFast(y, 0u)};
    for (uint8_t z{0u}; z < kLastCoordinate; z++) {
      frame.SetVoxelsXFast(
          y, z, frame.GetVoxelsXFast(y, static_cast<uint8_t>(z + 1u)));
    }
    frame.SetVoxelsXFast(y, kLastCoordinate, rotate ? bottom : uint8_t{0u});
  }
}

void ShiftLeft(Frame& frame, bool rotate) {
  for (uint8_t z{0u}; z < kLedsPerSide; z++) {
    uint8_t const left{frame.GetVoxelsXFast(0u, z)};
    for (uint8_t y{0u}; y < kLastCoordinate; y++) {
      frame.SetVoxelsXFast(
          y, z, frame.GetVoxelsXFast(static_cast<uint8_t>(y + 1u), z));
    }
    frame.SetVoxelsXFast(kLastCoordinate, z, rotate ? left : uint8_t{0u});
  }
}

void ShiftRight(Frame& frame, bool rotate) {
  for (uint8_t z{0u}; z < kLedsPerSide; z++) {
    uint8_t const right{frame.GetVoxelsXFast(kLastCoordinate, z)};
    // From y = 7 down, so that each row is read before it is written.
    for (uint8_t y{kLastCoordinate}; y > 0u; y--) {
      frame.SetVoxelsXFast(
          y, z, frame.GetVoxelsXFast(static_cast<uint8_t>(y - 1u), z));
    }
    frame.SetVoxelsXFast(0u, z, rotate ? right : uint8_t{0u});
  }
}

Error ShiftCircle(Frame& frame, Axis axis, RotationDirection direction,
                  uint8_t circle) {
  bool const named{internal::IsNamed(axis) && IsNamed(direction)};
  bool const inside{(circle > 0u) && (circle <= kCircles)};
  if (!named || !inside) {
    return Error::kOutOfRange;
  }
  uint8_t const first{static_cast<uint8_t>(circle - 1u)};
  bool const clockwise{direction == RotationDirection::kClockwise};
  for (uint8_t depth{0u}; depth < kLedsPerSide; depth++) {
    TurnCircle(frame, Circle{axis, first, depth}, clockwise);
  }
  return Error::kNone;
}

Error Rotate(Frame& frame, Axis axis, RotationDirection direction) {
  bool const named{internal::IsNamed(axis) && IsNamed(direction)};
  if (!named) {
    return Error::kOutOfRange;
  }
  Frame const before{frame};
  bool const clockwise{direction == RotationDirection::kClockwise};
  // A quarter turn moves every voxel to another, so that each is written once.
  for (uint8_t depth{0u}; depth < kLedsPerSide; depth++) {
    for (uint8_t u{0u}; u < kLedsPerSide; u++) {
      for (uint8_t v{0u}; v < kLedsPerSide; v++) {
        PlaneVoxel const from{u, v};
        Point const source{ToCube(axis, from, depth)};
        Point const target{ToCube(axis, Turned(from, clockwise), depth)};
        Light(frame, target, IsLit(before, source));
      }
    }
  }
  return Error::kNone;
}

Error Mirror(Frame& frame, Axis axis) {
  if (!internal::IsNamed(axis)) {
    return Error::kOutOfRange;
  }
  // The planes of the near half change places with those of the far half.
  for (uint8_t depth{0u}; depth < (kLedsPerSide / 2u); depth++) {
    uint8_t const opposite{static_cast<uint8_t>(kLastCoordinate - depth)};
    for (uint8_t u{0u}; u < kLedsPerSide; u++) {
      for (uint8_t v{0u}; v < kLedsPerSide; v++) {
        Point const near{ToCube(axis, PlaneVoxel{u, v}, depth)};
        Point const far{ToCube(axis, PlaneVoxel{u, v}, opposite)};
        bool const near_lit{IsLit(frame, near)};
        Light(frame, near, IsLit(frame, far));
        Light(frame, far, near_lit);
      }
    }
  }
  return Error::kNone;
}

}  // namespace ledcube

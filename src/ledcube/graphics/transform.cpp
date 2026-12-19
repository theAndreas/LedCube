// Copyright 2017 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/graphics/transform.h"

#include <Utl.h>
#include <stdint.h>
#include <utl/bit.h>
#include <utl/status.h>

#include "ledcube/Error.h"
#include "ledcube/Frame.h"
#include "ledcube/graphics/point.h"

namespace ledcube {
namespace {

constexpr uint8_t kCircles{kLedsPerSide / 2u};
// The quarter turns that bring a voxel back where it was.
constexpr uint_fast8_t kQuartersRound{4u};
using internal::IsLit;
using internal::Light;
using internal::PlaneVoxel;
using internal::Point;
using internal::ToCube;

constexpr bool IsNamed(RotationDirection direction) {
  return (direction == RotationDirection::kClockwise) ||
         (direction == RotationDirection::kCounterclockwise);
}

constexpr bool IsCircle(uint8_t circle) {
  return (circle > 0u) && (circle <= kCircles);
}

// The steps along an edge of the circle whose voxels start at `first`.
constexpr uint8_t EdgeLength(uint8_t first) {
  return static_cast<uint8_t>(kLastCoordinate - (2u * first));
}

// Where a quarter turn takes `voxel` of a plane.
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

// The circle of a plane: where it starts, and which plane across which axis.
struct Circle {
  Axis axis;
  uint8_t first;
  uint8_t depth;
};

// Turns `circle` of `frame` in place, the state of one voxel kept aside: a
// step of 1 or of the length less 1 meets every voxel once.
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

/*
 * Turns `plane` of `frame` a quarter in place. A quarter turn moves each voxel
 * of a corner of the plane, as wide as the plane has circles, through the three
 * other corners and back: the state of each is carried on to the next.
 */
void TurnPlane(Frame& frame, Plane plane, bool clockwise) {
  for (uint8_t u{0u}; u < kCircles; u++) {
    for (uint8_t v{0u}; v < kCircles; v++) {
      PlaneVoxel voxel{u, v};
      bool carried{IsLit(frame, ToCube(plane.axis, voxel, plane.index))};
      for (uint_fast8_t moved{0u}; moved < kQuartersRound; moved++) {
        voxel = Turned(voxel, clockwise);
        Point const target{ToCube(plane.axis, voxel, plane.index)};
        bool const was_lit{IsLit(frame, target)};
        Light(frame, target, carried);
        carried = was_lit;
      }
    }
  }
}

}  // namespace

void ShiftForward(Frame& frame, bool rotate) {
  for (uint8_t z{0u}; z < kLedsPerSide; z++) {
    for (uint8_t y{0u}; y < kLedsPerSide; y++) {
      uint8_t const row{frame.GetVoxelsX(y, z)};
      frame.SetVoxelsX(y, z, utl::Bit<uint8_t>::ShiftDown(row, 1u));
      if (rotate) {
        frame.WriteVoxel(kLastCoordinate, y, z,
                         utl::Bit<uint8_t>::ReadBit(row, 0u));
      }
    }
  }
}

void ShiftBackward(Frame& frame, bool rotate) {
  for (uint8_t z{0u}; z < kLedsPerSide; z++) {
    for (uint8_t y{0u}; y < kLedsPerSide; y++) {
      uint8_t const row{frame.GetVoxelsX(y, z)};
      frame.SetVoxelsX(y, z, utl::Bit<uint8_t>::ShiftUp(row, 1u));
      if (rotate) {
        frame.WriteVoxel(0u, y, z,
                         utl::Bit<uint8_t>::ReadBit(row, kLastCoordinate));
      }
    }
  }
}

void ShiftUpward(Frame& frame, bool rotate) {
  for (uint8_t y{0u}; y < kLedsPerSide; y++) {
    uint8_t const top{frame.GetVoxelsX(y, kLastCoordinate)};
    // From the top down, so that each layer is read before it is written.
    for (uint8_t z{kLastCoordinate}; z > 0u; z--) {
      frame.SetVoxelsX(y, z, frame.GetVoxelsX(y, static_cast<uint8_t>(z - 1u)));
    }
    frame.SetVoxelsX(y, 0u, rotate ? top : uint8_t{0u});
  }
}

void ShiftDownward(Frame& frame, bool rotate) {
  for (uint8_t y{0u}; y < kLedsPerSide; y++) {
    uint8_t const bottom{frame.GetVoxelsX(y, 0u)};
    for (uint8_t z{0u}; z < kLastCoordinate; z++) {
      frame.SetVoxelsX(y, z, frame.GetVoxelsX(y, static_cast<uint8_t>(z + 1u)));
    }
    frame.SetVoxelsX(y, kLastCoordinate, rotate ? bottom : uint8_t{0u});
  }
}

void ShiftLeft(Frame& frame, bool rotate) {
  for (uint8_t z{0u}; z < kLedsPerSide; z++) {
    uint8_t const left{frame.GetVoxelsX(0u, z)};
    for (uint8_t y{0u}; y < kLastCoordinate; y++) {
      frame.SetVoxelsX(y, z, frame.GetVoxelsX(static_cast<uint8_t>(y + 1u), z));
    }
    frame.SetVoxelsX(kLastCoordinate, z, rotate ? left : uint8_t{0u});
  }
}

void ShiftRight(Frame& frame, bool rotate) {
  for (uint8_t z{0u}; z < kLedsPerSide; z++) {
    uint8_t const right{frame.GetVoxelsX(kLastCoordinate, z)};
    // From y = 7 down, so that each row is read before it is written.
    for (uint8_t y{kLastCoordinate}; y > 0u; y--) {
      frame.SetVoxelsX(y, z, frame.GetVoxelsX(static_cast<uint8_t>(y - 1u), z));
    }
    frame.SetVoxelsX(0u, z, rotate ? right : uint8_t{0u});
  }
}

utl::Status ShiftCircle(Frame& frame, Axis axis, RotationDirection direction,
                        uint8_t circle) {
  bool const named{internal::IsNamed(axis) && IsNamed(direction)};
  if (!named || !IsCircle(circle)) {
    return Error::kOutOfRange;
  }
  uint8_t const first{static_cast<uint8_t>(circle - 1u)};
  bool const clockwise{direction == RotationDirection::kClockwise};
  for (uint8_t depth{0u}; depth < kLedsPerSide; depth++) {
    TurnCircle(frame, Circle{axis, first, depth}, clockwise);
  }
  return utl::Status::Ok();
}

utl::Status ShiftCircle(Frame& frame, Plane plane, RotationDirection direction,
                        uint8_t circle) {
  bool const named{internal::IsInside(plane) && IsNamed(direction)};
  if (!named || !IsCircle(circle)) {
    return Error::kOutOfRange;
  }
  uint8_t const first{static_cast<uint8_t>(circle - 1u)};
  bool const clockwise{direction == RotationDirection::kClockwise};
  TurnCircle(frame, Circle{plane.axis, first, plane.index}, clockwise);
  return utl::Status::Ok();
}

utl::Status Rotate(Frame& frame, Axis axis, RotationDirection direction) {
  bool const named{internal::IsNamed(axis) && IsNamed(direction)};
  if (!named) {
    return Error::kOutOfRange;
  }
  bool const clockwise{direction == RotationDirection::kClockwise};
  for (uint8_t depth{0u}; depth < kLedsPerSide; depth++) {
    TurnPlane(frame, Plane{axis, depth}, clockwise);
  }
  return utl::Status::Ok();
}

utl::Status Rotate(Frame& frame, Plane plane, RotationDirection direction) {
  bool const named{internal::IsInside(plane) && IsNamed(direction)};
  if (!named) {
    return Error::kOutOfRange;
  }
  TurnPlane(frame, plane, direction == RotationDirection::kClockwise);
  return utl::Status::Ok();
}

utl::Status Mirror(Frame& frame, Axis axis) {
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
  return utl::Status::Ok();
}

}  // namespace ledcube

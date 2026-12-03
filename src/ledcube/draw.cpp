// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/draw.h"

#include <Utl.h>
#include <stdint.h>
#include <utl/array.h>
#include <utl/bit.h>

#include "ledcube/Error.h"
#include "ledcube/Frame.h"
#include "ledcube/math/distance.h"
#include "ledcube/point.h"

namespace ledcube {
namespace {

// The coordinates a box takes along an axis, from `first` to `last`.
struct Span {
  uint8_t first;
  uint8_t last;
};

constexpr Span SpanOf(uint8_t one, uint8_t other) {
  return (one <= other) ? Span{one, other} : Span{other, one};
}

constexpr bool IsNamed(BoxStyle style) {
  return static_cast<uint8_t>(style) <= static_cast<uint8_t>(BoxStyle::kEdges);
}

constexpr bool IsEnd(Span span, uint8_t coordinate) {
  return (coordinate == span.first) || (coordinate == span.last);
}

// The voxels along x from the span's first to its last.
uint8_t RowMask(Span x) {
  uint8_t const from_first{
      utl::Bit<uint8_t>::ShiftUp(internal::kRowLit, x.first)};
  uint8_t const to_last{utl::Bit<uint8_t>::ShiftDown(
      internal::kRowLit, static_cast<uint8_t>(kLastCoordinate - x.last))};
  return utl::Bit<uint8_t>::ReadBitGroup(from_first, to_last);
}

// The voxels along x at the span's two ends.
constexpr uint8_t EndsMask(Span x) {
  return utl::Bit<uint8_t>::SetBit(utl::Bit<uint8_t>::ToMask(x.first), x.last);
}

// A row along x on an edge across y and z, two faces, lies along that edge;
// on one face it crosses the two edges along y or z at its ends.
uint8_t EdgeVoxels(uint8_t faces, Span x) {
  if (faces == 2u) {
    return RowMask(x);
  }
  return (faces == 1u) ? EndsMask(x) : uint8_t{0u};
}

/*
 * The voxels of the box's row along x at y and z, by how many of the box's
 * faces across y and z the row lies on: none inside the box, one in a wall,
 * two along an edge.
 */
uint8_t VoxelsOfRow(BoxStyle style, uint8_t faces, Span x) {
  uint8_t voxels{0u};
  switch (style) {
    case BoxStyle::kFilled:
      voxels = RowMask(x);
      break;
    case BoxStyle::kWalls:
      // Inside, the row crosses the two walls across x at its ends.
      voxels = (faces > 0u) ? RowMask(x) : EndsMask(x);
      break;
    default:  // BoxStyle::kEdges, as IsNamed() lets no other through.
      voxels = EdgeVoxels(faces, x);
      break;
  }
  return voxels;
}

// How many of the box's faces across y and z the row at `along_y` and
// `along_z` lies on.
uint8_t FacesAt(Span y, uint8_t along_y, Span z, uint8_t along_z) {
  uint8_t const across_y{IsEnd(y, along_y) ? uint8_t{1u} : uint8_t{0u}};
  uint8_t const across_z{IsEnd(z, along_z) ? uint8_t{1u} : uint8_t{0u}};
  return static_cast<uint8_t>(across_y + across_z);
}

// The place of a row along x in the frame.
struct RowPlace {
  uint8_t y;
  uint8_t z;
};

// Lights `voxels` in the row at `place`, the others left as they were.
void LightRow(Frame& frame, RowPlace place, uint8_t voxels) {
  // SetBits() takes a variable as well as a register.
  uint8_t row{frame.GetVoxelsXFast(place.y, place.z)};
  utl::Bit<uint8_t>::SetBits(row, voxels);
  frame.SetVoxelsXFast(place.y, place.z, row);
}

// The voxels on each side of the center along an axis.
constexpr uint8_t kHalfSide{kLedsPerSide / 2u};
// A voxel is two half voxels.
constexpr uint8_t kVoxelInHalfVoxels{2u};
// From this radius on, the sphere holds the whole cube: its square, 169, lies
// beyond the corners' 147.
constexpr uint8_t kRadiusBeyondTheCorners{13u};

constexpr bool IsNamed(SphereStyle style) {
  return static_cast<uint8_t>(style) <=
         static_cast<uint8_t>(SphereStyle::kShell);
}

// The square of `radius`, in a byte: a radius beyond the corners holds the
// same voxels as kRadiusBeyondTheCorners, of the cube and of a plane alike.
uint8_t SquaredRadius(uint8_t radius) {
  uint8_t const within{
      (radius < kRadiusBeyondTheCorners) ? radius : kRadiusBeyondTheCorners};
  return static_cast<uint8_t>(within * within);
}

// The radius of the shape inside that a shell or a ring leaves dark, one
// voxel less; 0 leaves none.
uint8_t DarkRadius(uint8_t radius, bool hollow) {
  bool const inside{hollow && (radius > kVoxelInHalfVoxels)};
  return inside ? static_cast<uint8_t>(radius - kVoxelInHalfVoxels)
                : uint8_t{0u};
}

// The voxels along x on each side of the center, 0 to 4, whose squared
// distance along x is at most `limit`. The voxel `half` steps beyond the
// center's is the first one outside.
uint8_t HalfWidthWithin(uint8_t limit) {
  uint8_t half{0u};
  while ((half < kHalfSide) &&
         (internal::SquaredHalfVoxelsFromCenter(
              static_cast<uint8_t>(kHalfSide + half)) <= limit)) {
    half++;
  }
  return half;
}

// The squared distance of a row along x to the center, across y and z: a
// type of its own, as it and a squared radius would swap unnoticed (FN-16).
struct Across {
  uint8_t squared;
};

/*
 * The voxels of a row along x within a sphere of `squared_radius`. They lie
 * on both sides of the center alike, an interval of at least one voxel on
 * each: the sum of two odd squares across y and z is never a square, so the
 * limit along x is never 0.
 */
uint8_t BallRow(uint8_t squared_radius, Across across) {
  if (across.squared > squared_radius) {
    return 0u;
  }
  uint8_t const limit{static_cast<uint8_t>(squared_radius - across.squared)};
  uint8_t const half{HalfWidthWithin(limit)};
  return RowMask(Span{static_cast<uint8_t>(kHalfSide - half),
                      static_cast<uint8_t>((kHalfSide - 1u) + half)});
}

// The squared radii of a sphere or a circle, and of the one inside it left
// dark.
struct Shell {
  uint8_t outer;
  uint8_t inner;
};

uint8_t SphereRow(Shell shell, Across across) {
  uint8_t const ball{BallRow(shell.outer, across)};
  uint8_t const dark{BallRow(shell.inner, across)};
  return utl::Bit<uint8_t>::ReadBitGroup(ball, utl::Bit<uint8_t>::Invert(dark));
}

using internal::kAxes;
using internal::Point;
// A length, or a direction or an error, for each axis, by the index of the
// axis.
using LengthPerAxis = utl::array<uint8_t, kAxes>;
using SignedPerAxis = utl::array<int8_t, kAxes>;

// Whether `one` comes before `other` by x, then y, then z: a line is drawn
// from the first, as Bresenham's steps from either end may differ.
bool IsBefore(Point one, Point other) {
  for (uint8_t axis{0u}; axis < kAxes; axis++) {
    if (one[axis] != other[axis]) {
      return one[axis] < other[axis];
    }
  }
  return false;
}

constexpr uint8_t Distance(uint8_t from, uint8_t to) {
  return (from <= to) ? static_cast<uint8_t>(to - from)
                      : static_cast<uint8_t>(from - to);
}

// Where `from` and `to` are the same, the axis never steps, its error staying
// below 0, so that either direction does.
constexpr int8_t Direction(uint8_t from, uint8_t to) {
  return (from <= to) ? int8_t{1} : int8_t{-1};
}

uint8_t Longest(LengthPerAxis lengths) {
  uint8_t longest{0u};
  for (uint8_t const length : lengths) {
    longest = (length > longest) ? length : longest;
  }
  return longest;
}

/*
 * Bresenham's steps from `start` to `end`, each axis with its own error:
 * twice its length, less the longest, at first, so that the longest axis
 * steps each time and a shorter one where the error has grown to 0. The
 * error lies within -14 to 14, the length 7 at most.
 */
void LightLine(Frame& frame, Point start, Point end) {
  LengthPerAxis length{};
  SignedPerAxis direction{};
  for (uint8_t axis{0u}; axis < kAxes; axis++) {
    length[axis] = Distance(start[axis], end[axis]);
    direction[axis] = Direction(start[axis], end[axis]);
  }
  uint8_t const steps{Longest(length)};
  SignedPerAxis error{};
  for (uint8_t axis{0u}; axis < kAxes; axis++) {
    error[axis] = static_cast<int8_t>((2 * length[axis]) - steps);
  }
  Point at{start};
  internal::Light(frame, at, true);
  for (uint8_t taken{0u}; taken < steps; taken++) {
    for (uint8_t axis{0u}; axis < kAxes; axis++) {
      if (error[axis] >= 0) {
        at[axis] = static_cast<uint8_t>(at[axis] + direction[axis]);
        error[axis] = static_cast<int8_t>(error[axis] - (2 * steps));
      }
      error[axis] = static_cast<int8_t>(error[axis] + (2 * length[axis]));
    }
    internal::Light(frame, at, true);
  }
}

constexpr bool IsNamed(CircleStyle style) {
  return static_cast<uint8_t>(style) <=
         static_cast<uint8_t>(CircleStyle::kRing);
}

// The voxel of `plane` at `u` and `v` along its other two axes, in the order
// x, y, z: as a circle is the same both ways, which comes first is free.
Voxel InPlane(Plane plane, uint8_t u, uint8_t v) {
  switch (plane.axis) {
    case Axis::kX:
      return Voxel{plane.index, u, v};
    case Axis::kY:
      return Voxel{u, plane.index, v};
    default:  // Axis::kZ, as DrawCircle() lets no other through.
      return Voxel{u, v, plane.index};
  }
}

// Whether a voxel `squared` from the center lies within `shell`: within its
// outer radius, not within its inner one.
constexpr bool IsWithin(Shell shell, uint8_t squared) {
  return (squared <= shell.outer) && (squared > shell.inner);
}

}  // namespace

Error DrawBox(Frame& frame, Voxel corner, Voxel opposite, BoxStyle style) {
  bool const valid{internal::IsInside(corner) && internal::IsInside(opposite) &&
                   IsNamed(style)};
  if (!valid) {
    return Error::kOutOfRange;
  }
  Span const x{SpanOf(corner.x, opposite.x)};
  Span const y{SpanOf(corner.y, opposite.y)};
  Span const z{SpanOf(corner.z, opposite.z)};
  for (uint8_t along_z{z.first}; along_z <= z.last; along_z++) {
    for (uint8_t along_y{y.first}; along_y <= y.last; along_y++) {
      uint8_t const faces{FacesAt(y, along_y, z, along_z)};
      LightRow(frame, RowPlace{along_y, along_z}, VoxelsOfRow(style, faces, x));
    }
  }
  return Error::kNone;
}

Error DrawSphere(Frame& frame, uint8_t radius, SphereStyle style) {
  if (!IsNamed(style)) {
    return Error::kOutOfRange;
  }
  Shell const shell{
      SquaredRadius(radius),
      SquaredRadius(DarkRadius(radius, style == SphereStyle::kShell))};
  for (uint8_t z{0u}; z < kLedsPerSide; z++) {
    for (uint8_t y{0u}; y < kLedsPerSide; y++) {
      Across const across{
          static_cast<uint8_t>(internal::SquaredHalfVoxelsFromCenter(y) +
                               internal::SquaredHalfVoxelsFromCenter(z))};
      LightRow(frame, RowPlace{y, z}, SphereRow(shell, across));
    }
  }
  return Error::kNone;
}

Error DrawLine(Frame& frame, Voxel from, Voxel to) {
  bool const valid{internal::IsInside(from) && internal::IsInside(to)};
  if (!valid) {
    return Error::kOutOfRange;
  }
  Point const head{internal::PointOf(from)};
  Point const tail{internal::PointOf(to)};
  bool const reversed{IsBefore(tail, head)};
  LightLine(frame, reversed ? tail : head, reversed ? head : tail);
  return Error::kNone;
}

Error DrawCircle(Frame& frame, Plane plane, uint8_t radius, CircleStyle style) {
  bool const valid{internal::IsInside(plane) && IsNamed(style)};
  if (!valid) {
    return Error::kOutOfRange;
  }
  Shell const shell{
      SquaredRadius(radius),
      SquaredRadius(DarkRadius(radius, style == CircleStyle::kRing))};
  for (uint8_t v{0u}; v < kLedsPerSide; v++) {
    for (uint8_t u{0u}; u < kLedsPerSide; u++) {
      uint8_t const squared{
          static_cast<uint8_t>(internal::SquaredHalfVoxelsFromCenter(u) +
                               internal::SquaredHalfVoxelsFromCenter(v))};
      if (IsWithin(shell, squared)) {
        internal::Light(frame, internal::PointOf(InPlane(plane, u, v)), true);
      }
    }
  }
  return Error::kNone;
}

}  // namespace ledcube

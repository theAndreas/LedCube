// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/draw.h"

#include <Utl.h>
#include <stdint.h>
#include <utl/bit.h>

#include "ledcube/Error.h"
#include "ledcube/Frame.h"

namespace ledcube {
namespace {

constexpr uint8_t kLast{kLedsPerSide - 1u};
constexpr uint8_t kAllLit{0xFFu};

// The coordinates a box takes along an axis, from `first` to `last`.
struct Span {
  uint8_t first;
  uint8_t last;
};

constexpr Span SpanOf(uint8_t one, uint8_t other) {
  return (one <= other) ? Span{one, other} : Span{other, one};
}

constexpr bool IsInside(uint8_t coordinate) {
  return coordinate < kLedsPerSide;
}

constexpr bool IsInside(Voxel voxel) {
  return IsInside(voxel.x) && IsInside(voxel.y) && IsInside(voxel.z);
}

constexpr bool IsNamed(BoxStyle style) {
  return static_cast<uint8_t>(style) <= static_cast<uint8_t>(BoxStyle::kEdges);
}

constexpr bool IsEnd(Span span, uint8_t coordinate) {
  return (coordinate == span.first) || (coordinate == span.last);
}

// The voxels along x from the span's first to its last.
uint8_t RowMask(Span x) {
  uint8_t const from_first{utl::Bit<uint8_t>::ShiftUp(kAllLit, x.first)};
  uint8_t const to_last{utl::Bit<uint8_t>::ShiftDown(
      kAllLit, static_cast<uint8_t>(kLast - x.last))};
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

}  // namespace

Error DrawBox(Frame& frame, Voxel corner, Voxel opposite, BoxStyle style) {
  bool const valid{IsInside(corner) && IsInside(opposite) && IsNamed(style)};
  if (!valid) {
    return Error::kOutOfRange;
  }
  Span const x{SpanOf(corner.x, opposite.x)};
  Span const y{SpanOf(corner.y, opposite.y)};
  Span const z{SpanOf(corner.z, opposite.z)};
  for (uint8_t along_z{z.first}; along_z <= z.last; along_z++) {
    for (uint8_t along_y{y.first}; along_y <= y.last; along_y++) {
      uint8_t const faces{FacesAt(y, along_y, z, along_z)};
      // SetBits() takes a variable as well as a register.
      uint8_t row{frame.GetVoxelsXFast(along_y, along_z)};
      utl::Bit<uint8_t>::SetBits(row, VoxelsOfRow(style, faces, x));
      frame.SetVoxelsXFast(along_y, along_z, row);
    }
  }
  return Error::kNone;
}

}  // namespace ledcube

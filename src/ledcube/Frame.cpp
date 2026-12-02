// Copyright 2017 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/Frame.h"

#include <Utl.h>
#include <stdint.h>
#include <utl/bit.h>

#include "ledcube/Error.h"

namespace ledcube {

Error Frame::SetVoxel(uint8_t x, uint8_t y, uint8_t z) {
  Error const error{RangeError(IsInside(x, y, z))};
  if (error == Error::kNone) {
    SetVoxelFast(x, y, z);
  }
  return error;
}

Error Frame::ClearVoxel(uint8_t x, uint8_t y, uint8_t z) {
  Error const error{RangeError(IsInside(x, y, z))};
  if (error == Error::kNone) {
    ClearVoxelFast(x, y, z);
  }
  return error;
}

Error Frame::WriteVoxel(uint8_t x, uint8_t y, uint8_t z, bool value) {
  Error const error{RangeError(IsInside(x, y, z))};
  if (error == Error::kNone) {
    WriteVoxelFast(x, y, z, value);
  }
  return error;
}

Error Frame::GetVoxel(uint8_t x, uint8_t y, uint8_t z, bool* value) const {
  Error const error{RangeError(IsInside(x, y, z))};
  if (error == Error::kNone) {
    *value = GetVoxelFast(x, y, z) != 0u;
  }
  return error;
}

void Frame::SetVoxelFast(uint8_t x, uint8_t y, uint8_t z) {
  voxels_[y][z] = utl::Bit<uint8_t>::SetBit(voxels_[y][z], x);
}

void Frame::ClearVoxelFast(uint8_t x, uint8_t y, uint8_t z) {
  voxels_[y][z] = utl::Bit<uint8_t>::ClearBit(voxels_[y][z], x);
}

void Frame::WriteVoxelFast(uint8_t x, uint8_t y, uint8_t z, bool value) {
  voxels_[y][z] = utl::Bit<uint8_t>::WriteBit(voxels_[y][z], x, value);
}

uint8_t Frame::GetVoxelFast(uint8_t x, uint8_t y, uint8_t z) const {
  return utl::Bit<uint8_t>::ReadBit(voxels_[y][z], x) ? uint8_t{1u}
                                                      : uint8_t{0u};
}

Error Frame::GetVoxelsX(uint8_t y, uint8_t z, uint8_t* value) const {
  Error const error{RangeError(IsInside(y, z))};
  if (error == Error::kNone) {
    *value = GetVoxelsXFast(y, z);
  }
  return error;
}

Error Frame::SetVoxelsX(uint8_t y, uint8_t z, uint8_t value) {
  Error const error{RangeError(IsInside(y, z))};
  if (error == Error::kNone) {
    SetVoxelsXFast(y, z, value);
  }
  return error;
}

Error Frame::GetVoxelsY(uint8_t x, uint8_t z, uint8_t* value) const {
  Error const error{RangeError(IsInside(x, z))};
  if (error == Error::kNone) {
    *value = GetVoxelsYFast(x, z);
  }
  return error;
}

Error Frame::SetVoxelsY(uint8_t x, uint8_t z, uint8_t value) {
  Error const error{RangeError(IsInside(x, z))};
  if (error == Error::kNone) {
    SetVoxelsYFast(x, z, value);
  }
  return error;
}

Error Frame::GetVoxelsZ(uint8_t x, uint8_t y, uint8_t* value) const {
  Error const error{RangeError(IsInside(x, y))};
  if (error == Error::kNone) {
    *value = GetVoxelsZFast(x, y);
  }
  return error;
}

Error Frame::SetVoxelsZ(uint8_t x, uint8_t y, uint8_t value) {
  Error const error{RangeError(IsInside(x, y))};
  if (error == Error::kNone) {
    SetVoxelsZFast(x, y, value);
  }
  return error;
}

uint8_t Frame::GetVoxelsXFast(uint8_t y, uint8_t z) const {
  return voxels_[y][z];
}

void Frame::SetVoxelsXFast(uint8_t y, uint8_t z, uint8_t value) {
  voxels_[y][z] = value;
}

uint8_t Frame::GetVoxelsYFast(uint8_t x, uint8_t z) const {
  uint8_t value{0u};
  for (uint8_t y{0u}; y < kLedsPerSide; y++) {
    value = utl::Bit<uint8_t>::WriteBit(
        value, y, utl::Bit<uint8_t>::ReadBit(voxels_[y][z], x));
  }
  return value;
}

void Frame::SetVoxelsYFast(uint8_t x, uint8_t z, uint8_t value) {
  for (uint8_t y{0u}; y < kLedsPerSide; y++) {
    WriteVoxelFast(x, y, z, utl::Bit<uint8_t>::ReadBit(value, y));
  }
}

uint8_t Frame::GetVoxelsZFast(uint8_t x, uint8_t y) const {
  uint8_t value{0u};
  for (uint8_t z{0u}; z < kLedsPerSide; z++) {
    value = utl::Bit<uint8_t>::WriteBit(
        value, z, utl::Bit<uint8_t>::ReadBit(voxels_[y][z], x));
  }
  return value;
}

void Frame::SetVoxelsZFast(uint8_t x, uint8_t y, uint8_t value) {
  for (uint8_t z{0u}; z < kLedsPerSide; z++) {
    WriteVoxelFast(x, y, z, utl::Bit<uint8_t>::ReadBit(value, z));
  }
}

void Frame::ClearVoxels() { voxels_ = Voxels{}; }

void Frame::SetVoxels() {
  // fill() takes a reference, which a member constant would need a definition
  // of its own for in C++11; a copy needs none.
  uint8_t const lit{kAllLit};
  for (Row& row : voxels_) {
    row.fill(lit);
  }
}

Error Frame::SetPlane(Axis axis, uint8_t index) {
  Error const error{RangeError(IsPlane(axis, index))};
  if (error == Error::kNone) {
    WritePlane(axis, index, true);
  }
  return error;
}

Error Frame::ClearPlane(Axis axis, uint8_t index) {
  Error const error{RangeError(IsPlane(axis, index))};
  if (error == Error::kNone) {
    WritePlane(axis, index, false);
  }
  return error;
}

// Across Y and Z the plane is whole bytes of the frame, across X one bit of
// each. A named axis and an index within the cube, as IsPlane() lets through.
void Frame::WritePlane(Axis axis, uint8_t index, bool lit) {
  uint8_t const voxels{lit ? kAllLit : uint8_t{0u}};
  switch (axis) {
    case Axis::kX:
      for (Row& row : voxels_) {
        for (uint8_t& along_x : row) {
          along_x = utl::Bit<uint8_t>::WriteBit(along_x, index, lit);
        }
      }
      break;
    case Axis::kY:
      voxels_[index].fill(voxels);
      break;
    default:  // Axis::kZ, as IsPlane() lets no other through.
      for (Row& row : voxels_) {
        row[index] = voxels;
      }
      break;
  }
}

}  // namespace ledcube

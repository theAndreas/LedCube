// Copyright 2017 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/Frame.h"

#include <Utl.h>
#include <stdint.h>
#include <utl/bit.h>
#include <utl/result.h>
#include <utl/status.h>

#include "ledcube/Error.h"

namespace ledcube {

utl::Status Frame::SetVoxelAt(uint8_t x, uint8_t y, uint8_t z) {
  utl::Status const status{RangeStatus(IsInside(x, y, z))};
  if (status.IsOk()) {
    SetVoxel(x, y, z);
  }
  return status;
}

utl::Status Frame::ClearVoxelAt(uint8_t x, uint8_t y, uint8_t z) {
  utl::Status const status{RangeStatus(IsInside(x, y, z))};
  if (status.IsOk()) {
    ClearVoxel(x, y, z);
  }
  return status;
}

utl::Status Frame::WriteVoxelAt(uint8_t x, uint8_t y, uint8_t z, bool value) {
  utl::Status const status{RangeStatus(IsInside(x, y, z))};
  if (status.IsOk()) {
    WriteVoxel(x, y, z, value);
  }
  return status;
}

utl::Result<bool> Frame::GetVoxelAt(uint8_t x, uint8_t y, uint8_t z) const {
  if (!IsInside(x, y, z)) {
    return Error::kOutOfRange;
  }
  return GetVoxel(x, y, z) != 0u;
}

void Frame::SetVoxel(uint8_t x, uint8_t y, uint8_t z) {
  voxels_[y][z] = utl::Bit<uint8_t>::SetBit(voxels_[y][z], x);
}

void Frame::ClearVoxel(uint8_t x, uint8_t y, uint8_t z) {
  voxels_[y][z] = utl::Bit<uint8_t>::ClearBit(voxels_[y][z], x);
}

void Frame::WriteVoxel(uint8_t x, uint8_t y, uint8_t z, bool value) {
  voxels_[y][z] = utl::Bit<uint8_t>::WriteBit(voxels_[y][z], x, value);
}

uint8_t Frame::GetVoxel(uint8_t x, uint8_t y, uint8_t z) const {
  return utl::Bit<uint8_t>::ReadBit(voxels_[y][z], x) ? uint8_t{1u}
                                                      : uint8_t{0u};
}

utl::Result<uint8_t> Frame::GetVoxelsXAt(uint8_t y, uint8_t z) const {
  if (!IsInside(y, z)) {
    return Error::kOutOfRange;
  }
  return GetVoxelsX(y, z);
}

utl::Status Frame::SetVoxelsXAt(uint8_t y, uint8_t z, uint8_t value) {
  utl::Status const status{RangeStatus(IsInside(y, z))};
  if (status.IsOk()) {
    SetVoxelsX(y, z, value);
  }
  return status;
}

utl::Result<uint8_t> Frame::GetVoxelsYAt(uint8_t x, uint8_t z) const {
  if (!IsInside(x, z)) {
    return Error::kOutOfRange;
  }
  return GetVoxelsY(x, z);
}

utl::Status Frame::SetVoxelsYAt(uint8_t x, uint8_t z, uint8_t value) {
  utl::Status const status{RangeStatus(IsInside(x, z))};
  if (status.IsOk()) {
    SetVoxelsY(x, z, value);
  }
  return status;
}

utl::Result<uint8_t> Frame::GetVoxelsZAt(uint8_t x, uint8_t y) const {
  if (!IsInside(x, y)) {
    return Error::kOutOfRange;
  }
  return GetVoxelsZ(x, y);
}

utl::Status Frame::SetVoxelsZAt(uint8_t x, uint8_t y, uint8_t value) {
  utl::Status const status{RangeStatus(IsInside(x, y))};
  if (status.IsOk()) {
    SetVoxelsZ(x, y, value);
  }
  return status;
}

uint8_t Frame::GetVoxelsX(uint8_t y, uint8_t z) const { return voxels_[y][z]; }

void Frame::SetVoxelsX(uint8_t y, uint8_t z, uint8_t value) {
  voxels_[y][z] = value;
}

uint8_t Frame::GetVoxelsY(uint8_t x, uint8_t z) const {
  uint8_t value{0u};
  for (uint8_t y{0u}; y < kLedsPerSide; y++) {
    value = utl::Bit<uint8_t>::WriteBit(
        value, y, utl::Bit<uint8_t>::ReadBit(voxels_[y][z], x));
  }
  return value;
}

void Frame::SetVoxelsY(uint8_t x, uint8_t z, uint8_t value) {
  for (uint8_t y{0u}; y < kLedsPerSide; y++) {
    WriteVoxel(x, y, z, utl::Bit<uint8_t>::ReadBit(value, y));
  }
}

uint8_t Frame::GetVoxelsZ(uint8_t x, uint8_t y) const {
  uint8_t value{0u};
  for (uint8_t z{0u}; z < kLedsPerSide; z++) {
    value = utl::Bit<uint8_t>::WriteBit(
        value, z, utl::Bit<uint8_t>::ReadBit(voxels_[y][z], x));
  }
  return value;
}

void Frame::SetVoxelsZ(uint8_t x, uint8_t y, uint8_t value) {
  for (uint8_t z{0u}; z < kLedsPerSide; z++) {
    WriteVoxel(x, y, z, utl::Bit<uint8_t>::ReadBit(value, z));
  }
}

void Frame::ClearVoxels() { voxels_ = Voxels{}; }

void Frame::SetVoxels() {
  for (Row& row : voxels_) {
    row.fill(internal::kRowLit);
  }
}

utl::Status Frame::SetPlane(Plane plane) {
  utl::Status const status{RangeStatus(internal::IsInside(plane))};
  if (status.IsOk()) {
    WritePlane(plane, true);
  }
  return status;
}

utl::Status Frame::ClearPlane(Plane plane) {
  utl::Status const status{RangeStatus(internal::IsInside(plane))};
  if (status.IsOk()) {
    WritePlane(plane, false);
  }
  return status;
}

/*
 * Across Y and Z the plane is whole bytes of the frame, across X one bit of
 * each. A named axis and an index within the cube, as internal::IsInside()
 * lets through.
 */
void Frame::WritePlane(Plane plane, bool lit) {
  uint8_t const voxels{lit ? internal::kRowLit : uint8_t{0u}};
  uint8_t const index{plane.index};
  switch (plane.axis) {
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
    default:  // Axis::kZ, the one named axis left.
      for (Row& row : voxels_) {
        row[index] = voxels;
      }
      break;
  }
}

}  // namespace ledcube

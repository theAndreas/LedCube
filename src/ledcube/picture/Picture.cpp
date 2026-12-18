// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/picture/Picture.h"

#include <Utl.h>
#include <stdint.h>
#include <utl/bit.h>
#include <utl/result.h>
#include <utl/status.h>

#include "ledcube/Error.h"
#include "ledcube/Frame.h"
#include "ledcube/picture/Pen.h"
#include "ledcube/picture/level.h"

namespace ledcube {

utl::Status Picture::SetVoxelAt(uint8_t x, uint8_t y, uint8_t z, Pen pen) {
  if (!internal::IsInside(Voxel{x, y, z})) {
    return Error::kOutOfRange;
  }
  SetVoxel(x, y, z, pen);
  return utl::Status::Ok();
}

void Picture::SetVoxel(uint8_t x, uint8_t y, uint8_t z, Pen pen) {
  for (uint_fast8_t bit{0u}; bit < kBitPlanes; bit++) {
    bool const lit{
        utl::Bit<uint8_t>::ReadBit(pen.code(), static_cast<uint8_t>(bit))};
    planes_[bit].WriteVoxel(x, y, z, lit);
  }
}

utl::Result<uint8_t> Picture::GetVoxelAt(uint8_t x, uint8_t y,
                                         uint8_t z) const {
  if (!internal::IsInside(Voxel{x, y, z})) {
    return Error::kOutOfRange;
  }
  return GetVoxel(x, y, z);
}

uint8_t Picture::GetVoxel(uint8_t x, uint8_t y, uint8_t z) const {
  uint_fast8_t code{0u};
  for (uint_fast8_t bit{0u}; bit < kBitPlanes; bit++) {
    bool const lit{planes_[bit].GetVoxel(x, y, z) != 0u};
    code =
        utl::Bit<uint_fast8_t>::WriteBit(code, static_cast<uint8_t>(bit), lit);
  }
  return internal::ToLevel(static_cast<uint8_t>(code));
}

void Picture::ClearVoxels() {
  for (Frame& plane : planes_) {
    plane.ClearVoxels();
  }
}

void Picture::Lay(Frame const& drawn, Pen pen) {
  for (uint_fast8_t z{0u}; z < kLedsPerSide; z++) {
    for (uint_fast8_t y{0u}; y < kLedsPerSide; y++) {
      LayRow(drawn, static_cast<uint8_t>(y), static_cast<uint8_t>(z), pen);
    }
  }
}

// Sets the voxels of the row at `y` and `z` that `drawn` lights to the code of
// `pen`, a row of each plane at a time.
void Picture::LayRow(Frame const& drawn_frame, uint8_t y, uint8_t z, Pen pen) {
  uint8_t const drawn{drawn_frame.GetVoxelsX(y, z)};
  for (uint_fast8_t bit{0u}; bit < kBitPlanes; bit++) {
    uint8_t const row{planes_[bit].GetVoxelsX(y, z)};
    uint8_t const kept{
        utl::Bit<uint8_t>::ReadBitGroup(row, utl::Bit<uint8_t>::Invert(drawn))};
    bool const lit{
        utl::Bit<uint8_t>::ReadBit(pen.code(), static_cast<uint8_t>(bit))};
    uint8_t const laid{lit ? utl::Bit<uint8_t>::Combine(kept, drawn) : kept};
    planes_[bit].SetVoxelsX(y, z, laid);
  }
}

namespace internal {

void ReadLitVoxels(Picture const& picture, Frame& lit) {
  for (uint_fast8_t z{0u}; z < kLedsPerSide; z++) {
    for (uint_fast8_t y{0u}; y < kLedsPerSide; y++) {
      uint8_t row{0u};
      for (uint_fast8_t bit{0u}; bit < kBitPlanes; bit++) {
        Frame const& plane{picture.GetBitPlane(static_cast<uint8_t>(bit))};
        row = utl::Bit<uint8_t>::Combine(
            row,
            plane.GetVoxelsX(static_cast<uint8_t>(y), static_cast<uint8_t>(z)));
      }
      lit.SetVoxelsX(static_cast<uint8_t>(y), static_cast<uint8_t>(z), row);
    }
  }
}

}  // namespace internal
}  // namespace ledcube

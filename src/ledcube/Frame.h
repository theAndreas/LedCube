// Copyright 2017 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief The geometry of the cube, and a frame of its 512 voxels.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_FRAME_H_
#define LEDCUBE_SRC_LEDCUBE_FRAME_H_

#include <Utl.h>
#include <stdint.h>
#include <utl/array.h>
#include <utl/bit.h>

#include "ledcube/Error.h"
#include "ledcube/attributes.h"

namespace ledcube {

/*! \brief The LEDs along each edge of the cube. */
constexpr uint8_t kLedsPerSide{8};

/*! \brief An axis of the cube. */
enum class Axis : uint8_t {
  kX, /*!< Within a row, the bits of a byte of the frame. */
  kY, /*!< Across the rows of a layer. */
  kZ  /*!< Across the layers. */
};

namespace internal {

// Whether an enumerator names `axis`: a value cast from a number may not.
constexpr bool IsNamed(Axis axis) {
  return static_cast<uint8_t>(axis) <= static_cast<uint8_t>(Axis::kZ);
}

// The 512 voxels of a frame, a bit each: the voxels along x of a row are a
// byte, bit x the voxel at x, by y and z. LedCube keeps two, the one shown
// and the next, and gives a sketch the next one through functions of its own
// names, which check first that no frame waits to be shown; their
// documentation is LedCube's. Here, a checked function returns
// Error::kOutOfRange for a coordinate beyond the cube and leaves the frame and
// its out parameter as they were; one ending in Fast does not check, and a
// coordinate beyond the cube reads or writes outside the frame, which is
// undefined.
class Frame {
 public:
  LEDCUBE_NODISCARD Error SetVoxel(uint8_t x, uint8_t y, uint8_t z) {
    Error const error{RangeError(IsInside(x, y, z))};
    if (error == Error::kNone) {
      SetVoxelFast(x, y, z);
    }
    return error;
  }
  LEDCUBE_NODISCARD Error ClearVoxel(uint8_t x, uint8_t y, uint8_t z) {
    Error const error{RangeError(IsInside(x, y, z))};
    if (error == Error::kNone) {
      ClearVoxelFast(x, y, z);
    }
    return error;
  }
  LEDCUBE_NODISCARD Error WriteVoxel(uint8_t x, uint8_t y, uint8_t z,
                                     bool value) {
    Error const error{RangeError(IsInside(x, y, z))};
    if (error == Error::kNone) {
      WriteVoxelFast(x, y, z, value);
    }
    return error;
  }
  LEDCUBE_NODISCARD Error GetVoxel(uint8_t x, uint8_t y, uint8_t z,
                                   bool* value) const {
    Error const error{RangeError(IsInside(x, y, z))};
    if (error == Error::kNone) {
      *value = GetVoxelFast(x, y, z) != 0u;
    }
    return error;
  }

  void SetVoxelFast(uint8_t x, uint8_t y, uint8_t z) {
    voxels_[y][z] = utl::Bit<uint8_t>::SetBit(voxels_[y][z], x);
  }
  void ClearVoxelFast(uint8_t x, uint8_t y, uint8_t z) {
    voxels_[y][z] = utl::Bit<uint8_t>::ClearBit(voxels_[y][z], x);
  }
  void WriteVoxelFast(uint8_t x, uint8_t y, uint8_t z, bool value) {
    voxels_[y][z] = utl::Bit<uint8_t>::WriteBit(voxels_[y][z], x, value);
  }
  // 1 if the voxel is lit, 0 if not.
  uint8_t GetVoxelFast(uint8_t x, uint8_t y, uint8_t z) const {
    return utl::Bit<uint8_t>::ReadBit(voxels_[y][z], x) ? uint8_t{1u}
                                                        : uint8_t{0u};
  }

  // The voxels along an axis are a byte, the voxel at 0 in bit 0, set where
  // lit.
  LEDCUBE_NODISCARD Error GetVoxelsX(uint8_t y, uint8_t z,
                                     uint8_t* value) const;
  LEDCUBE_NODISCARD Error SetVoxelsX(uint8_t y, uint8_t z, uint8_t value);
  LEDCUBE_NODISCARD Error GetVoxelsY(uint8_t x, uint8_t z,
                                     uint8_t* value) const;
  LEDCUBE_NODISCARD Error SetVoxelsY(uint8_t x, uint8_t z, uint8_t value);
  LEDCUBE_NODISCARD Error GetVoxelsZ(uint8_t x, uint8_t y,
                                     uint8_t* value) const;
  LEDCUBE_NODISCARD Error SetVoxelsZ(uint8_t x, uint8_t y, uint8_t value);

  uint8_t GetVoxelsXFast(uint8_t y, uint8_t z) const { return voxels_[y][z]; }
  void SetVoxelsXFast(uint8_t y, uint8_t z, uint8_t value) {
    voxels_[y][z] = value;
  }
  uint8_t GetVoxelsYFast(uint8_t x, uint8_t z) const;
  void SetVoxelsYFast(uint8_t x, uint8_t z, uint8_t value);
  uint8_t GetVoxelsZFast(uint8_t x, uint8_t y) const;
  void SetVoxelsZFast(uint8_t x, uint8_t y, uint8_t value);

  void ClearVoxels() { voxels_ = Voxels{}; }
  void SetVoxels() {
    for (Row& row : voxels_) {
      row.fill(kAllLit);
    }
  }

  // The plane across `axis` at `index`: across Z a layer. Error::kOutOfRange
  // as well where no enumerator names `axis`.
  LEDCUBE_NODISCARD Error SetPlane(Axis axis, uint8_t index) {
    Error const error{RangeError(IsPlane(axis, index))};
    if (error == Error::kNone) {
      WritePlane(axis, index, true);
    }
    return error;
  }
  LEDCUBE_NODISCARD Error ClearPlane(Axis axis, uint8_t index) {
    Error const error{RangeError(IsPlane(axis, index))};
    if (error == Error::kNone) {
      WritePlane(axis, index, false);
    }
    return error;
  }

 private:
  // The voxels along x of a layer, by y; the frame is the layers, by z.
  using Row = utl::array<uint8_t, kLedsPerSide>;
  using Voxels = utl::array<Row, kLedsPerSide>;

  static constexpr uint8_t kAllLit{0xFFu};

  static constexpr bool IsInside(uint8_t coordinate) {
    return coordinate < kLedsPerSide;
  }
  static constexpr bool IsInside(uint8_t first, uint8_t second) {
    return IsInside(first) && IsInside(second);
  }
  static constexpr bool IsInside(uint8_t x, uint8_t y, uint8_t z) {
    return IsInside(x, y) && IsInside(z);
  }
  static constexpr bool IsPlane(Axis axis, uint8_t index) {
    return IsNamed(axis) && IsInside(index);
  }
  static constexpr Error RangeError(bool inside) {
    return inside ? Error::kNone : Error::kOutOfRange;
  }

  void WritePlane(Axis axis, uint8_t index, bool lit);

  Voxels voxels_{};
};

inline Error Frame::GetVoxelsX(uint8_t y, uint8_t z, uint8_t* value) const {
  Error const error{RangeError(IsInside(y, z))};
  if (error == Error::kNone) {
    *value = GetVoxelsXFast(y, z);
  }
  return error;
}

inline Error Frame::SetVoxelsX(uint8_t y, uint8_t z, uint8_t value) {
  Error const error{RangeError(IsInside(y, z))};
  if (error == Error::kNone) {
    SetVoxelsXFast(y, z, value);
  }
  return error;
}

inline Error Frame::GetVoxelsY(uint8_t x, uint8_t z, uint8_t* value) const {
  Error const error{RangeError(IsInside(x, z))};
  if (error == Error::kNone) {
    *value = GetVoxelsYFast(x, z);
  }
  return error;
}

inline Error Frame::SetVoxelsY(uint8_t x, uint8_t z, uint8_t value) {
  Error const error{RangeError(IsInside(x, z))};
  if (error == Error::kNone) {
    SetVoxelsYFast(x, z, value);
  }
  return error;
}

inline Error Frame::GetVoxelsZ(uint8_t x, uint8_t y, uint8_t* value) const {
  Error const error{RangeError(IsInside(x, y))};
  if (error == Error::kNone) {
    *value = GetVoxelsZFast(x, y);
  }
  return error;
}

inline Error Frame::SetVoxelsZ(uint8_t x, uint8_t y, uint8_t value) {
  Error const error{RangeError(IsInside(x, y))};
  if (error == Error::kNone) {
    SetVoxelsZFast(x, y, value);
  }
  return error;
}

inline uint8_t Frame::GetVoxelsYFast(uint8_t x, uint8_t z) const {
  uint8_t value{0u};
  for (uint8_t y{0u}; y < kLedsPerSide; y++) {
    value = utl::Bit<uint8_t>::WriteBit(
        value, y, utl::Bit<uint8_t>::ReadBit(voxels_[y][z], x));
  }
  return value;
}

inline void Frame::SetVoxelsYFast(uint8_t x, uint8_t z, uint8_t value) {
  for (uint8_t y{0u}; y < kLedsPerSide; y++) {
    WriteVoxelFast(x, y, z, utl::Bit<uint8_t>::ReadBit(value, y));
  }
}

inline uint8_t Frame::GetVoxelsZFast(uint8_t x, uint8_t y) const {
  uint8_t value{0u};
  for (uint8_t z{0u}; z < kLedsPerSide; z++) {
    value = utl::Bit<uint8_t>::WriteBit(
        value, z, utl::Bit<uint8_t>::ReadBit(voxels_[y][z], x));
  }
  return value;
}

inline void Frame::SetVoxelsZFast(uint8_t x, uint8_t y, uint8_t value) {
  for (uint8_t z{0u}; z < kLedsPerSide; z++) {
    WriteVoxelFast(x, y, z, utl::Bit<uint8_t>::ReadBit(value, z));
  }
}

// Across Y and Z the plane is whole bytes of the frame, across X one bit of
// each. A named axis and an index within the cube, as IsPlane() lets through.
inline void Frame::WritePlane(Axis axis, uint8_t index, bool lit) {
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

}  // namespace internal
}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_FRAME_H_

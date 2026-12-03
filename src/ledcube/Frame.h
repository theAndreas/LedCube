// Copyright 2017 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief The geometry of the cube, and Frame, its 512 voxels.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_FRAME_H_
#define LEDCUBE_SRC_LEDCUBE_FRAME_H_

#include <Utl.h>
#include <stdint.h>
#include <utl/array.h>

#include "ledcube/Error.h"
#include "ledcube/attributes.h"

namespace ledcube {

/*! \brief The LEDs along each edge of the cube. */
constexpr uint8_t kLedsPerSide{8};
/*! \brief The last coordinate along each axis, at the edge opposite 0. */
constexpr uint8_t kLastCoordinate{kLedsPerSide - 1u};

/*! \brief An axis of the cube. */
enum class Axis : uint8_t {
  kX, /*!< Within a row, the bits of a byte of the frame. */
  kY, /*!< Across the rows of a layer. */
  kZ  /*!< Across the layers. */
};

/*! \brief The place of a voxel in the cube. */
struct Voxel {
  uint8_t x; /*!< Its x, 0 to 7. */
  uint8_t y; /*!< Its y, 0 to 7. */
  uint8_t z; /*!< Its z, 0 to 7: its layer. */
};

/*! \brief A plane of the cube: its voxels at `index` along `axis`. */
struct Plane {
  Axis axis;     /*!< The axis it lies across: across Axis::kZ, a layer. */
  uint8_t index; /*!< Its coordinate along `axis`, 0 to 7. */
};

namespace internal {

// The voxels along x of a row, every one lit: a byte of the frame.
constexpr uint8_t kRowLit{0xFFu};

// Whether an enumerator names `axis`: a value cast from a number may not.
constexpr bool IsNamed(Axis axis) {
  return static_cast<uint8_t>(axis) <= static_cast<uint8_t>(Axis::kZ);
}

// Whether `coordinate` lies within the cube.
constexpr bool IsInside(uint8_t coordinate) {
  return coordinate <= kLastCoordinate;
}

constexpr bool IsInside(Voxel voxel) {
  return IsInside(voxel.x) && IsInside(voxel.y) && IsInside(voxel.z);
}

// Whether an enumerator names the plane's axis and its index lies within the
// cube.
constexpr bool IsInside(Plane plane) {
  return IsNamed(plane.axis) && IsInside(plane.index);
}

}  // namespace internal

/*!
 * \brief The 512 voxels of a frame of the cube, a bit each.
 *
 * A sketch draws a frame in LedCube::Draw(), which hands it the frame to show
 * next. The voxels along x of a row are a byte, bit x the voxel at x; a
 * function that reads or writes several voxels along an axis takes them as
 * such a byte, the voxel at 0 in bit 0, set where lit.
 *
 * A function that takes coordinates checks them and returns
 * Error::kOutOfRange beyond the cube, leaving the frame and what it would
 * read into as they were; its twin ending in `Fast` does not check, for a loop
 * whose bounds keep it within the cube.
 */
class Frame {
 public:
  /*!
   * \brief Lights the voxel at `x`, `y` and `z`.
   *
   * \param[in] x X-axis coordinate.
   * \param[in] y Y-axis coordinate.
   * \param[in] z Z-axis coordinate.
   * \return Error::kNone, or Error::kOutOfRange if a coordinate lies beyond the
   *         cube.
   */
  LEDCUBE_NODISCARD Error SetVoxel(uint8_t x, uint8_t y, uint8_t z);
  /*!
   * \brief Darkens the voxel at `x`, `y` and `z`.
   *
   * \param[in] x X-axis coordinate.
   * \param[in] y Y-axis coordinate.
   * \param[in] z Z-axis coordinate.
   * \return Error::kNone, or Error::kOutOfRange if a coordinate lies beyond the
   *         cube.
   */
  LEDCUBE_NODISCARD Error ClearVoxel(uint8_t x, uint8_t y, uint8_t z);
  /*!
   * \brief Lights or darkens the voxel at `x`, `y` and `z`.
   *
   * \param[in] x X-axis coordinate.
   * \param[in] y Y-axis coordinate.
   * \param[in] z Z-axis coordinate.
   * \param[in] value True to light it, false to darken it.
   * \return Error::kNone, or Error::kOutOfRange if a coordinate lies beyond the
   *         cube.
   */
  LEDCUBE_NODISCARD Error WriteVoxel(uint8_t x, uint8_t y, uint8_t z,
                                     bool value);
  /*!
   * \brief Reads whether the voxel at `x`, `y` and `z` is lit.
   *
   * \param[in] x X-axis coordinate.
   * \param[in] y Y-axis coordinate.
   * \param[in] z Z-axis coordinate.
   * \param[out] value True if it is lit; left as it is on an error.
   * \return Error::kNone, or Error::kOutOfRange if a coordinate lies beyond the
   *         cube.
   */
  LEDCUBE_NODISCARD Error GetVoxel(uint8_t x, uint8_t y, uint8_t z,
                                   bool* value) const;

  /*!
   * \brief Lights the voxel at `x`, `y` and `z`, unchecked.
   *
   * \param[in] x X-axis coordinate.
   * \param[in] y Y-axis coordinate.
   * \param[in] z Z-axis coordinate.
   * \pre Each coordinate is below kLedsPerSide; beyond, it reads or writes
   *      outside the frame, which is undefined.
   */
  void SetVoxelFast(uint8_t x, uint8_t y, uint8_t z);
  /*!
   * \brief Darkens the voxel at `x`, `y` and `z`, unchecked.
   *
   * \param[in] x X-axis coordinate.
   * \param[in] y Y-axis coordinate.
   * \param[in] z Z-axis coordinate.
   * \pre As SetVoxelFast().
   */
  void ClearVoxelFast(uint8_t x, uint8_t y, uint8_t z);
  /*!
   * \brief Lights or darkens the voxel at `x`, `y` and `z`, unchecked.
   *
   * \param[in] x X-axis coordinate.
   * \param[in] y Y-axis coordinate.
   * \param[in] z Z-axis coordinate.
   * \param[in] value True to light it, false to darken it.
   * \pre As SetVoxelFast().
   */
  void WriteVoxelFast(uint8_t x, uint8_t y, uint8_t z, bool value);
  /*!
   * \brief Returns whether the voxel at `x`, `y` and `z` is lit, unchecked.
   *
   * \param[in] x X-axis coordinate.
   * \param[in] y Y-axis coordinate.
   * \param[in] z Z-axis coordinate.
   * \return 1 if it is lit, 0 if not.
   * \pre As SetVoxelFast().
   */
  uint8_t GetVoxelFast(uint8_t x, uint8_t y, uint8_t z) const;

  /*!
   * \brief Reads the voxels along x at `y` and `z`.
   *
   * \param[in] y Y-axis coordinate.
   * \param[in] z Z-axis coordinate.
   * \param[out] value The voxels, a bit each; left as it is on an error.
   * \return Error::kNone, or Error::kOutOfRange if a coordinate lies beyond the
   *         cube.
   */
  LEDCUBE_NODISCARD Error GetVoxelsX(uint8_t y, uint8_t z,
                                     uint8_t* value) const;
  /*!
   * \brief Writes the voxels along x at `y` and `z`.
   *
   * \param[in] y Y-axis coordinate.
   * \param[in] z Z-axis coordinate.
   * \param[in] value The voxels, a bit each, set to light it.
   * \return Error::kNone, or Error::kOutOfRange if a coordinate lies beyond the
   *         cube.
   */
  LEDCUBE_NODISCARD Error SetVoxelsX(uint8_t y, uint8_t z, uint8_t value);
  /*!
   * \brief Reads the voxels along y at `x` and `z`.
   *
   * \param[in] x X-axis coordinate.
   * \param[in] z Z-axis coordinate.
   * \param[out] value The voxels, a bit each; left as it is on an error.
   * \return Error::kNone, or Error::kOutOfRange if a coordinate lies beyond the
   *         cube.
   */
  LEDCUBE_NODISCARD Error GetVoxelsY(uint8_t x, uint8_t z,
                                     uint8_t* value) const;
  /*!
   * \brief Writes the voxels along y at `x` and `z`.
   *
   * \param[in] x X-axis coordinate.
   * \param[in] z Z-axis coordinate.
   * \param[in] value The voxels, a bit each, set to light it.
   * \return Error::kNone, or Error::kOutOfRange if a coordinate lies beyond the
   *         cube.
   */
  LEDCUBE_NODISCARD Error SetVoxelsY(uint8_t x, uint8_t z, uint8_t value);
  /*!
   * \brief Reads the voxels along z at `x` and `y`.
   *
   * \param[in] x X-axis coordinate.
   * \param[in] y Y-axis coordinate.
   * \param[out] value The voxels, a bit each; left as it is on an error.
   * \return Error::kNone, or Error::kOutOfRange if a coordinate lies beyond the
   *         cube.
   */
  LEDCUBE_NODISCARD Error GetVoxelsZ(uint8_t x, uint8_t y,
                                     uint8_t* value) const;
  /*!
   * \brief Writes the voxels along z at `x` and `y`.
   *
   * \param[in] x X-axis coordinate.
   * \param[in] y Y-axis coordinate.
   * \param[in] value The voxels, a bit each, set to light it.
   * \return Error::kNone, or Error::kOutOfRange if a coordinate lies beyond the
   *         cube.
   */
  LEDCUBE_NODISCARD Error SetVoxelsZ(uint8_t x, uint8_t y, uint8_t value);

  /*!
   * \brief Returns the voxels along x at `y` and `z`, unchecked.
   *
   * \param[in] y Y-axis coordinate.
   * \param[in] z Z-axis coordinate.
   * \return The voxels, a bit each, set where lit.
   * \pre As SetVoxelFast().
   */
  uint8_t GetVoxelsXFast(uint8_t y, uint8_t z) const;
  /*!
   * \brief Writes the voxels along x at `y` and `z`, unchecked.
   *
   * \param[in] y Y-axis coordinate.
   * \param[in] z Z-axis coordinate.
   * \param[in] value The voxels, a bit each, set to light it.
   * \pre As SetVoxelFast().
   */
  void SetVoxelsXFast(uint8_t y, uint8_t z, uint8_t value);
  /*!
   * \brief Returns the voxels along y at `x` and `z`, unchecked.
   *
   * \param[in] x X-axis coordinate.
   * \param[in] z Z-axis coordinate.
   * \return The voxels, a bit each, set where lit.
   * \pre As SetVoxelFast().
   */
  uint8_t GetVoxelsYFast(uint8_t x, uint8_t z) const;
  /*!
   * \brief Writes the voxels along y at `x` and `z`, unchecked.
   *
   * \param[in] x X-axis coordinate.
   * \param[in] z Z-axis coordinate.
   * \param[in] value The voxels, a bit each, set to light it.
   * \pre As SetVoxelFast().
   */
  void SetVoxelsYFast(uint8_t x, uint8_t z, uint8_t value);
  /*!
   * \brief Returns the voxels along z at `x` and `y`, unchecked.
   *
   * \param[in] x X-axis coordinate.
   * \param[in] y Y-axis coordinate.
   * \return The voxels, a bit each, set where lit.
   * \pre As SetVoxelFast().
   */
  uint8_t GetVoxelsZFast(uint8_t x, uint8_t y) const;
  /*!
   * \brief Writes the voxels along z at `x` and `y`, unchecked.
   *
   * \param[in] x X-axis coordinate.
   * \param[in] y Y-axis coordinate.
   * \param[in] value The voxels, a bit each, set to light it.
   * \pre As SetVoxelFast().
   */
  void SetVoxelsZFast(uint8_t x, uint8_t y, uint8_t value);

  /*!
   * \brief Darkens every voxel.
   */
  void ClearVoxels();
  /*!
   * \brief Lights every voxel.
   */
  void SetVoxels();

  /*!
   * \brief Lights every voxel of the plane across `axis` at `index`.
   *
   * \code{.cpp}
   * ledcube::Discard(frame.SetPlane(ledcube::Axis::kZ, 0));  // the bottom
   * layer
   * \endcode
   *
   * \param[in] axis The axis the plane lies across: across kZ it is a layer.
   * \param[in] index Its coordinate along `axis`.
   * \return Error::kNone, or Error::kOutOfRange if `index` lies beyond the
   *         cube, or no enumerator names `axis`.
   */
  LEDCUBE_NODISCARD Error SetPlane(Axis axis, uint8_t index);
  /*!
   * \brief Darkens every voxel of the plane across `axis` at `index`.
   *
   * \param[in] axis The axis the plane lies across: across kZ it is a layer.
   * \param[in] index Its coordinate along `axis`.
   * \return As SetPlane().
   */
  LEDCUBE_NODISCARD Error ClearPlane(Axis axis, uint8_t index);

 private:
  // The voxels along x of a layer, by y; the frame is the layers, by z.
  using Row = utl::array<uint8_t, kLedsPerSide>;
  using Voxels = utl::array<Row, kLedsPerSide>;

  static constexpr bool IsInside(uint8_t first, uint8_t second) {
    return internal::IsInside(first) && internal::IsInside(second);
  }
  static constexpr bool IsInside(uint8_t x, uint8_t y, uint8_t z) {
    return internal::IsInside(Voxel{x, y, z});
  }
  static constexpr bool IsPlane(Axis axis, uint8_t index) {
    return internal::IsInside(Plane{axis, index});
  }
  static constexpr Error RangeError(bool inside) {
    return inside ? Error::kNone : Error::kOutOfRange;
  }

  void WritePlane(Axis axis, uint8_t index, bool lit);

  Voxels voxels_{};
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_FRAME_H_

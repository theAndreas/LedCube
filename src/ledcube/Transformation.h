// Copyright 2017 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Transformation, which shifts and turns the voxels of a LedCube.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_TRANSFORMATION_H_
#define LEDCUBE_SRC_LEDCUBE_TRANSFORMATION_H_

// The AVR has no standard library, so the ETL is told so before its first
// header; a sketch that includes the ETL itself before this header defines it.
#ifndef ETL_NO_STL
#define ETL_NO_STL
#endif

#include <Embedded_Template_Library.h>
#include <etl/array.h>
#include <stdint.h>

#include "LedCube.h"
#include "ledcube/Bit.h"
#include "ledcube/Error.h"
#include "ledcube/attributes.h"

namespace ledcube {

/*! \brief The direction to turn in, looking along the axis. */
enum class RotationDirection : uint8_t {
  kClockwise,       /*!< Clockwise. */
  kCounterclockwise /*!< Counterclockwise. */
};

/*!
 * \brief Shifts and turns the voxels of a cube.
 *
 * \code{.cpp}
 * ledcube::LedCube<13, 11, 12> cube;
 * ledcube::Transformation<decltype(cube)> transformation(&cube);
 * \endcode
 *
 * \tparam Cube The type of the cube, a `LedCube`.
 */
template <typename Cube>
class Transformation {
 public:
  /*!
   * \brief Makes the transformations of `cube`.
   *
   * \param[in] cube The cube to transform, which outlives this.
   */
  explicit Transformation(Cube* cube) : cube_{cube} {}

  LEDCUBE_NODISCARD Error ShiftCircle(Axis axis, RotationDirection direction,
                                      uint8_t circle);
  void ShiftForward(bool rotate = false);
  void ShiftBackward(bool rotate = false);
  void ShiftUpward(bool rotate = false);
  void ShiftDownward(bool rotate = false);
  void ShiftLeft(bool rotate = false);
  void ShiftRight(bool rotate = false);

  void ShiftForwardFast(bool rotate = false);
  void ShiftBackwardFast(bool rotate = false);

 private:
  // A voxel of a plane, by its coordinates along the plane's two axes.
  struct PlaneVoxel {
    uint8_t u;
    uint8_t v;
  };

  // The axes, which ToCube() takes by their values 0 to 2.
  static constexpr uint8_t kAxes{3u};
  static constexpr uint8_t kCircles{kLedsPerSide / 2u};
  // The last voxel along an axis, at the edge opposite the 0.
  static constexpr uint8_t kLast{kLedsPerSide - 1u};
  using Point = etl::array<uint8_t, kAxes>;

  static constexpr bool IsNamed(Axis axis) {
    return static_cast<uint8_t>(axis) < kAxes;
  }
  static constexpr bool IsNamed(RotationDirection direction) {
    return (direction == RotationDirection::kClockwise) ||
           (direction == RotationDirection::kCounterclockwise);
  }
  // The steps along an edge of the circle whose voxels start at `first`.
  static constexpr uint8_t EdgeLength(uint8_t first) {
    return static_cast<uint8_t>(kLedsPerSide - 1u - (2u * first));
  }

  static PlaneVoxel CircleVoxel(uint8_t first, uint8_t index);
  static Point ToCube(Axis axis, PlaneVoxel voxel, uint8_t depth);

  Cube* cube_;
};

// ToCube() takes the axes as the indices of x, y and z.
static_assert(static_cast<uint8_t>(Axis::kX) == 0u, "Axis: kX is 0");
static_assert(static_cast<uint8_t>(Axis::kY) == 1u, "Axis: kY is 1");
static_assert(static_cast<uint8_t>(Axis::kZ) == 2u, "Axis: kZ is 2");

template <typename Cube>
void Transformation<Cube>::ShiftForward(bool rotate) {
  for (uint8_t z{0u}; z < kLedsPerSide; z++) {
    uint8_t const front{cube_->GetVoxelsYFast(0u, z)};
    for (uint8_t x{0u}; x < kLast; x++) {
      cube_->SetVoxelsYFast(
          x, z, cube_->GetVoxelsYFast(static_cast<uint8_t>(x + 1u), z));
    }
    cube_->SetVoxelsYFast(kLast, z, rotate ? front : uint8_t{0u});
  }
}

template <typename Cube>
void Transformation<Cube>::ShiftBackward(bool rotate) {
  for (uint8_t z{0u}; z < kLedsPerSide; z++) {
    uint8_t const back{cube_->GetVoxelsYFast(kLast, z)};
    for (uint8_t x{1u}; x < kLedsPerSide; x++) {
      cube_->SetVoxelsYFast(
          x, z, cube_->GetVoxelsYFast(static_cast<uint8_t>(x - 1u), z));
    }
    cube_->SetVoxelsYFast(0u, z, rotate ? back : uint8_t{0u});
  }
}

template <typename Cube>
void Transformation<Cube>::ShiftUpward(bool rotate) {
  for (uint8_t y{0u}; y < kLedsPerSide; y++) {
    uint8_t const top{cube_->GetVoxelsXFast(y, kLast)};
    for (uint8_t z{1u}; z < kLedsPerSide; z++) {
      cube_->SetVoxelsXFast(
          y, z, cube_->GetVoxelsXFast(y, static_cast<uint8_t>(z - 1u)));
    }
    cube_->SetVoxelsXFast(y, 0u, rotate ? top : uint8_t{0u});
  }
}

template <typename Cube>
void Transformation<Cube>::ShiftDownward(bool rotate) {
  for (uint8_t y{0u}; y < kLedsPerSide; y++) {
    uint8_t const bottom{cube_->GetVoxelsXFast(y, 0u)};
    for (uint8_t z{0u}; z < kLast; z++) {
      cube_->SetVoxelsXFast(
          y, z, cube_->GetVoxelsXFast(y, static_cast<uint8_t>(z + 1u)));
    }
    cube_->SetVoxelsXFast(y, kLast, rotate ? bottom : uint8_t{0u});
  }
}

template <typename Cube>
void Transformation<Cube>::ShiftLeft(bool rotate) {
  for (uint8_t z{0u}; z < kLedsPerSide; z++) {
    uint8_t const left{cube_->GetVoxelsXFast(0u, z)};
    for (uint8_t y{0u}; y < kLast; y++) {
      cube_->SetVoxelsXFast(
          y, z, cube_->GetVoxelsXFast(static_cast<uint8_t>(y + 1u), z));
    }
    cube_->SetVoxelsXFast(kLast, z, rotate ? left : uint8_t{0u});
  }
}

template <typename Cube>
void Transformation<Cube>::ShiftRight(bool rotate) {
  for (uint8_t z{0u}; z < kLedsPerSide; z++) {
    uint8_t const right{cube_->GetVoxelsXFast(kLast, z)};
    for (uint8_t y{1u}; y < kLedsPerSide; y++) {
      cube_->SetVoxelsXFast(
          y, z, cube_->GetVoxelsXFast(static_cast<uint8_t>(y - 1u), z));
    }
    cube_->SetVoxelsXFast(0u, z, rotate ? right : uint8_t{0u});
  }
}

template <typename Cube>
void Transformation<Cube>::ShiftForwardFast(bool rotate) {
  for (uint8_t z{0u}; z < kLedsPerSide; z++) {
    for (uint8_t y{0u}; y < kLedsPerSide; y++) {
      uint8_t const row{cube_->GetVoxelsXFast(y, z)};
      cube_->SetVoxelsXFast(y, z, Bit<uint8_t>::ShiftDown(row, 1u));
      if (rotate) {
        cube_->WriteVoxelFast(kLast, y, z, Bit<uint8_t>::ReadBit(row, 0u));
      }
    }
  }
}

template <typename Cube>
void Transformation<Cube>::ShiftBackwardFast(bool rotate) {
  for (uint8_t z{0u}; z < kLedsPerSide; z++) {
    for (uint8_t y{0u}; y < kLedsPerSide; y++) {
      uint8_t const row{cube_->GetVoxelsXFast(y, z)};
      cube_->SetVoxelsXFast(y, z, Bit<uint8_t>::ShiftUp(row, 1u));
      if (rotate) {
        cube_->WriteVoxelFast(0u, y, z, Bit<uint8_t>::ReadBit(row, kLast));
      }
    }
  }
}

/*!
 * \brief Turns a circle of every plane across `axis` by one voxel.
 *
 * A circle is a ring of voxels around the axis: circle 1 the outermost, the
 * edges of the plane, circle 4 the innermost, of 2 by 2 voxels. The planes
 * across X are those of y and z, across Y of z and x, across Z of x and y, the
 * plane's two axes in that order. It reads the frame shown and writes the
 * next: there, only the voxels of the circle change.
 *
 * \param[in] axis The axis to turn about.
 * \param[in] direction The direction, looking along the axis from its 0 on.
 * \param[in] circle The circle, 1 to 4.
 * \return Error::kNone, or Error::kOutOfRange if the circle is none of 1 to 4,
 *         or the axis or the direction none its enum names.
 */
template <typename Cube>
Error Transformation<Cube>::ShiftCircle(Axis axis, RotationDirection direction,
                                        uint8_t circle) {
  bool const named{IsNamed(axis) && IsNamed(direction)};
  bool const inside{(circle > 0u) && (circle <= kCircles)};
  if (!named || !inside) {
    return Error::kOutOfRange;
  }
  uint8_t const first{static_cast<uint8_t>(circle - 1u)};
  uint8_t const length{static_cast<uint8_t>(4u * EdgeLength(first))};
  // Clockwise each voxel takes the state of the next along the circle,
  // counterclockwise that of the one before.
  bool const clockwise{direction == RotationDirection::kClockwise};
  uint8_t const step{clockwise ? uint8_t{1u}
                               : static_cast<uint8_t>(length - 1u)};
  for (uint8_t depth{0u}; depth < kLedsPerSide; depth++) {
    for (uint8_t index{0u}; index < length; index++) {
      uint8_t const from{static_cast<uint8_t>((index + step) % length)};
      Point const source{ToCube(axis, CircleVoxel(first, from), depth)};
      Point const target{ToCube(axis, CircleVoxel(first, index), depth)};
      bool const lit{cube_->GetVoxelFast(source[0], source[1], source[2]) !=
                     0u};
      cube_->WriteVoxelFast(target[0], target[1], target[2], lit);
    }
  }
  return Error::kNone;
}

// The voxel at `index` along the circle whose voxels start at `first`: up its
// first edge, along the far one, down the last and back along the near one.
template <typename Cube>
typename Transformation<Cube>::PlaneVoxel Transformation<Cube>::CircleVoxel(
    uint8_t first, uint8_t index) {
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
template <typename Cube>
typename Transformation<Cube>::Point Transformation<Cube>::ToCube(
    Axis axis, PlaneVoxel voxel, uint8_t depth) {
  uint8_t const across{static_cast<uint8_t>(axis)};
  Point point{};
  point[across] = depth;
  point[(across + 1u) % kAxes] = voxel.u;
  point[(across + 2u) % kAxes] = voxel.v;
  return point;
}

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_TRANSFORMATION_H_

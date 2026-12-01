// Copyright 2017 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Transformation, which shifts and turns the voxels of a LedCube.
 */

#ifndef _TRANSFORMATION_H_
#define _TRANSFORMATION_H_

// The AVR has no standard library, so the ETL is told so before its first
// header; a sketch that includes the ETL itself before this header defines it.
#ifndef ETL_NO_STL
#define ETL_NO_STL
#endif

#include <Embedded_Template_Library.h>
#include <etl/array.h>
#include <stdint.h>

#include "Arduino.h"
#include "LedCube.h"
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
 private:
  // stdReturnType ShiftCircle(LedCube*, Axis,
  // RotationDirection, uint8_t);
  Cube* cube_;

 public:
  Transformation(Cube* cube);
  ~Transformation();

  LEDCUBE_NODISCARD Error ShiftCircle(Axis axis, RotationDirection direction,
                                      uint8_t circle);
  void ShiftForward(bool = false);
  void ShiftBackward(bool = false);
  void ShiftUpward(bool = false);
  void ShiftDownward(bool = false);
  void ShiftLeft(bool = false);
  void ShiftRight(bool = false);

  void ShiftForwardFast(bool = false);
  void ShiftBackwardFast(bool = false);

 private:
  // A voxel of a plane, by its coordinates along the plane's two axes.
  struct PlaneVoxel {
    uint8_t u;
    uint8_t v;
  };

  // The axes, which ToCube() takes by their values 0 to 2.
  static constexpr uint8_t kAxes{3u};
  static constexpr uint8_t kCircles{kLedsPerSide / 2u};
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
};

// ToCube() takes the axes as the indices of x, y and z.
static_assert(static_cast<uint8_t>(Axis::kX) == 0u, "Axis: kX is 0");
static_assert(static_cast<uint8_t>(Axis::kY) == 1u, "Axis: kY is 1");
static_assert(static_cast<uint8_t>(Axis::kZ) == 2u, "Axis: kZ is 2");

template <typename Cube>
Transformation<Cube>::Transformation(Cube* cube) {
  cube_ = cube;
}

template <typename Cube>
Transformation<Cube>::~Transformation() {}

template <typename Cube>
void Transformation<Cube>::ShiftForward(bool rotate) {
  for (uint8_t z = 0; z < kLedsPerSide; z++) {
    for (uint8_t x = 0; x < kLedsPerSide - 1; x++) {
      cube_->SetVoxelsYFast(x, z, cube_->GetVoxelsYFast(x + 1, z));
    }
    if (rotate)
      cube_->SetVoxelsYFast(kLedsPerSide - 1, z, cube_->GetVoxelsYFast(0, z));
    else
      cube_->SetVoxelsYFast(kLedsPerSide - 1, z, 0);
  }
}

template <typename Cube>
void Transformation<Cube>::ShiftBackward(bool rotate) {
  for (uint8_t z = 0; z < kLedsPerSide; z++) {
    for (uint8_t x = 1; x < kLedsPerSide; x++) {
      cube_->SetVoxelsYFast(x, z, cube_->GetVoxelsYFast(x - 1, z));
    }
    if (rotate)
      cube_->SetVoxelsYFast(0, z, cube_->GetVoxelsYFast(kLedsPerSide - 1, z));
    else
      cube_->SetVoxelsYFast(0, z, 0);
  }
}

template <typename Cube>
void Transformation<Cube>::ShiftUpward(bool rotate) {
  for (uint8_t y = 0; y < kLedsPerSide; y++) {
    for (uint8_t z = 1; z < kLedsPerSide; z++) {
      cube_->SetVoxelsXFast(y, z, cube_->GetVoxelsXFast(y, z - 1));
    }
    if (rotate)
      cube_->SetVoxelsXFast(y, 0, cube_->GetVoxelsXFast(y, kLedsPerSide - 1));
    else
      cube_->SetVoxelsXFast(y, 0, 0);
  }
}

template <typename Cube>
void Transformation<Cube>::ShiftDownward(bool rotate) {
  for (uint8_t y = 0; y < kLedsPerSide; y++) {
    for (uint8_t z = 0; z < kLedsPerSide - 1; z++) {
      cube_->SetVoxelsXFast(y, z, cube_->GetVoxelsXFast(y, z + 1));
    }
    if (rotate)
      cube_->SetVoxelsXFast(y, kLedsPerSide - 1, cube_->GetVoxelsXFast(y, 0));
    else
      cube_->SetVoxelsXFast(y, kLedsPerSide - 1, 0);
  }
}

template <typename Cube>
void Transformation<Cube>::ShiftLeft(bool rotate) {
  for (uint8_t z = 0; z < kLedsPerSide; z++) {
    for (uint8_t y = 0; y < kLedsPerSide - 1; y++) {
      cube_->SetVoxelsXFast(y, z, cube_->GetVoxelsXFast(y + 1, z));
    }
    if (rotate)
      cube_->SetVoxelsXFast(kLedsPerSide - 1, z, cube_->GetVoxelsXFast(0, z));
    else
      cube_->SetVoxelsXFast(kLedsPerSide - 1, z, 0);
  }
}

template <typename Cube>
void Transformation<Cube>::ShiftRight(bool rotate) {
  for (uint8_t z = 0; z < kLedsPerSide; z++) {
    for (uint8_t y = 1; y < kLedsPerSide; y++) {
      cube_->SetVoxelsXFast(y, z, cube_->GetVoxelsXFast(y - 1, z));
    }
    if (rotate)
      cube_->SetVoxelsXFast(0, z, cube_->GetVoxelsXFast(kLedsPerSide - 1, z));
    else
      cube_->SetVoxelsXFast(0, z, 0);
  }
}

template <typename Cube>
void Transformation<Cube>::ShiftForwardFast(bool rotate) {
  for (uint8_t z = 0; z < kLedsPerSide; z++) {
    for (uint8_t y = 0; y < kLedsPerSide; y++) {
      cube_->SetVoxelsXFast(y, z, cube_->GetVoxelsXFast(y, z) >> 1);
      if (rotate)
        cube_->WriteVoxelFast(kLedsPerSide - 1, y, z,
                              cube_->GetVoxelFast(0, y, z));
    }
  }
}

template <typename Cube>
void Transformation<Cube>::ShiftBackwardFast(bool rotate) {
  for (uint8_t z = 0; z < kLedsPerSide; z++) {
    for (uint8_t y = 0; y < kLedsPerSide; y++) {
      cube_->SetVoxelsXFast(y, z, cube_->GetVoxelsXFast(y, z) << 1);
      if (rotate)
        cube_->WriteVoxelFast(0, y, z,
                              cube_->GetVoxelFast(kLedsPerSide - 1, y, z));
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

#endif

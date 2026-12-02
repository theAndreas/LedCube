// Copyright 2017 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Transformation, which shifts and turns the voxels of a LedCube.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_TRANSFORMATION_H_
#define LEDCUBE_SRC_LEDCUBE_TRANSFORMATION_H_

#include <Utl.h>
#include <stdint.h>
#include <utl/array.h>
#include <utl/bit.h>
#include <utl/reference_wrapper.h>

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
 * ledcube::Transformation<decltype(cube)> transformation{cube};
 * \endcode
 *
 * \tparam Cube The type of the cube, a `LedCube`.
 */
template <typename Cube>
class Transformation {
 public:
  /*!
   * \brief Makes the transformations of `cube`, when compiling where `cube` is
   *        a global one.
   *
   * \param[in] cube The cube to transform, which outlives this.
   */
  explicit constexpr Transformation(Cube& cube) : cube_{cube} {}

  LEDCUBE_NODISCARD Error ShiftCircle(Axis axis, RotationDirection direction,
                                      uint8_t circle);
  LEDCUBE_NODISCARD Error Rotate(Axis axis, RotationDirection direction);
  LEDCUBE_NODISCARD Error Mirror(Axis axis);
  /*!
   * \brief Moves every voxel one step along x, towards x = 0.
   *
   * It works on the next frame, as drawn so far.
   *
   * \param[in] rotate True to move the voxels shifted out at x = 0 in at x = 7;
   *                   false to leave x = 7 dark.
   * \return Error::kNone, or Error::kWrongState while the cube's
   *         next_frame_ready(), as its Update() may then copy into the next
   *         frame.
   */
  LEDCUBE_NODISCARD Error ShiftForward(bool rotate = false);
  /*!
   * \brief Moves every voxel one step along x, towards x = 7.
   *
   * It works on the next frame, as drawn so far.
   *
   * \param[in] rotate True to move the voxels shifted out at x = 7 in at x = 0;
   *                   false to leave x = 0 dark.
   * \return Error::kNone, or Error::kWrongState while the cube's
   *         next_frame_ready(), as its Update() may then copy into the next
   *         frame.
   */
  LEDCUBE_NODISCARD Error ShiftBackward(bool rotate = false);
  /*!
   * \brief Moves every voxel one layer up, towards z = 7.
   *
   * It works on the next frame, as drawn so far.
   *
   * \param[in] rotate True to move the voxels shifted out at z = 7 in at z = 0;
   *                   false to leave z = 0 dark.
   * \return Error::kNone, or Error::kWrongState while the cube's
   *         next_frame_ready(), as its Update() may then copy into the next
   *         frame.
   */
  LEDCUBE_NODISCARD Error ShiftUpward(bool rotate = false);
  /*!
   * \brief Moves every voxel one layer down, towards z = 0.
   *
   * It works on the next frame, as drawn so far.
   *
   * \param[in] rotate True to move the voxels shifted out at z = 0 in at z = 7;
   *                   false to leave z = 7 dark.
   * \return Error::kNone, or Error::kWrongState while the cube's
   *         next_frame_ready(), as its Update() may then copy into the next
   *         frame.
   */
  LEDCUBE_NODISCARD Error ShiftDownward(bool rotate = false);
  /*!
   * \brief Moves every voxel one step along y, towards y = 0.
   *
   * It works on the next frame, as drawn so far.
   *
   * \param[in] rotate True to move the voxels shifted out at y = 0 in at y = 7;
   *                   false to leave y = 7 dark.
   * \return Error::kNone, or Error::kWrongState while the cube's
   *         next_frame_ready(), as its Update() may then copy into the next
   *         frame.
   */
  LEDCUBE_NODISCARD Error ShiftLeft(bool rotate = false);
  /*!
   * \brief Moves every voxel one step along y, towards y = 7.
   *
   * It works on the next frame, as drawn so far.
   *
   * \param[in] rotate True to move the voxels shifted out at y = 7 in at y = 0;
   *                   false to leave y = 0 dark.
   * \return Error::kNone, or Error::kWrongState while the cube's
   *         next_frame_ready(), as its Update() may then copy into the next
   *         frame.
   */
  LEDCUBE_NODISCARD Error ShiftRight(bool rotate = false);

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
  using Point = utl::array<uint8_t, kAxes>;
  // A copy of a frame, its voxels along x by y and z, as the cube keeps them.
  using FrameCopy = utl::array<utl::array<uint8_t, kLedsPerSide>, kLedsPerSide>;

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
  // The axis after `axis` in the order x, y, z, x, by a comparison: the AVR
  // computes a % in a call of a division, some 200 cycles.
  static constexpr uint8_t NextAxis(uint8_t axis) {
    return ((axis + 1u) < kAxes) ? static_cast<uint8_t>(axis + 1u)
                                 : uint8_t{0u};
  }
  // Where a quarter turn takes `voxel` of a plane: clockwise each voxel moves
  // on as ShiftCircle() moves it, by an edge of its circle.
  static constexpr PlaneVoxel Turned(PlaneVoxel voxel, bool clockwise) {
    return clockwise
               ? PlaneVoxel{static_cast<uint8_t>(kLast - voxel.v), voxel.u}
               : PlaneVoxel{voxel.v, static_cast<uint8_t>(kLast - voxel.u)};
  }
  static bool IsLitIn(FrameCopy const& frame, Point point) {
    return utl::Bit<uint8_t>::ReadBit(frame[point[1]][point[2]], point[0]);
  }

  bool IsLit(Point point) {
    return cube_.get().GetVoxelFast(point[0], point[1], point[2]) != 0u;
  }
  void Light(Point point, bool lit) {
    cube_.get().WriteVoxelFast(point[0], point[1], point[2], lit);
  }
  void TurnCircle(Axis axis, uint8_t first, bool clockwise, uint8_t depth);
  FrameCopy Copy();

  utl::reference_wrapper<Cube> cube_;
};

// ToCube() takes the axes as the indices of x, y and z.
static_assert(static_cast<uint8_t>(Axis::kX) == 0u, "Axis: kX is 0");
static_assert(static_cast<uint8_t>(Axis::kY) == 1u, "Axis: kY is 1");
static_assert(static_cast<uint8_t>(Axis::kZ) == 2u, "Axis: kZ is 2");

template <typename Cube>
Error Transformation<Cube>::ShiftForward(bool rotate) {
  if (cube_.get().next_frame_ready()) {
    return Error::kWrongState;
  }
  for (uint8_t z{0u}; z < kLedsPerSide; z++) {
    for (uint8_t y{0u}; y < kLedsPerSide; y++) {
      uint8_t const row{cube_.get().GetVoxelsXFast(y, z)};
      cube_.get().SetVoxelsXFast(y, z, utl::Bit<uint8_t>::ShiftDown(row, 1u));
      if (rotate) {
        cube_.get().WriteVoxelFast(kLast, y, z,
                                   utl::Bit<uint8_t>::ReadBit(row, 0u));
      }
    }
  }
  return Error::kNone;
}

template <typename Cube>
Error Transformation<Cube>::ShiftBackward(bool rotate) {
  if (cube_.get().next_frame_ready()) {
    return Error::kWrongState;
  }
  for (uint8_t z{0u}; z < kLedsPerSide; z++) {
    for (uint8_t y{0u}; y < kLedsPerSide; y++) {
      uint8_t const row{cube_.get().GetVoxelsXFast(y, z)};
      cube_.get().SetVoxelsXFast(y, z, utl::Bit<uint8_t>::ShiftUp(row, 1u));
      if (rotate) {
        cube_.get().WriteVoxelFast(0u, y, z,
                                   utl::Bit<uint8_t>::ReadBit(row, kLast));
      }
    }
  }
  return Error::kNone;
}

template <typename Cube>
Error Transformation<Cube>::ShiftUpward(bool rotate) {
  if (cube_.get().next_frame_ready()) {
    return Error::kWrongState;
  }
  for (uint8_t y{0u}; y < kLedsPerSide; y++) {
    uint8_t const top{cube_.get().GetVoxelsXFast(y, kLast)};
    // From the top down, so that each layer is read before it is written.
    for (uint8_t z{kLast}; z > 0u; z--) {
      cube_.get().SetVoxelsXFast(
          y, z, cube_.get().GetVoxelsXFast(y, static_cast<uint8_t>(z - 1u)));
    }
    cube_.get().SetVoxelsXFast(y, 0u, rotate ? top : uint8_t{0u});
  }
  return Error::kNone;
}

template <typename Cube>
Error Transformation<Cube>::ShiftDownward(bool rotate) {
  if (cube_.get().next_frame_ready()) {
    return Error::kWrongState;
  }
  for (uint8_t y{0u}; y < kLedsPerSide; y++) {
    uint8_t const bottom{cube_.get().GetVoxelsXFast(y, 0u)};
    for (uint8_t z{0u}; z < kLast; z++) {
      cube_.get().SetVoxelsXFast(
          y, z, cube_.get().GetVoxelsXFast(y, static_cast<uint8_t>(z + 1u)));
    }
    cube_.get().SetVoxelsXFast(y, kLast, rotate ? bottom : uint8_t{0u});
  }
  return Error::kNone;
}

template <typename Cube>
Error Transformation<Cube>::ShiftLeft(bool rotate) {
  if (cube_.get().next_frame_ready()) {
    return Error::kWrongState;
  }
  for (uint8_t z{0u}; z < kLedsPerSide; z++) {
    uint8_t const left{cube_.get().GetVoxelsXFast(0u, z)};
    for (uint8_t y{0u}; y < kLast; y++) {
      cube_.get().SetVoxelsXFast(
          y, z, cube_.get().GetVoxelsXFast(static_cast<uint8_t>(y + 1u), z));
    }
    cube_.get().SetVoxelsXFast(kLast, z, rotate ? left : uint8_t{0u});
  }
  return Error::kNone;
}

template <typename Cube>
Error Transformation<Cube>::ShiftRight(bool rotate) {
  if (cube_.get().next_frame_ready()) {
    return Error::kWrongState;
  }
  for (uint8_t z{0u}; z < kLedsPerSide; z++) {
    uint8_t const right{cube_.get().GetVoxelsXFast(kLast, z)};
    // From y = 7 down, so that each row is read before it is written.
    for (uint8_t y{kLast}; y > 0u; y--) {
      cube_.get().SetVoxelsXFast(
          y, z, cube_.get().GetVoxelsXFast(static_cast<uint8_t>(y - 1u), z));
    }
    cube_.get().SetVoxelsXFast(0u, z, rotate ? right : uint8_t{0u});
  }
  return Error::kNone;
}

/*!
 * \brief Turns a circle of every plane across `axis` by one voxel.
 *
 * A circle is a ring of voxels around the axis: circle 1 the outermost, the
 * edges of the plane, circle 4 the innermost, of 2 by 2 voxels. The planes
 * across X are those of y and z, across Y of z and x, across Z of x and y, the
 * plane's two axes in that order. It works on the next frame, as drawn so far,
 * and changes only the voxels of the circle.
 *
 * \param[in] axis The axis to turn about.
 * \param[in] direction The direction, looking along the axis from its 0 on.
 * \param[in] circle The circle, 1 to 4.
 * \return Error::kNone; Error::kWrongState while the cube's next_frame_ready(),
 *         as its Update() may then copy into the next frame; else
 *         Error::kOutOfRange if the circle is none of 1 to 4, or the axis or
 *         the direction none its enum names.
 */
template <typename Cube>
Error Transformation<Cube>::ShiftCircle(Axis axis, RotationDirection direction,
                                        uint8_t circle) {
  if (cube_.get().next_frame_ready()) {
    return Error::kWrongState;
  }
  bool const named{internal::IsNamed(axis) && IsNamed(direction)};
  bool const inside{(circle > 0u) && (circle <= kCircles)};
  if (!named || !inside) {
    return Error::kOutOfRange;
  }
  uint8_t const first{static_cast<uint8_t>(circle - 1u)};
  bool const clockwise{direction == RotationDirection::kClockwise};
  for (uint8_t depth{0u}; depth < kLedsPerSide; depth++) {
    TurnCircle(axis, first, clockwise, depth);
  }
  return Error::kNone;
}

// Turns the circle whose voxels start at `first`, of the plane at `depth`
// across `axis`, in place: the state of its first voxel is kept, each voxel
// then takes the state of the one that follows it in the turn, and the last
// the kept one. A step of 1 or of the length less 1 meets every voxel once.
template <typename Cube>
void Transformation<Cube>::TurnCircle(Axis axis, uint8_t first, bool clockwise,
                                      uint8_t depth) {
  uint8_t const length{static_cast<uint8_t>(4u * EdgeLength(first))};
  // Clockwise each voxel takes the state of the next along the circle,
  // counterclockwise that of the one before.
  uint8_t const step{clockwise ? uint8_t{1u}
                               : static_cast<uint8_t>(length - 1u)};
  Point target{ToCube(axis, CircleVoxel(first, 0u), depth)};
  bool const kept{IsLit(target)};
  uint8_t index{0u};
  for (uint8_t moved{1u}; moved < length; moved++) {
    index = static_cast<uint8_t>((index + step) % length);
    Point const source{ToCube(axis, CircleVoxel(first, index), depth)};
    Light(target, IsLit(source));
    target = source;
  }
  Light(target, kept);
}

/*!
 * \brief Turns the cube a quarter about `axis`.
 *
 * Each voxel moves on in the direction ShiftCircle() moves it, by an edge of
 * its circle: a quarter turn of every circle of every plane across `axis`. It
 * works on the next frame, as drawn so far, through a copy of it, 64 bytes of
 * the stack. Two calls turn it by a half.
 *
 * \param[in] axis The axis to turn about.
 * \param[in] direction The direction, looking along the axis from its 0 on.
 * \return Error::kNone; Error::kWrongState while the cube's next_frame_ready(),
 *         as its Update() may then copy into the next frame; else
 *         Error::kOutOfRange if no enumerator names the axis or the direction.
 */
template <typename Cube>
Error Transformation<Cube>::Rotate(Axis axis, RotationDirection direction) {
  if (cube_.get().next_frame_ready()) {
    return Error::kWrongState;
  }
  bool const named{internal::IsNamed(axis) && IsNamed(direction)};
  if (!named) {
    return Error::kOutOfRange;
  }
  FrameCopy const before{Copy()};
  bool const clockwise{direction == RotationDirection::kClockwise};
  // A quarter turn moves every voxel to another, so that each is written once.
  for (uint8_t depth{0u}; depth < kLedsPerSide; depth++) {
    for (uint8_t u{0u}; u < kLedsPerSide; u++) {
      for (uint8_t v{0u}; v < kLedsPerSide; v++) {
        PlaneVoxel const from{u, v};
        Point const source{ToCube(axis, from, depth)};
        Point const target{ToCube(axis, Turned(from, clockwise), depth)};
        Light(target, IsLitIn(before, source));
      }
    }
  }
  return Error::kNone;
}

/*!
 * \brief Mirrors the cube across `axis`: the voxel at 0 along it changes places
 *        with the one at 7, the one at 1 with the one at 6, and so on.
 *
 * It works on the next frame, as drawn so far.
 *
 * \param[in] axis The axis to mirror along.
 * \return Error::kNone; Error::kWrongState while the cube's next_frame_ready(),
 *         as its Update() may then copy into the next frame; else
 *         Error::kOutOfRange if no enumerator names the axis.
 */
template <typename Cube>
Error Transformation<Cube>::Mirror(Axis axis) {
  if (cube_.get().next_frame_ready()) {
    return Error::kWrongState;
  }
  if (!internal::IsNamed(axis)) {
    return Error::kOutOfRange;
  }
  // The planes of the near half change places with those of the far half.
  for (uint8_t depth{0u}; depth < (kLedsPerSide / 2u); depth++) {
    uint8_t const opposite{static_cast<uint8_t>(kLast - depth)};
    for (uint8_t u{0u}; u < kLedsPerSide; u++) {
      for (uint8_t v{0u}; v < kLedsPerSide; v++) {
        Point const near{ToCube(axis, PlaneVoxel{u, v}, depth)};
        Point const far{ToCube(axis, PlaneVoxel{u, v}, opposite)};
        bool const near_lit{IsLit(near)};
        Light(near, IsLit(far));
        Light(far, near_lit);
      }
    }
  }
  return Error::kNone;
}

// The next frame of the cube, as it is drawn so far.
template <typename Cube>
typename Transformation<Cube>::FrameCopy Transformation<Cube>::Copy() {
  FrameCopy copy{};
  for (uint8_t y{0u}; y < kLedsPerSide; y++) {
    for (uint8_t z{0u}; z < kLedsPerSide; z++) {
      copy[y][z] = cube_.get().GetVoxelsXFast(y, z);
    }
  }
  return copy;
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
  uint8_t const first{NextAxis(across)};
  Point point{};
  point[across] = depth;
  point[first] = voxel.u;
  point[NextAxis(first)] = voxel.v;
  return point;
}

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_TRANSFORMATION_H_

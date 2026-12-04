// Copyright 2017 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief The transformations of a frame: its voxels shifted, turned and
 *        mirrored.
 *
 * Each works on the frame it is given, as a sketch draws it in
 * LedCube::Draw():
 *
 * \code{.cpp}
 * ledcube::Discard(cube.Draw([](ledcube::Frame& frame) {
 *   ledcube::ShiftUpward(frame, true);  // the top layer comes in at the bottom
 * }));
 * \endcode
 */

#ifndef LEDCUBE_SRC_LEDCUBE_GRAPHICS_TRANSFORM_H_
#define LEDCUBE_SRC_LEDCUBE_GRAPHICS_TRANSFORM_H_

#include <stdint.h>

#include "ledcube/Error.h"
#include "ledcube/Frame.h"
#include "ledcube/attributes.h"

namespace ledcube {

/*! \brief The direction to turn in, looking along the axis. */
enum class RotationDirection : uint8_t {
  kClockwise,       /*!< Clockwise. */
  kCounterclockwise /*!< Counterclockwise. */
};

/*!
 * \brief Moves every voxel of `frame` one step along x, towards x = 0.
 *
 * \param[in,out] frame The frame to shift.
 * \param[in] rotate True to move the voxels shifted out at x = 0 in at x = 7;
 *                   false to leave x = 7 dark.
 */
void ShiftForward(Frame& frame, bool rotate = false);

/*!
 * \brief Moves every voxel of `frame` one step along x, towards x = 7.
 *
 * \param[in,out] frame The frame to shift.
 * \param[in] rotate True to move the voxels shifted out at x = 7 in at x = 0;
 *                   false to leave x = 0 dark.
 */
void ShiftBackward(Frame& frame, bool rotate = false);

/*!
 * \brief Moves every voxel of `frame` one layer up, towards z = 7.
 *
 * \param[in,out] frame The frame to shift.
 * \param[in] rotate True to move the voxels shifted out at z = 7 in at z = 0;
 *                   false to leave z = 0 dark.
 */
void ShiftUpward(Frame& frame, bool rotate = false);

/*!
 * \brief Moves every voxel of `frame` one layer down, towards z = 0.
 *
 * \param[in,out] frame The frame to shift.
 * \param[in] rotate True to move the voxels shifted out at z = 0 in at z = 7;
 *                   false to leave z = 7 dark.
 */
void ShiftDownward(Frame& frame, bool rotate = false);

/*!
 * \brief Moves every voxel of `frame` one step along y, towards y = 0.
 *
 * \param[in,out] frame The frame to shift.
 * \param[in] rotate True to move the voxels shifted out at y = 0 in at y = 7;
 *                   false to leave y = 7 dark.
 */
void ShiftLeft(Frame& frame, bool rotate = false);

/*!
 * \brief Moves every voxel of `frame` one step along y, towards y = 7.
 *
 * \param[in,out] frame The frame to shift.
 * \param[in] rotate True to move the voxels shifted out at y = 7 in at y = 0;
 *                   false to leave y = 0 dark.
 */
void ShiftRight(Frame& frame, bool rotate = false);

/*!
 * \brief Turns a circle of every plane across `axis` of `frame` by one voxel.
 *
 * A circle is a ring of voxels around the axis: circle 1 the outermost, the
 * edges of the plane, circle 4 the innermost, of 2 by 2 voxels. The planes
 * across X are those of y and z, across Y of z and x, across Z of x and y, the
 * plane's two axes in that order. Only the voxels of the circle change.
 *
 * \param[in,out] frame The frame to turn the circle of.
 * \param[in] axis The axis to turn about.
 * \param[in] direction The direction, looking along the axis from its 0 on.
 * \param[in] circle The circle, 1 to 4.
 * \return Error::kNone, or Error::kOutOfRange if the circle is none of 1 to 4,
 *         or no enumerator names the axis or the direction.
 */
LEDCUBE_NODISCARD Error ShiftCircle(Frame& frame, Axis axis,
                                    RotationDirection direction,
                                    uint8_t circle);

/*!
 * \brief Turns `frame` a quarter about `axis`.
 *
 * Each voxel moves on in the direction ShiftCircle() moves it, by an edge of
 * its circle: a quarter turn of every circle of every plane across `axis`. It
 * reads a copy of the frame, 64 bytes of the stack. Two calls turn it by a
 * half.
 *
 * \param[in,out] frame The frame to turn.
 * \param[in] axis The axis to turn about.
 * \param[in] direction The direction, looking along the axis from its 0 on.
 * \return Error::kNone, or Error::kOutOfRange if no enumerator names the axis
 *         or the direction.
 */
LEDCUBE_NODISCARD Error Rotate(Frame& frame, Axis axis,
                               RotationDirection direction);

/*!
 * \brief Mirrors `frame` across `axis`: the voxel at 0 along it changes places
 *        with the one at 7, the one at 1 with the one at 6, and so on.
 *
 * \param[in,out] frame The frame to mirror.
 * \param[in] axis The axis to mirror along.
 * \return Error::kNone, or Error::kOutOfRange if no enumerator names the axis.
 */
LEDCUBE_NODISCARD Error Mirror(Frame& frame, Axis axis);

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_GRAPHICS_TRANSFORM_H_

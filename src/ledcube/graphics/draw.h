// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Shapes drawn on a frame: DrawBox(), DrawSphere(), DrawLine() and
 *        DrawCircle().
 *
 * Each lights the voxels of its shape on the frame it is given, as a sketch
 * draws it in LedCube::Draw(), and leaves every other voxel as it was:
 *
 * \code{.cpp}
 * ledcube::Discard(cube.Draw([](ledcube::Frame& frame) {
 *   frame.ClearVoxels();
 *   ledcube::Discard(ledcube::DrawBox(frame, ledcube::Voxel{0, 0, 0},
 *                                     ledcube::Voxel{7, 7, 7},
 *                                     ledcube::BoxStyle::kEdges));
 * }));
 * \endcode
 */

#ifndef LEDCUBE_SRC_LEDCUBE_GRAPHICS_DRAW_H_
#define LEDCUBE_SRC_LEDCUBE_GRAPHICS_DRAW_H_

#include <stdint.h>

#include "ledcube/Error.h"
#include "ledcube/Frame.h"
#include "ledcube/attributes.h"

namespace ledcube {

/*! \brief Which voxels of a box DrawBox() lights. */
enum class BoxStyle : uint8_t {
  kFilled, /*!< Every voxel of the box. */
  kWalls,  /*!< Its six faces, hollow inside. */
  kEdges   /*!< Its twelve edges alone: a wireframe. */
};

/*!
 * \brief Lights the voxels of the box between two opposite corners.
 *
 * The corners may come in either order. A box one voxel thick is a
 * rectangle: with BoxStyle::kWalls filled, with BoxStyle::kEdges its outline.
 * It lights each row along x at once, at most 64 of them.
 *
 * \param[in,out] frame The frame to draw on.
 * \param[in] corner A corner of the box.
 * \param[in] opposite The corner opposite it, which may be the same.
 * \param[in] style Which voxels of the box to light.
 * \return Error::kNone, or Error::kOutOfRange without lighting any if a corner
 *         lies beyond the cube, or no enumerator names `style`.
 */
LEDCUBE_NODISCARD Error DrawBox(Frame& frame, Voxel corner, Voxel opposite,
                                BoxStyle style);

/*! \brief Which voxels of a sphere DrawSphere() lights. */
enum class SphereStyle : uint8_t {
  kFilled, /*!< Every voxel within the radius. */
  kShell   /*!< Those within the radius, not within one voxel less: hollow. */
};

/*!
 * \brief Lights the voxels of the sphere about the center of the cube.
 *
 * The radius is in half voxels, as the center lies between two voxels on
 * each axis: a voxel is within it if its SquaredDistanceToCenter() is at most
 * `radius * radius`. So 1 lights nothing, 2 the eight voxels about the
 * center, and 13 or more fill the whole cube; what lies beyond the cube is
 * left out. A shell that large lies partly beyond it: at 13 the cube shows
 * its corners and the edges near them, at 14 the eight corners alone, and
 * from 15 on nothing. It lights each row along x at once, 64 of them.
 *
 * \param[in,out] frame The frame to draw on.
 * \param[in] radius The radius, in half voxels.
 * \param[in] style Which voxels of the sphere to light.
 * \return Error::kNone, or Error::kOutOfRange without lighting any if no
 *         enumerator names `style`.
 */
LEDCUBE_NODISCARD Error DrawSphere(Frame& frame, uint8_t radius,
                                   SphereStyle style);

/*!
 * \brief Lights the voxels of the straight line between two voxels.
 *
 * By Bresenham's steps: the axis along which the ends lie farthest apart
 * steps one voxel each time, the others where they come nearer to the true
 * line, so that the line has as many voxels as that distance and one more,
 * at most 8, each touching the one before at a face, an edge or a corner. The
 * ends may come in either order and light the same voxels.
 *
 * \param[in,out] frame The frame to draw on.
 * \param[in] from An end of the line.
 * \param[in] to The other end, which may be the same.
 * \return Error::kNone, or Error::kOutOfRange without lighting any if an end
 *         lies beyond the cube.
 */
LEDCUBE_NODISCARD Error DrawLine(Frame& frame, Voxel from, Voxel to);

/*! \brief Which voxels of a circle DrawCircle() lights. */
enum class CircleStyle : uint8_t {
  kFilled, /*!< Every voxel within the radius: a disc. */
  kRing    /*!< Those within the radius, not within one voxel less. */
};

/*!
 * \brief Lights the voxels of the circle in `plane` about the cube's central
 *        axis across it.
 *
 * The radius is in half voxels, as for DrawSphere(): a voxel of the plane is
 * within it if its squared distances to the center along the plane's two
 * axes add up to at most `radius * radius`. So 1 lights nothing, 2 the four
 * voxels about the center, and 10 or more fill the whole plane. A ring that
 * large lies partly beyond the plane: at 10 it shows the plane's corners and
 * the voxels next to them, at 11 the four corners alone, and from 12 on
 * nothing. It tests each of the plane's 64 voxels and lights those within.
 *
 * Not the circles that ShiftCircle() turns, which are the square rings of a
 * plane.
 *
 * \code{.cpp}
 * // A ring in the bottom layer.
 * ledcube::Discard(ledcube::DrawCircle(frame,
 *                                      ledcube::Plane{ledcube::Axis::kZ, 0},
 *                                      7, ledcube::CircleStyle::kRing));
 * \endcode
 *
 * \param[in,out] frame The frame to draw on.
 * \param[in] plane The plane the circle lies in.
 * \param[in] radius The radius, in half voxels.
 * \param[in] style Which voxels of the circle to light.
 * \return Error::kNone, or Error::kOutOfRange without lighting any if no
 *         enumerator names the plane's axis or `style`, or the plane lies
 *         beyond the cube.
 */
LEDCUBE_NODISCARD Error DrawCircle(Frame& frame, Plane plane, uint8_t radius,
                                   CircleStyle style);

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_GRAPHICS_DRAW_H_

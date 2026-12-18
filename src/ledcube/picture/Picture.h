// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Picture, the 512 voxels of the cube at a level each.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_PICTURE_PICTURE_H_
#define LEDCUBE_SRC_LEDCUBE_PICTURE_PICTURE_H_

#include <Utl.h>
#include <stdint.h>
#include <utl/array.h>
#include <utl/result.h>
#include <utl/status.h>

#include "ledcube/Frame.h"
#include "ledcube/picture/Pen.h"    // IWYU pragma: export
#include "ledcube/picture/level.h"  // IWYU pragma: export

namespace ledcube {

/*!
 * \brief The 512 voxels of the cube at a level each, from 0 for dark to
 *        kMaxLevel.
 *
 * kBitPlanes frames, one per bit of a level's code, 256 bytes. A Pen sets a
 * voxel at its level; what is drawn in one bit, a shape of `draw.h`, an effect
 * or a text, Draw() lays on the picture at the pen's level:
 *
 * \code{.cpp}
 * ledcube::Picture picture{};
 * ledcube::Pen const ember{2u};
 * picture.SetVoxel(3u, 4u, 0u, ember);
 * picture.Draw(ledcube::Pen{ledcube::kMaxLevel}, [](ledcube::Frame& frame) {
 *   frame.SetVoxelsX(0u, 7u, 0xFFu);  // a row at the top, at the full
 * });
 * \endcode
 *
 * A function that takes coordinates does not check them, for a loop whose
 * bounds keep it within the cube; its twin ending in `At` does.
 */
class Picture {
 public:
  /*!
   * \brief Sets the voxel at `x`, `y` and `z` to the level of `pen`.
   *
   * \param[in] x X-axis coordinate.
   * \param[in] y Y-axis coordinate.
   * \param[in] z Z-axis coordinate.
   * \param[in] pen The level.
   * \return Ok, or Error::kOutOfRange if a coordinate lies beyond the cube, the
   *         picture left as it was.
   */
  utl::Status SetVoxelAt(uint8_t x, uint8_t y, uint8_t z, Pen pen);
  /*!
   * \brief Sets the voxel at `x`, `y` and `z` to the level of `pen`, without a
   *        check.
   *
   * \param[in] x X-axis coordinate.
   * \param[in] y Y-axis coordinate.
   * \param[in] z Z-axis coordinate.
   * \param[in] pen The level.
   * \pre Each coordinate is below kLedsPerSide; beyond, it writes past the
   *      picture.
   */
  void SetVoxel(uint8_t x, uint8_t y, uint8_t z, Pen pen);

  /*!
   * \brief Returns the level of the voxel at `x`, `y` and `z`.
   *
   * \param[in] x X-axis coordinate.
   * \param[in] y Y-axis coordinate.
   * \param[in] z Z-axis coordinate.
   * \return The level, 0 to kMaxLevel, or Error::kOutOfRange if a coordinate
   *         lies beyond the cube.
   */
  utl::Result<uint8_t> GetVoxelAt(uint8_t x, uint8_t y, uint8_t z) const;
  /*!
   * \brief Returns the level of the voxel at `x`, `y` and `z`, without a check.
   *
   * \param[in] x X-axis coordinate.
   * \param[in] y Y-axis coordinate.
   * \param[in] z Z-axis coordinate.
   * \return The level, 0 to kMaxLevel.
   * \pre As SetVoxel(); beyond, it reads past the picture.
   */
  uint8_t GetVoxel(uint8_t x, uint8_t y, uint8_t z) const;

  /*!
   * \brief Sets every voxel `drawing` lights on an empty frame to the level of
   *        `pen`, and leaves the others as they are.
   *
   * The frame lies on the stack while `drawing` runs, 64 bytes. A pen of level
   * 0 darkens what is drawn.
   *
   * \tparam Drawing A function, or a lambda, that takes a `Frame&`.
   * \param[in] pen The level.
   * \param[in] drawing What draws on the frame; called once.
   */
  template <typename Drawing>
  void Draw(Pen pen, Drawing const& drawing) {
    Frame drawn{};
    drawing(drawn);
    Lay(drawn, pen);
  }

  /*! \brief Darkens every voxel. */
  void ClearVoxels();

  /*!
   * \brief Returns bit plane `bit`: the voxels whose code has bit `bit` set.
   *
   * \param[in] bit The bit, 0 to kBitPlanes - 1; plane 0 lights a voxel for the
   *                least time.
   * \pre `bit` is below kBitPlanes; beyond, it reads past the picture.
   */
  Frame const& GetBitPlane(uint8_t bit) const& { return planes_[bit]; }
  Frame const& GetBitPlane(uint8_t bit) const&& = delete;

 private:
  void Lay(Frame const& drawn, Pen pen);
  void LayRow(Frame const& drawn_frame, uint8_t y, uint8_t z, Pen pen);

  utl::array<Frame, kBitPlanes> planes_{};
};

/*! \cond */
namespace internal {

// Reads the voxels of `picture` lit at any level into `lit`.
void ReadLitVoxels(Picture const& picture, Frame& lit);

/*
 * Draws a drawing of one bit on `picture`: it is given the voxels lit at any
 * level, and what it leaves lit is laid at the full level, the rest dark. Two
 * frames on the stack, 128 bytes, while it runs.
 */
template <typename Drawing>
void DrawOneBit(Picture& picture, Drawing const& drawing) {
  Frame lit{};
  ReadLitVoxels(picture, lit);
  drawing(lit);
  picture.ClearVoxels();
  picture.Draw(Pen{kMaxLevel}, [&lit](Frame& drawn) { drawn = lit; });
}

}  // namespace internal
/*! \endcond */
}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_PICTURE_PICTURE_H_

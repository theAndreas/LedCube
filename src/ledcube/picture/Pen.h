// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Pen, a level a Picture is drawn at.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_PICTURE_PEN_H_
#define LEDCUBE_SRC_LEDCUBE_PICTURE_PEN_H_

#include <stdint.h>

namespace ledcube {

/*!
 * \brief A level a Picture is drawn at, from 0 for dark to kMaxLevel.
 *
 * Made once and drawn with many times, as Picture::SetVoxel() and
 * Picture::Draw() take it, so that the level is turned into the bits of the
 * planes once:
 *
 * \code{.cpp}
 * ledcube::Pen const glow{3u};
 * picture.SetVoxel(3u, 4u, 0u, glow);
 * \endcode
 */
class Pen {
 public:
  /*!
   * \brief Makes a pen of `level`.
   *
   * \param[in] level The level, 0 to kMaxLevel; one above draws at kMaxLevel,
   *                  so that a sketch that brightens a voxel step by step stops
   *                  at the full.
   */
  explicit Pen(uint8_t level);

  /*!
   * \brief Returns the code of its level: bit n lit in bit plane n.
   */
  uint8_t code() const { return code_; }

 private:
  uint8_t code_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_PICTURE_PEN_H_

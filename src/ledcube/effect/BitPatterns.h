// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief BitPatterns, patterns of bit operations on the coordinates of a voxel
 *        and the time, one after another.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_BITPATTERNS_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_BITPATTERNS_H_

#include <Utl.h>
#include <stdint.h>
#include <utl/bit.h>
#include <utl/limits.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of BitPatterns: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct BitPatternsSettings {
  static constexpr uint16_t kMillisecondsPerStep{50u};
  // The steps each pattern is shown.
  static constexpr uint8_t kStepsPerPattern{64u};
  static_assert(kStepsPerPattern > 0u, "a step each pattern");
  /*
   * The bit of x ^ y ^ z plus the time that lights a band, 4 voxels wide; the
   * sum is at most 7 plus the last step, so a higher bit is never set.
   */
  static constexpr uint8_t kBandBit{2u};
  static constexpr uint16_t kMostBand{kLastCoordinate + kStepsPerPattern - 1u};
  static_assert((kBandBit < utl::numeric_limits<uint8_t>::digits) &&
                    (utl::Bit<uint16_t>::ToMask(kBandBit) <= kMostBand),
                "a bit that the pattern sets");
  /*
   * The squares of the checkerboard are 1, 2 and 4 voxels wide, each for 8
   * steps: bit k of x ^ y ^ z, at most 7, so k below 3.
   */
  static constexpr uint8_t kSquareSizes{3u};
  static_assert(kSquareSizes > 0u, "a size of square at least");
  static_assert((kSquareSizes <= utl::numeric_limits<uint8_t>::digits) &&
                    (utl::Bit<uint8_t>::ToMask(kSquareSizes - 1u) <=
                     kLastCoordinate),
                "squares of a bit that x ^ y ^ z sets");
  static constexpr uint8_t kStepsPerSquareSize{8u};
  static_assert(kStepsPerSquareSize > 0u, "a step each size");
  // A plane across the diagonal lights each sum that is a multiple of 4.
  static constexpr uint8_t kPlaneSpacing{4u};
  static_assert(kPlaneSpacing > 0u, "planes a sum apart at least");
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief Four patterns in turn, each lighting a voxel where an expression of
 *        bit operations on its x, y and z and the steps of the pattern holds.
 *
 * Bands of x ^ y ^ z that move along the diagonal, a Sierpinski tetrahedron
 * that rises through the cube, a checkerboard whose squares are 1, 2 and 4
 * voxels wide in turn, and planes across the diagonal that move toward
 * 0, 0, 0. Each pattern for 64 steps, 3.2 s; done and dark after the last,
 * 12.8 s. An animation for a Player. 4 bytes of RAM.
 */
class BitPatterns {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 50 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit BitPatterns(uint16_t milliseconds_per_step =
                           internal::BitPatternsSettings::kMillisecondsPerStep);

  /*!
   * \brief Moves the pattern on by a step, or on to the next pattern after its
   *        last.
   */
  void Step();

  /*!
   * \brief Draws the pattern on `frame`, whose every voxel it writes.
   *
   * \param[in,out] frame The frame to draw on.
   */
  void Draw(Frame& frame) const;

  /*! \brief Returns whether it has shown the last pattern. */
  bool IsDone() const { return pattern_ == kPatterns; }

  /*! \brief Returns the time of a step, as it was made with. */
  uint16_t GetMillisecondsPerStep() const { return milliseconds_per_step_; }

 private:
  static constexpr uint8_t kPatterns{4u};

  // The pattern it shows, kPatterns once done.
  uint8_t pattern_{0u};
  // The steps made in the pattern.
  uint8_t time_{0u};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_BITPATTERNS_H_

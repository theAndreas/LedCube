// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief MorphingSolids, four solids that flow into one another.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_MORPHINGSOLIDS_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_MORPHINGSOLIDS_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of MorphingSolids: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct MorphingSolidsSettings {
  static constexpr uint16_t kMillisecondsPerStep{50u};
  // The steps a solid takes to become the next one, and those it stays.
  static constexpr uint8_t kMorphSteps{24u};
  static_assert(kMorphSteps > 0u, "a solid that becomes the next one");
  static constexpr uint8_t kStaySteps{20u};
};

// The solids, in the order they follow one another.
enum class Solid : uint8_t { kSphere, kCube, kOctahedron, kRing };
constexpr uint8_t kSolids{4u};

/*
 * Draws the hull of a solid on `frame`, whose voxels it writes all: `solid`
 * where `morphed` is 0, and the further on the way to the one after it, the
 * more of kMorphSteps it is.
 */
void DrawMorphed(Frame& frame, Solid solid, uint8_t morphed);

}  // namespace internal
/*! \endcond */

/*!
 * \brief A sphere, a cube, an octahedron and a ring that flow into one another.
 *
 * Each is hollow. It stays for a second and then becomes the next one within
 * 1.2 s: each voxel has a distance to the hull of either solid, and what lies
 * between the two is lit where the mean of these distances, weighted by the
 * time, is near 0. All four take 8.8 s, a step each 50 ms, on and on. An
 * animation for a Player. 4 bytes of RAM.
 */
class MorphingSolids {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 50 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit MorphingSolids(
      uint16_t milliseconds_per_step =
          internal::MorphingSolidsSettings::kMillisecondsPerStep);

  /*!
   * \brief Moves the change from a solid to the next on by a step.
   */
  void Step();

  /*!
   * \brief Draws the effect on `frame`, whose voxels it darkens first.
   *
   * \param[in,out] frame The frame to draw on.
   */
  void Draw(Frame& frame) const;

  /*! \brief Returns false: it runs on and on. */
  static constexpr bool IsDone() { return false; }

  /*! \brief Returns the time of a step, as it was made with. */
  uint16_t GetMillisecondsPerStep() const { return milliseconds_per_step_; }

 private:
  internal::Solid solid_{internal::Solid::kSphere};
  // The steps since the solid was reached.
  uint8_t step_{0u};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_MORPHINGSOLIDS_H_

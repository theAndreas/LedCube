// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief ForestFire, a forest that grows, burns down and grows again.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_FORESTFIRE_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_FORESTFIRE_H_

#include <Utl.h>
#include <stdint.h>
#include <utl/array.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of ForestFire: a value is changed here, and the class's
 * block and docs/effects.md with it. A static_assert checks the bound of each
 * value that has one, beside it, or in the source file where the bound needs
 * the constants of that file.
 */
struct ForestFireSettings {
  static constexpr uint16_t kMillisecondsPerStep{60u};
  // In a step a tree comes up on bare ground with a chance of one in so many,
  // and one that stands grows a layer.
  static constexpr uint8_t kComesUpOneIn{80u};
  static constexpr uint8_t kGrowsOneIn{40u};
  static_assert(kComesUpOneIn > 0u, "a tree that comes up");
  static_assert(kGrowsOneIn > 0u, "a tree that grows");
  // The layers of a tree grown up.
  static constexpr uint8_t kTallestTree{4u};
  static_assert(kTallestTree > 0u, "a tree that is seen");
  static_assert(kTallestTree <= kLedsPerSide, "a tree within the cube");
  // The layers of the lowest flames, and how many heights they flicker between.
  static constexpr uint8_t kLowestFlames{2u};
  static constexpr uint8_t kFlameHeights{4u};
  static_assert(kFlameHeights > 0u, "flames of a height");
  static_assert((kLowestFlames + kFlameHeights - 1u) <= kLedsPerSide,
                "flames within the cube");
  // The steps a tree burns, and the chance, one in so many, that in a step it
  // sets the one beside it on fire.
  static constexpr uint8_t kBurningSteps{10u};
  static constexpr uint8_t kSpreadsOneIn{4u};
  static_assert(kBurningSteps > 0u, "a tree that burns");
  static_assert(kSpreadsOneIn > 0u, "a fire that spreads");
  // The trees, of 64 cells, from which on lightning strikes, and the steps its
  // bolt is lit.
  static constexpr uint8_t kDenseForest{50u};
  static constexpr uint8_t kBoltSteps{3u};
  static_assert(kDenseForest > 0u, "a tree to strike");
  static_assert(kDenseForest < (kLedsPerSide * kLedsPerSide),
                "a forest that comes to be dense");
};

constexpr uint8_t kTallestTree{ForestFireSettings::kTallestTree};
constexpr uint8_t kSetOnFire{kTallestTree + ForestFireSettings::kBurningSteps};

/*
 * What stands in each column, by y and then by x: 0 bare ground, up to
 * kTallestTree a tree by its layers, and beyond one that burns, by the steps it
 * still does.
 */
using Forest = utl::array<utl::array<uint8_t, kLedsPerSide>, kLedsPerSide>;

constexpr bool IsBurning(uint8_t cell) { return cell > kTallestTree; }

// Lets each tree of `forest` grow, catch fire or burn on by a step.
void LiveOn(Forest& forest);

}  // namespace internal
/*! \endcond */

/*!
 * \brief A forest that grows until lightning sets it on fire, burns down and
 *        grows again.
 *
 * Trees of up to four layers come up on the ground by chance. Once 50 of the 64
 * columns have one, lightning strikes a tree; the fire goes over to the trees
 * beside it and eats its way through the forest, until it finds none. The
 * flames flicker. A step each 60 ms. Its chance is from the generator that
 * SeedEffects() seeds. An animation for a Player. 70 bytes of RAM, a byte a
 * column, and 64 of the stack while it steps.
 */
class ForestFire {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 60 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit ForestFire(uint16_t milliseconds_per_step =
                          internal::ForestFireSettings::kMillisecondsPerStep);

  /*!
   * \brief Lets the forest grow or burn on by a step, and lightning strike once
   *        it is dense.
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
  // Lets lightning strike a tree of chance, of the `trees` that stand.
  void Strike(uint8_t trees);

  internal::Forest forest_{};
  // The column struck last, and the steps its bolt is still lit.
  Voxel struck_{};
  uint8_t bolt_{0u};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_FORESTFIRE_H_

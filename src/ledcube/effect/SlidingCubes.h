// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief SlidingCubes, small cubes on a grid that slide until they meet a wall
 *        or another.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_SLIDINGCUBES_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_SLIDINGCUBES_H_

#include <Utl.h>
#include <stdint.h>
#include <utl/bitset.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The grid of 4 x 4 x 4 cells of 2 x 2 x 2 voxels the cubes lie on, a bit a
 * cell, set where a cube lies: cell x + 4 * y + 16 * z, x, y and z 0 to 3.
 */
constexpr uint8_t kGridCells{(kLedsPerSide / 2u) * (kLedsPerSide / 2u) *
                             (kLedsPerSide / 2u)};
using CubeGrid = utl::bitset<kGridCells>;

/*
 * The configuration of SlidingCubes: a value is changed here, and the class's
 * block and the README with it. A static_assert checks the bound of each value
 * that has one, beside it, or in the source file where the bound needs the
 * constants of that file.
 */
struct SlidingCubesSettings {
  static constexpr uint16_t kMillisecondsPerStep{40u};
  // The cubes on the grid.
  static constexpr uint8_t kCubes{24u};
  static_assert((kCubes > 0u) && (kCubes < kGridCells),
                "a cube to slide, and a free cell to slide to");
  // The slides until done.
  static constexpr uint8_t kSlides{200u};
};

// The way a cube slides.
enum class Slide : uint8_t {
  kPlusX,
  kMinusX,
  kPlusY,
  kMinusY,
  kPlusZ,
  kMinusZ
};

// The cell beside another a way, and whether it lies within the grid and is
// free.
struct CellBeside {
  bool free;
  uint8_t cell;
};

CellBeside BesideOf(CubeGrid const& grid, uint8_t cell, Slide way);

// A grid with `cubes` cubes, 64 at most, on cells of chance; its chance from
// the generator SeedEffects() seeds.
CubeGrid GridOfChance(uint8_t cubes);

/*
 * A cube sliding: the cell it lies on in the grid, the way it slides, the
 * voxels it has moved on from that cell, 0 or 1, and whether it has come to
 * rest.
 */
struct Sliding {
  uint8_t cell;
  Slide way;
  uint8_t voxels;
  bool resting;
};

/*
 * A slide of chance on `grid`, of a cube and a way it can slide, each such
 * pair as likely; there is one, as `grid` holds a cube and a free cell, and
 * the grid is connected.
 */
Sliding SlideOfChance(CubeGrid const& grid);

/*
 * `sliding` a voxel on: half into the next cell, or into it whole, where the
 * cube moves to that cell in `grid`; it rests there where the cell after is
 * not free.
 */
Sliding SlidOn(Sliding sliding, CubeGrid& grid);

}  // namespace internal
/*! \endcond */

/*!
 * \brief Sliding cubes: 24 small cubes on a grid, of which one at a time slides
 *        until it meets a wall or another cube.
 *
 * The cube is a grid of 4 x 4 x 4 cells of 2 x 2 x 2 voxels, 24 of them
 * taken by cubes on cells of chance. A cube of chance slides a way of chance
 * along x, y or z in which it can, a voxel each 40 ms, until the next cell
 * is a wall or another cube; then the next starts at once. Done at rest
 * after 200 slides, by chance after some 25 to 33 s, mostly 27 to 30 s. A
 * slide is drawn among all pairs of a cube and a way it can slide, so that a
 * cube with more room slides more often. It draws its chance from the generator
 * that SeedEffects() seeds. An animation for a Player. 16 bytes of RAM.
 */
class SlidingCubes {
 public:
  /*! \brief Makes the effect, which steps each 40 ms. */
  SlidingCubes() = default;

  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit SlidingCubes(uint16_t milliseconds_per_step);

  /*!
   * \brief Moves the sliding cube a voxel on, and starts the next slide once it
   *        rests; at the first step, lays the cubes on their cells first, so
   *        that an effect that holds them is made when compiling (M-5).
   */
  void Step();

  /*!
   * \brief Draws the cubes on `frame`, which it darkens first.
   *
   * \param[in,out] frame The frame to draw on.
   */
  void Draw(Frame& frame) const;

  /*! \brief Returns whether 200 slides are done. */
  bool IsDone() const;

  /*! \brief Returns the time of a step, as it was made with. */
  uint16_t GetMillisecondsPerStep() const { return milliseconds_per_step_; }

 private:
  internal::CubeGrid grid_;
  internal::Sliding sliding_{0u, internal::Slide::kPlusX, 0u, false};
  // The slides done.
  uint8_t slides_{0u};
  // Whether the first step has laid the cubes on their cells.
  bool started_{false};
  uint16_t milliseconds_per_step_{
      internal::SlidingCubesSettings::kMillisecondsPerStep};
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_SLIDINGCUBES_H_

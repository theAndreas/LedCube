// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Maze, a maze that grows and is searched for the way through.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_MAZE_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_MAZE_H_

#include <stdint.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of Maze: a value is changed here, and the class's block and
 * docs/effects.md with it. A static_assert checks the bound of each value that
 * has one, beside it, or in the source file where the bound needs the constants
 * of that file.
 */
struct MazeSettings {
  static constexpr uint16_t kMillisecondsPerStep{50u};
  // The steps it rests once the way is found, before it is done.
  static constexpr uint8_t kRestSteps{40u};
  static_assert(kRestSteps > 0u, "a rest, which the steps are counted of");
};

// How far the next cell lies from the one at a wall.
constexpr uint8_t kInnerCell{2u};

// Whether a crossing or an end of the maze lies at `coordinate` along an axis:
// at 0, 2, 5 and 7, so that the maze is the same from each side of the cube.
constexpr bool IsCellAt(uint8_t coordinate) {
  return (coordinate == 0u) || (coordinate == kInnerCell) ||
         (coordinate == (kLastCoordinate - kInnerCell)) ||
         (coordinate == kLastCoordinate);
}

// Whether `voxel` is one of the 64 cells of the maze, which its ways join.
constexpr bool IsCell(Voxel voxel) {
  return IsCellAt(voxel.x) && IsCellAt(voxel.y) && IsCellAt(voxel.z);
}

// The next cell from the cell `from` on `way`, of NextOn(), or a voxel beyond
// the cube where none is.
Voxel NextCellOn(uint8_t way, Voxel from);

// The end of a way that grows: where it is, and the way it goes, of NextOn(),
// or kWays where it can go none.
struct MazeEnd {
  Voxel voxel;
  uint8_t way;
};

// The end at a cell of `maze`, of chance, from which a way can grow to a cell
// that is dark still; with the way kWays where the maze is whole.
MazeEnd BranchOf(Frame const& maze);

}  // namespace internal
/*! \endcond */

/*!
 * \brief A maze that grows through the cube and is then searched for the way
 *        from one corner to the opposite one.
 *
 * From the corner at 0, 0, 0 a way grows by chance, a voxel a step of 50 ms,
 * and where it can go no further another branches off, until each of 64 cells
 * is reached by one way alone. Then a searcher, seen as a gap that runs, sets
 * out from the same corner for the one at 7, 7, 7: at each crossing it takes a
 * way it has not tried, and where one ends it turns around, and what it has
 * searched in vain goes out behind it. Once it is there, the way through alone
 * stays lit, for 2 s, and the effect is done, after some 10 to 25 s, as chance
 * has it. Its chance is from the generator that SeedEffects() seeds. An
 * animation for a Player. 136 bytes of RAM.
 */
class Maze {
 public:
  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step, its own 50 ms where
   *                                  left out; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit Maze(uint16_t milliseconds_per_step =
                    internal::MazeSettings::kMillisecondsPerStep);

  /*!
   * \brief Grows the maze by a voxel, or moves the searcher on by one. Once
   *        done, changes nothing.
   */
  void Step();

  /*!
   * \brief Draws the maze on `frame`, which it darkens first.
   *
   * \param[in,out] frame The frame to draw on.
   */
  void Draw(Frame& frame) const;

  /*! \brief Returns whether the way is found and has been shown. */
  bool IsDone() const { return rested_ == internal::MazeSettings::kRestSteps; }

  /*! \brief Returns the time of a step, as it was made with. */
  uint16_t GetMillisecondsPerStep() const { return milliseconds_per_step_; }

 private:
  // What it does: its ways grow, the searcher runs, or the way through rests.
  enum class Phase : uint8_t { kGrowing, kSearching, kResting };

  // Grows the way by a voxel, from another cell where it has come to an end.
  void Grow();
  // Moves the searcher a voxel on, or back from where it can go on no more.
  void Search();
  // Lets all but the way through go out.
  void ShowTheWay();

  Frame maze_{};
  // The voxels of the maze the searcher has been to.
  Frame searched_{};
  // The end of the way that grows, and then the searcher.
  internal::MazeEnd end_{Voxel{0u, 0u, 0u}, 0u};
  Phase phase_{Phase::kGrowing};
  // The steps since the way was found.
  uint8_t rested_{0u};
  uint16_t milliseconds_per_step_;
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_MAZE_H_

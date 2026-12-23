// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief SettlingSnow, flakes that drift down in the wind and pile up until the
 *        cube is full, then melt away.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_SETTLINGSNOW_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_SETTLINGSNOW_H_

#include <Utl.h>
#include <stdint.h>
#include <utl/array.h>
#include <utl/limits.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The snow that lies in the cube: the height of each of the 64 columns, 0 to
 * 8 layers, as the flakes land on what lies there and nothing overhangs. A
 * column is x + 8 * y; two columns a byte, 32 bytes.
 */
class SnowPile {
 public:
  // The layers of snow in `column`, 0 to 8.
  uint8_t HeightOf(uint8_t column) const;

  // Lays a flake on `column`, which stays at 8 once full.
  void Heap(uint8_t column);

  // Lets each column sink a layer, as the bottom layer melts.
  void Sink();

  bool IsFull() const;
  bool IsEmpty() const;

 private:
  static constexpr uint8_t kBytes{(kLedsPerSide * kLedsPerSide) / 2u};

  utl::array<uint8_t, kBytes> heights_{};
};

/*
 * A flake: its column, as SnowPile counts them, and its height: 0 to 7 in the
 * cube, 8 just above it, and up to 11 waiting above it.
 */
struct Flake {
  uint8_t column;
  uint8_t height;
};

// The direction the wind blows a flake aside.
enum class Wind : uint8_t { kPlusX, kMinusX, kPlusY, kMinusY };

// A flake that comes anew above a column of chance, waiting 0 to 3 steps
// before it comes in; its chance from the generator SeedEffects() seeds.
Flake Anew();

/*
 * `flake` a step later on `pile`. One waiting above the cube comes a step
 * nearer. One in the cube or just above it falls a layer where the voxel
 * below it is free, a voxel aside with `wind` where it `drifts` and the voxel
 * aside and below is free and within the cube too; where the voxel below is
 * snow or it is on the bottom, it lands, which `pile` takes, and comes anew.
 * One just above a full column comes above another of chance.
 */
Flake Fallen(Flake flake, Wind wind, bool drifts, SnowPile& pile);

// `wind` a step later: turned to a direction of chance, with a chance of 1 in
// 32, which may be the one it had.
Wind Turned(Wind wind);

/*
 * The configuration of SettlingSnow: a value is changed here, and the class's
 * block and the README with it. A static_assert checks the bound of each value
 * that has one, beside it, or in the source file where the bound needs the
 * constants of that file.
 */
struct SettlingSnowSettings {
  static constexpr uint16_t kMillisecondsPerStep{80u};
  // The flakes, each marked in a mask of 16 bits once it has fallen in a step.
  static constexpr uint8_t kSnowFlakes{16u};
  static_assert(kSnowFlakes <= utl::numeric_limits<uint16_t>::digits,
                "a bit of the mask for each flake");
  // The steps a flake that comes anew waits above the cube, 0 to 3.
  static constexpr uint32_t kWaits{4u};
  static_assert(kWaits > 0u, "a flake that comes in, from just above the cube");
  static_assert((kLedsPerSide + kWaits - 1u) <
                    utl::numeric_limits<uint8_t>::Max(),
                "a highest flake below the end of the byte that counts to it");
  /*
   * A wind turns to a direction of chance with a chance of 1 in 32 a step, one
   * time in four to the one it had, so that it blows some 43 steps, 3.4 s, one
   * way; it drifts a flake at half of its steps.
   */
  static constexpr uint32_t kTurnsOneIn{32u};
  static constexpr uint32_t kDriftsOneIn{2u};
  // The snow sinks a layer each 4 steps once the cube is full, 320 ms.
  static constexpr uint8_t kStepsPerLayerSunk{4u};
  static_assert((kStepsPerLayerSunk > 0u) &&
                    ((kStepsPerLayerSunk * kLedsPerSide) <=
                     utl::numeric_limits<uint8_t>::Max()),
                "the steps of the melt within the byte that counts them");
};

using SnowFlakes =
    utl::array<Flake, internal::SettlingSnowSettings::kSnowFlakes>;

/*
 * Lets each of `flakes` fall by Fallen() on `pile`, all with the one `wind`,
 * each drifting with a chance of a half. The lowest fall first, so that a
 * flake that lands has done so before the one above it moves, which then
 * lands on it rather than falling into the snow.
 */
void LetFall(SnowFlakes& flakes, Wind wind, SnowPile& pile);

}  // namespace internal
/*! \endcond */

/*!
 * \brief Snow that settles: flakes drift down in the wind and pile up on what
 *        lies below them until the cube is full; then the snow sinks away.
 *
 * Sixteen flakes fall a layer a step of 80 ms, each coming in above a column
 * of chance; a wind blows along an axis, turning to a direction of chance
 * now and then, and drifts each flake a voxel aside at half of its steps,
 * unless a wall or the snow is in the way. A flake lands on the bottom or on
 * the snow below it, and nothing falls through, so the snow piles up until
 * all 512 voxels are lit. Then it sinks a layer each 320 ms, as if melting
 * from below, and is done once dark: by chance after 22 to 30 s, 23 to 27 s
 * nine times in ten. It draws its chance from the generator that SeedEffects()
 * seeds. An animation for a Player. 69 bytes of RAM.
 */
class SettlingSnow {
 public:
  /*! \brief Makes the effect, which steps each 80 ms. */
  SettlingSnow() = default;

  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit SettlingSnow(uint16_t milliseconds_per_step);

  /*!
   * \brief Lets the flakes fall and the wind turn, or once the cube is full,
   *        the snow sink.
   */
  void Step();

  /*!
   * \brief Draws the snow and the flakes on `frame`, which it darkens first.
   *
   * \param[in,out] frame The frame to draw on.
   */
  void Draw(Frame& frame) const;

  /*! \brief Returns whether the cube has filled and the snow sunk away. */
  bool IsDone() const;

  /*! \brief Returns the time of a step, as it was made with. */
  uint16_t GetMillisecondsPerStep() const { return milliseconds_per_step_; }

 private:
  void Snow();
  void Melt();

  internal::SnowPile pile_{};
  internal::SnowFlakes flakes_{};
  internal::Wind wind_{internal::Wind::kPlusX};
  // Whether the first step has put the flakes above their columns.
  bool started_{false};
  // The steps since the cube was full, 0 while it snows.
  uint8_t melting_{0u};
  uint16_t milliseconds_per_step_{
      internal::SettlingSnowSettings::kMillisecondsPerStep};
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_SETTLINGSNOW_H_

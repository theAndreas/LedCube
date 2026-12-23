// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief FallingBlocks, a game of blocks that fall and stack up, which plays
 *        itself.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_FALLINGBLOCKS_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_FALLINGBLOCKS_H_

#include <Utl.h>
#include <stdint.h>
#include <utl/array.h>

#include "ledcube/Frame.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of FallingBlocks: a value is changed here, and the class's
 * block and the README with it. A static_assert checks the bound of each value
 * that has one, beside it, or in the source file where the bound needs the
 * constants of that file.
 */
struct FallingBlocksSettings {
  static constexpr uint16_t kMillisecondsPerStep{60u};
  // One block in eight falls where it may, the others as low as they can.
  static constexpr uint32_t kAnywhereOdds{8u};
  // A full layer flashes for 3 steps, dark while the steps left are odd.
  static constexpr uint8_t kFlashSteps{3u};
  static_assert(kFlashSteps > 0u,
                "a full layer that flashes, so that it disappears");
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief Flat blocks that fall into the cube one after another and stack up; a
 *        layer, once full, flashes and disappears, and the layers above drop
 *        into its place: a game of falling blocks that plays itself.
 *
 * Each layer is 4 x 4 cells of 2 x 2 voxels, and a block is a flat shape of
 * one to four cells: a square, a bar, an L, a T or an S of four, a bar of
 * two, an L of three, or a single cell. A block appears in the top layer
 * above the place it takes and falls to it. Mostly that place lies in the
 * lowest layer any block can land in, which leaves no gap beneath it; one
 * block in eight falls where it may, so that the stack grows and shrinks. A
 * full layer is dark, lit and dark for a step each before it disappears.
 * Blocks and places by chance from the generator that SeedEffects() seeds.
 * An animation for a Player. 23 bytes of RAM on the AVR; the shapes and a
 * table of rows, 56 bytes, in flash.
 */
class FallingBlocks {
 public:
  /*! \brief Makes the effect, which steps each 60 ms. */
  FallingBlocks() = default;

  /*!
   * \brief Makes the effect, which steps each `milliseconds_per_step`.
   *
   * \param[in] milliseconds_per_step The time of a step; 0 for a step at each
   *                                  Player::Update() but the first.
   */
  explicit FallingBlocks(uint16_t milliseconds_per_step);

  /*!
   * \brief Lets the block fall a layer, or stay where it landed and the next
   *        appear, or a full layer flash.
   */
  void Step();

  /*!
   * \brief Draws the stack and the falling block on `frame`, of which it writes
   *        every voxel.
   *
   * \param[in,out] frame The frame to draw on.
   */
  void Draw(Frame& frame) const;

  /*! \brief Returns false: the game plays on and on. */
  static constexpr bool IsDone() { return false; }

  /*! \brief Returns the time of a step, as it was made with. */
  uint16_t GetMillisecondsPerStep() const { return milliseconds_per_step_; }

 private:
  // Puts the next block in the top layer, above the place it takes.
  void Appear();
  // Leaves the block where it landed; a layer it fills starts to flash.
  void Settle();
  // Counts the flash down; at its end, takes the full layer away.
  void Flash();
  // Whether `block` can come in at the top layer.
  bool Enters(uint16_t block) const;
  // The layer that `block`, falling straight down from the top, lands in.
  uint8_t LandingOf(uint16_t block) const;
  // The lowest layer in which a block that enters can land.
  uint8_t LowestLanding() const;
  // Whether `block` is a place to choose from: anywhere it enters, or else
  // where it lands in the layer `lowest`.
  bool IsChoice(uint16_t block, bool anywhere, uint8_t lowest) const;

  // The cells of each layer that the stack fills, a bit each: x in the
  // lowest 2 bits of a cell's number, y above them.
  utl::array<uint16_t, kLedsPerSide> layers_{};
  // The cells of the falling block, 0 while none falls.
  uint16_t block_{0u};
  // The layer the block is in.
  uint8_t height_{0u};
  // The steps left of a full layer's flash, 0 when none flashes, and that
  // layer.
  uint8_t flashing_{0u};
  uint8_t full_{0u};
  uint16_t milliseconds_per_step_{
      internal::FallingBlocksSettings::kMillisecondsPerStep};
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_FALLINGBLOCKS_H_

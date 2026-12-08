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

/*!
 * \brief Flat blocks that fall into the cube one after another and stack up; a
 *        layer, once full, flashes and disappears, and the layers above drop
 *        into its place: a game of falling blocks that plays itself.
 *
 * Each layer is 4 x 4 cells of 2 x 2 voxels, and a block is a flat shape of
 * one to four cells: a square, a bar, an L, a T or an S of four, a bar of
 * two, an L of three, or a single cell. A block appears in the top layer
 * above the place it takes, falls a layer a step and stays where it lands.
 * Mostly it takes a place in the lowest layer any block can land in, which
 * leaves no gap beneath it: a single cell lands in the lowest column, so no
 * column under a block there stands lower. One block in eight falls where it
 * may, so that the stack grows and shrinks. A full layer is dark, lit and dark
 * for a step each before it disappears. As a single cell fits any cell left in
 * the top layer, and a full top layer disappears, a block always finds a place:
 * the game never ends. Blocks and places by chance from the generator that
 * SeedEffects() seeds, drawn when a block appears, the first at the first step,
 * so that a Playlist that holds it is made when compiling (M-5). A step each 60
 * ms; it plays on, never done, and a Playlist ends it after the seconds of its
 * entry. An animation, as Animation.h says, for a Player. 21 bytes of RAM on
 * the AVR; the shapes and a table of rows, 56 bytes, in flash.
 */
class FallingBlocks {
 public:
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

  /*! \brief Returns the time of a step, 60 ms. */
  static constexpr uint16_t GetMillisecondsPerStep() {
    return kMillisecondsPerStep;
  }

 private:
  static constexpr uint16_t kMillisecondsPerStep{60u};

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
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_FALLINGBLOCKS_H_

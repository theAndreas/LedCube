// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Drops, the falling drops that Rain and DigitalRain share.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_DROPS_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_DROPS_H_

#include <Utl.h>
#include <stdint.h>
#include <utl/array.h>

#include "ledcube/Frame.h"

namespace ledcube {
namespace internal {

// Twelve drops that fall through the cube, a layer a step, each waiting 1 to
// 8 steps above a column of chance before it comes in, and anew after the
// bottom; their chance from the generator SeedEffects() seeds, drawn at the
// first step, so that an effect that holds them is made when compiling (M-5).
// 25 bytes of RAM.
class Drops {
 public:
  // Lets each drop fall a layer, or come in again after the bottom; at the
  // first step, puts each above a column of chance first.
  void Step();

  // Calls `visit(voxel)` for each drop in the cube, at its x, y and height.
  template <typename Visit>
  void ForEachInCube(Visit visit) const {
    if (!started_) {
      return;
    }
    for (Drop const& drop : drops_) {
      if (drop.height < kAbove) {
        visit(Voxel{XOf(drop), YOf(drop), drop.height});
      }
    }
  }

 private:
  static constexpr uint8_t kCount{12u};
  // The heights above the cube a drop waits at, 8 to 15.
  static constexpr uint8_t kAbove{kLedsPerSide};

  struct Drop {
    // x in its lowest 3 bits, y above them.
    uint8_t column;
    // 0 to 7 in the cube, 8 to 15 waiting above it.
    uint8_t height;
  };

  static Drop Anew();
  static uint8_t XOf(Drop drop);
  static uint8_t YOf(Drop drop);

  utl::array<Drop, kCount> drops_{};
  // Whether the first step has put the drops above their columns.
  bool started_{false};
};

}  // namespace internal
}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_DROPS_H_

// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Drops, the falling drops that Rain, DigitalRain, Starfield and
 *        RocketLaunch share.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_DROPS_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_DROPS_H_

#include <Utl.h>
#include <stdint.h>
#include <utl/array.h>
#include <utl/limits.h>

#include "ledcube/Frame.h"

namespace ledcube {
namespace internal {

/*
 * The configuration of Drops: a value is changed here, and the class's block
 * and docs/effects.md with it. A static_assert checks the bound of each value
 * that has one, beside it, or in the source file where the bound needs the
 * constants of that file.
 */
struct DropsSettings {
  // The drops falling at once.
  static constexpr uint8_t kCount{12u};
  // The steps a drop waits above the cube, 1 to 8.
  static constexpr uint8_t kWaits{8u};
  static_assert((kLedsPerSide + kWaits - 1u) <=
                    utl::numeric_limits<uint8_t>::Max(),
                "a height above the cube that a byte holds");
};

/*
 * Twelve drops that fall through the cube, each waiting 1 to 8 steps above a
 * column of chance before it comes in; their chance from the generator
 * SeedEffects() seeds. 25 bytes of RAM.
 */
class Drops {
 public:
  /*
   * Lets each drop fall a layer, or come in again after the bottom; at the
   * first step, puts each above a column of chance first, so that an effect
   * that holds them is made when compiling (M-5).
   */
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
  // The height at which a drop waits above the cube, 8 and up.
  static constexpr uint8_t kAbove{kLedsPerSide};

  struct Drop {
    // x in its lowest 3 bits, y above them.
    uint8_t column;
    // 0 to 7 in the cube, 8 and up waiting above it.
    uint8_t height;
  };

  static Drop Anew();
  static uint8_t XOf(Drop drop);
  static uint8_t YOf(Drop drop);

  utl::array<Drop, internal::DropsSettings::kCount> drops_{};
  // Whether the first step has put the drops above their columns.
  bool started_{false};
};

}  // namespace internal
}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_DROPS_H_

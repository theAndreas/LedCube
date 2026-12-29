// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief SeedEffects(), the seed of the chance the effects draw from.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_RANDOM_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_RANDOM_H_

#include <stdint.h>

#include "ledcube/graphics/VoxelOrder.h"
#include "ledcube/math/Xorshift32.h"

namespace ledcube {

/*!
 * \brief Seeds the chance that the random effects draw from, as Rain and
 *        RandomFill: one Xorshift32 for all of them.
 *
 * A Playlist makes its effects by their default constructors, which can take
 * no seed: so a sketch gives it here, once, in `setup()`, from what differs
 * from one start to the next, as the noise of a pin that is not connected.
 * Without it, the effects draw from a seed of 1, and the cube shows the same
 * rain at each start.
 *
 * \code{.cpp}
 * void setup() {
 *   ledcube::SeedEffects(static_cast<uint32_t>(analogRead(A0)));
 * }
 * \endcode
 *
 * The generator takes 4 bytes of RAM in a sketch that plays a random effect,
 * and none in one that does not.
 *
 * \param[in] seed The seed.
 */
void SeedEffects(uint32_t seed);

/*! \cond */
namespace internal {

// The generator the random effects draw from, as SeedEffects() seeded it.
Xorshift32& EffectRandom();

// A number of chance from 0 to below `bound`. Pre: `bound` is 1 to 256.
uint8_t DrawnBelow(uint32_t bound);

// Whether what has a chance of one in `chances` happens. Pre: as DrawnBelow().
bool HappensOneIn(uint32_t chances);

// Every voxel of the cube once, in an order of chance.
VoxelOrder OrderOfChance();

}  // namespace internal
/*! \endcond */
}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_RANDOM_H_

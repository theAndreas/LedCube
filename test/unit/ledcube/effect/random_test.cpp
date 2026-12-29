// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/random.h"

#include <Utl.h>
#include <gtest/gtest.h>
#include <stdint.h>
#include <utl/attributes.h>

#include "ledcube/Frame.h"
#include "ledcube/graphics/VoxelOrder.h"
#include "test/support/frames.h"
#include "test/support/voxels.h"

namespace ledcube {
namespace {

/*!
 * Test that the effects, seeded with 1, draw the numbers of a Xorshift32 of
 * seed 1: 25 of 64, then 6 of 8.
 */
TEST(RandomTest, DrawsFromTheSeedTheSketchGives) {
  SeedEffects(1u);

  uint32_t const first{internal::EffectRandom().Below(64u)};
  uint32_t const second{internal::EffectRandom().Below(8u)};

  EXPECT_EQ(first, 25u);
  EXPECT_EQ(second, 6u);
}

/*!
 * Test that a seed given again after a number was drawn gives the first
 * number again.
 */
TEST(RandomTest, StartsOverWhenSeededAgain) {
  SeedEffects(1u);
  utl::Discard(internal::EffectRandom().Below(64u));  // A number drawn before

  SeedEffects(1u);

  EXPECT_EQ(internal::EffectRandom().Below(64u), 25u);
}

/*!
 * Test that seed 2, not the 1 it starts from, draws other numbers: 50 of 64,
 * then 5 of 8.
 */
TEST(RandomTest, DrawsFromAnotherSeedOtherNumbers) {
  SeedEffects(2u);

  uint32_t const first{internal::EffectRandom().Below(64u)};
  uint32_t const second{internal::EffectRandom().Below(8u)};

  EXPECT_EQ(first, 50u);
  EXPECT_EQ(second, 5u);
}

/*!
 * Test that a number drawn as a byte is the one the generator gives: 25 of 64
 * from seed 1.
 */
TEST(RandomTest, DrawsAByteBelowABound) {
  SeedEffects(1u);

  EXPECT_EQ(internal::DrawnBelow(64u), 25u);
}

/*!
 * Test that what has a chance of one in four happens where a 0 is drawn of
 * four, over 100 draws, and what has one in one always.
 */
TEST(RandomTest, HappensWhereZeroIsDrawn) {
  for (uint32_t seed{1u}; seed <= 100u; seed++) {
    SeedEffects(seed);
    bool const is_zero{internal::DrawnBelow(4u) == 0u};
    SeedEffects(seed);

    EXPECT_EQ(internal::HappensOneIn(4u), is_zero) << "seed " << seed;
    EXPECT_TRUE(internal::HappensOneIn(1u)) << "seed " << seed;
  }
}

/*!
 * Test that an order of chance gives each of the 512 voxels once, and another
 * the next time.
 */
TEST(RandomTest, GivesEachVoxelInAnOrderOfChance) {
  SeedEffects(1u);
  internal::VoxelOrder order{internal::OrderOfChance()};
  internal::VoxelOrder other{internal::OrderOfChance()};
  Voxel const first{order.Next()};
  Voxel const first_of_the_other{other.Next()};
  Frame seen;
  seen.SetVoxel(first.x, first.y, first.z);

  for (uint16_t i{1u}; i < internal::kVoxelsInOrder; i++) {
    Voxel const voxel{order.Next()};
    seen.SetVoxel(voxel.x, voxel.y, voxel.z);
  }

  EXPECT_EQ(CountLit(seen), 512u);
  EXPECT_NE(DistanceBetween(first, first_of_the_other), 0);
}

}  // namespace
}  // namespace ledcube

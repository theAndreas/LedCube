// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include <avr/io.h>
#include <gtest/gtest.h>
#include <stddef.h>
#include <stdint.h>
#include <utl/bit.h>
#include <utl/status.h>

#include <string>
#include <vector>

// For LEDCUBE_USE_SPI.
#include "ledcube/config.h"  // IWYU pragma: keep
#include "ledcube/hardware/ShiftRegisterChain.h"
#include "ledcube/hardware/brightness.h"
#include "ledcube/picture/Picture.h"
#include "ledcube/picture/level.h"
#include "sim/Hc595Chain.h"
#include "test/support/chain.h"
#include "test/support/fixtures/unit/ledcube/hardware/BamTimerFixture.h"
#include "test/support/timer1.h"

#if LEDCUBE_USE_SPI
#include <HardwareTimer.h>
#endif

namespace ledcube {
namespace {

/*!
 * Test that Begin() and Start() run the clock of the layers as Timer<1> does:
 * the top each 20000 counts.
 */
TEST_F(BamTimerTest, CountsTo19999For800LayersASecond) {
  Timer::Begin(DoingNothing());

  EXPECT_EQ(Timer::Start(), utl::Status::Ok());
  EXPECT_EQ(ICR1, 19999u);
}

/*!
 * Test that ShowPlanes() leaves plane 3 waiting in the shift registers, latches
 * nothing, and turns compare match B on to show it.
 */
TEST_F(BamTimerTest, LeavesPlane3WaitingForCompareMatchB) {
  Timer::Begin(DoingNothing());
  Picture const picture{RowAt({kMaxLevel})};
  size_t const before{Latched().size()};

  Timer::ShowPlanes<Chain>(picture, kLayer);

  EXPECT_TRUE(Timer::LayerWaiting());
  EXPECT_EQ(Latched().size(), before);
  EXPECT_TRUE(utl::Bit<uint8_t>::ReadBit(TIMSK1, OCIE1B));
}

/*!
 * Test that the interrupts of compare match B show planes 3 to 0 of the layer,
 * one each, and that the slice of plane 3 alone holds the copy. Levels 1, 2, 4
 * and 8 have the codes 1, 2, 4 and 10, which set the planes apart: plane 3
 * lights x 3 alone, 0x08, plane 2 x 2, 0x04, plane 1 x 1 and x 3, 0x0A, and
 * plane 0 x 0, 0x01.
 */
TEST_F(BamTimerTest, ShowsThePlanesFrom3To0) {
  Timer::Begin(DoingNothing());
  Picture const picture{RowAt({1u, 2u, 4u, 8u})};
  Timer::ShowPlanes<Chain>(picture, kLayer);
  size_t const before{Latched().size()};

  std::vector<bool> const copies{LightPlanes(picture)};

  EXPECT_EQ(copies, (std::vector<bool>{true, false, false, false}));
  EXPECT_EQ(
      LatchedFrom(before),
      (std::vector<sim::Bytes>{LayerWithRow0(0x08u), LayerWithRow0(0x04u),
                               LayerWithRow0(0x0Au), LayerWithRow0(0x01u)}));
}

/*!
 * Test that after plane 0 no plane waits, and the shift registers hold the
 * zeros, which the next layer's Update() latches to darken the cube.
 */
TEST_F(BamTimerTest, ShiftsTheZerosAfterPlane0) {
  Timer::Begin(DoingNothing());
  Picture const picture{RowAt({kMaxLevel})};
  Timer::ShowPlanes<Chain>(picture, kLayer);
  ASSERT_EQ(LightPlanes(picture).size(), kBitPlanes);

  Chain::Darken();

  EXPECT_FALSE(Timer::LayerWaiting());
  EXPECT_EQ(Latched().back(), sim::Bytes(kShiftRegisters, 0u));
}

/*!
 * Test that the slices of planes 3, 2 and 1 are 8, 4 and 2 times that of plane
 * 0, which ends at the top.
 */
TEST_F(BamTimerTest, LightsThePlanesFor8To1SlicesOfPlane0) {
  Timer::Begin(DoingNothing());

  std::vector<uint16_t> const slices{Slices(RowAt({kMaxLevel}))};

  ASSERT_EQ(slices.size(), kBitPlanes);
  uint16_t const unit{slices[3]};
  EXPECT_EQ(slices[0], 8u * unit);
  EXPECT_EQ(slices[1], 4u * unit);
  EXPECT_EQ(slices[2], 2u * unit);
}

/*!
 * Test that at the full level the slices start once Update(), from the match of
 * the top at count 0, has shifted plane 3 in, though its interrupt came 100
 * cycles late and Timer0's held it back by 80: a count is a cycle.
 */
TEST_F(BamTimerTest, StartsTheSlicesOnceUpdateHasShiftedPlane3) {
  Timer::Begin(DoingNothing());

  Timer::ShowPlanes<Chain>(RowAt({kMaxLevel}), kLayer);

  EXPECT_GE(OCR1B, Timer::kUpdateCycles + 100u + 80u);
}

/*!
 * Test that a lower level starts the slices later, so that the layer is lit
 * for less of its time.
 */
TEST_F(BamTimerTest, StartsTheSlicesLaterAtALowerLevel) {
  Timer::Begin(DoingNothing());
  Timer::ShowPlanes<Chain>(RowAt({kMaxLevel}), kLayer);
  uint16_t const at_the_full{OCR1B};

  Timer::SetBrightness(bam_test::kLeastLevel);
  Timer::ShowPlanes<Chain>(RowAt({kMaxLevel}), kLayer);

  EXPECT_GT(OCR1B, at_the_full);
}

/*!
 * Test that SetBrightness() turns compare match B off: no plane of the layer
 * whose slices run is shown after it, and the next Update() starts the slices
 * of the new level.
 */
TEST_F(BamTimerTest, TurnsCompareMatchBOffUntilTheNextLayer) {
  Timer::Begin(DoingNothing());
  Timer::ShowPlanes<Chain>(RowAt({kMaxLevel}), kLayer);

  Timer::SetBrightness(14u);

  EXPECT_FALSE(utl::Bit<uint8_t>::ReadBit(TIMSK1, OCIE1B));
  EXPECT_EQ(Timer::Brightness(), 14u);
}

/*!
 * Test that it takes level 0, which darkens the cube, and the full.
 */
TEST_F(BamTimerTest, TakesLevel0AndTheFull) {
  EXPECT_TRUE(Timer::TakesLevel(0u));
  EXPECT_TRUE(Timer::TakesLevel(Timer::kMaxBrightness));
}

/*!
 * Test that it takes its least level, 13 bit-banged and 10 by the SPI, but not
 * the one below, whose slices would no longer hold their interrupts.
 */
TEST_F(BamTimerTest, TakesNoLevelBelowItsLeast) {
  EXPECT_TRUE(Timer::TakesLevel(bam_test::kLeastLevel));
  EXPECT_FALSE(
      Timer::TakesLevel(static_cast<uint8_t>(bam_test::kLeastLevel - 1u)));
  EXPECT_FALSE(Timer::TakesLevel(1u));
}

/*!
 * Test that at each level it takes, each slice, of a cycle a count, holds the
 * interrupt that starts it, with its entry, 100 cycles, and Timer0's, 80:
 * plane 3's the shift of plane 2 and the copy of a picture, planes 2 and 1 the
 * shift of the next plane, plane 0 the shift of the zeros.
 */
TEST_P(BamTimerLevelTest, HoldsTheInterruptOfEachSlice) {
  Timer::Begin(DoingNothing());
  Timer::SetBrightness(GetParam());

  std::vector<uint16_t> const slices{Slices(RowAt({kMaxLevel}))};

  ASSERT_EQ(slices.size(), kBitPlanes);
  EXPECT_GE(slices[0], Timer::kPlaneCycles + Timer::kCopyCycles + 100u + 80u);
  EXPECT_GE(slices[1], Timer::kPlaneCycles + 100u + 80u);
  EXPECT_GE(slices[2], Timer::kPlaneCycles + 100u + 80u);
  EXPECT_GE(slices[3], Timer::kZerosCycles + 100u + 80u);
}

INSTANTIATE_TEST_SUITE_P(TakenLevels, BamTimerLevelTest,
                         ::testing::Range<uint8_t>(bam_test::kLeastLevel,
                                                   kMaxBrightness + 1u),
                         [](::testing::TestParamInfo<uint8_t> const& level) {
                           return "Level" + std::to_string(level.param);
                         });

#if LEDCUBE_USE_SPI

/*!
 * Test that on an STM32 the slices of planes 3 to 0 are 8, 4, 2 and 1 times
 * that of plane 0, which ends at the overflow: 7758 cycles at the full level, a
 * fifteenth of the 120000 of a layer less the 3600 that Update() is given.
 */
TEST_F(BamTimerOnAnStm32Test, LightsThePlanesFor8To1SlicesOfPlane0) {
  EXPECT_EQ(SliceCycles(),
            (std::vector<uint32_t>{62064u, 31032u, 15516u, 7758u}));
}

/*!
 * Test that at the full level the slices start once Update() has shifted plane
 * 3 in, though its interrupt was held back.
 */
TEST_F(BamTimerOnAnStm32Test, StartsTheSlicesOnceUpdateHasShiftedPlane3) {
  Timer::ShowPlanes<Chain>(Picture{}, 0u);

  EXPECT_GE(TIM3->CCR1 * kCyclesPerCount, Timer::kUpdateCycles + 600u);
}

/*!
 * Test that on an STM32 it takes 0, its least level and the full, but not the
 * level below the least, whose slices would not hold their interrupts.
 */
TEST_F(BamTimerOnAnStm32Test, TakesNoLevelBelowItsLeast) {
  EXPECT_TRUE(Timer::TakesLevel(0u));
  EXPECT_FALSE(Timer::TakesLevel(kLeastLevel - 1u));
  EXPECT_TRUE(Timer::TakesLevel(kLeastLevel));
  EXPECT_TRUE(Timer::TakesLevel(Timer::kMaxBrightness));
}

/*!
 * Test that SetBrightness() on an STM32 turns the compare off until the next
 * Update(), and leaves the interrupts on.
 */
TEST_F(BamTimerOnAnStm32Test, TurnsTheCompareOffUntilTheNextLayer) {
  Timer::ShowPlanes<Chain>(Picture{}, 0u);

  Timer::SetBrightness(14u);

  EXPECT_FALSE(TIM3->compare_interrupts);
  EXPECT_EQ(mock_primask, 0u);
  EXPECT_EQ(Timer::Brightness(), 14u);
}

/*!
 * Test that at each level it takes on an STM32, each slice holds the interrupt
 * that starts it, with the 600 cycles by which it may be late.
 */
TEST_P(BamTimerOnAnStm32LevelTest, HoldsTheInterruptOfEachSlice) {
  Timer::SetBrightness(GetParam());

  std::vector<uint32_t> const slices{SliceCycles()};

  ASSERT_EQ(slices.size(), kBitPlanes);
  EXPECT_GE(slices[0], Timer::kPlaneCycles + Timer::kCopyCycles + 600u);
  EXPECT_GE(slices[1], Timer::kPlaneCycles + 600u);
  EXPECT_GE(slices[2], Timer::kPlaneCycles + 600u);
  EXPECT_GE(slices[3], Timer::kZerosCycles + 600u);
}

INSTANTIATE_TEST_SUITE_P(TakenLevels, BamTimerOnAnStm32LevelTest,
                         ::testing::Range<uint8_t>(11u, kMaxBrightness + 1u),
                         [](::testing::TestParamInfo<uint8_t> const& level) {
                           return "Level" + std::to_string(level.param);
                         });

#endif

}  // namespace
}  // namespace ledcube

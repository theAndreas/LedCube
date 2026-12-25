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

#include "Arduino.h"
#include "ledcube/hardware/BamTimer.h"
#include "ledcube/picture/Picture.h"
#include "ledcube/picture/level.h"
#include "sim/Hc595Chain.h"
#include "test/support/chain.h"
#include "test/support/fixtures/unit/ledcube/platform/avr/OeBamTimerFixture.h"
#include "test/support/timer1.h"

namespace ledcube {
namespace {

/*!
 * Test that Begin() makes the pin at OE an output at low, so that the layers
 * light, and that Start() runs the clock of the layers: the top each 20000
 * counts.
 */
TEST_F(OeBamTimerTest, MakesOutputEnableAnOutputAtLowOnBegin) {
  Timer::Begin(DoingNothing());

  EXPECT_EQ(mock_pins.modes[9], OUTPUT);
  ASSERT_FALSE(mock_pins.writes.empty());
  EXPECT_EQ(mock_pins.writes.back().pin, 9u);
  EXPECT_EQ(mock_pins.writes.back().level, LOW);
  EXPECT_EQ(Timer::Start(), utl::Status::Ok());
  EXPECT_EQ(ICR1, 19999u);
}

/*!
 * Test that Stop() stops the clock of the layers that Start() runs.
 */
TEST_F(OeBamTimerTest, StopsTheClockOfTheLayersOnStop) {
  Timer::Begin(DoingNothing());
  EXPECT_EQ(Timer::Start(), utl::Status::Ok());

  Timer::Stop();

  EXPECT_EQ(ClockSelect(), 0u);
}

/*!
 * Test that it takes every level, down to 1, where BamTimer<1> stops at
 * its bound.
 */
TEST_F(OeBamTimerTest, TakesEveryLevel) {
  EXPECT_TRUE(Timer::TakesLevel(1u));
  EXPECT_TRUE(Timer::TakesLevel(Timer::kMaxBrightness));
}

/*!
 * Test that at the darkest level each plane is a pulse, from plane 0 to 3,
 * each latched and darkened by zeros in its own interrupt, and that the copy
 * comes after the last. Levels 1, 2, 4 and 8 have the codes 1, 2, 4 and 10:
 * plane 0 lights x 0, 0x01, plane 1 x 1 and x 3, 0x0A, plane 2 x 2, 0x04, and
 * plane 3 x 3, 0x08.
 */
TEST_F(OeBamTimerTest, PulsesThePlanesFrom0To3AtTheDarkestLevel) {
  Timer::Begin(DoingNothing());
  Timer::SetBrightness(1u);
  size_t const before{Latched().size()};

  std::vector<Interrupt> const interrupts{
      RunLayer<Timer>(RowAt({1u, 2u, 4u, 8u}))};

  EXPECT_EQ(Pulses(interrupts), (std::vector<bool>{true, true, true, true}));
  EXPECT_EQ(Copies(interrupts), (std::vector<bool>{false, false, false, true}));
  EXPECT_EQ(LatchedFrom(before),
            (std::vector<sim::Bytes>{
                LayerWithRow0(0x01u), Dark(), LayerWithRow0(0x0Au), Dark(),
                LayerWithRow0(0x04u), Dark(), LayerWithRow0(0x08u), Dark()}));
}

/*!
 * Test that a slice shorter than a loop of the wait is lit for one loop, 4
 * cycles, rather than left out.
 */
TEST_F(OeBamTimerTest, LightsASliceTooShortForTheShortestPulse) {
  Timer::Begin(DoingNothing());
  Timer::SetBrightness(1u);

  std::vector<Interrupt> const interrupts{RunLayer<Timer>(RowAt({kMaxLevel}))};

  EXPECT_EQ(PulseCycles(interrupts), (std::vector<uint32_t>{4u, 4u, 4u, 4u}));
}

/*!
 * Test that the pulse of plane n is 2 to the n times as long as that of plane
 * 0, to less than 2 to the n loops of the wait, of 4 cycles each, as each is
 * cut to whole loops.
 */
TEST_F(OeBamTimerTest, PulsesEachPlaneTwiceAsLongAsTheOneBelow) {
  Timer::Begin(DoingNothing());
  Timer::SetBrightness(50u);

  std::vector<uint32_t> const cycles{
      PulseCycles(RunLayer<Timer>(RowAt({kMaxLevel})))};

  ASSERT_EQ(cycles.size(), kBitPlanes);
  EXPECT_GE(cycles[1], 2u * cycles[0]);
  EXPECT_LT(cycles[1], 2u * (cycles[0] + 4u));
  EXPECT_GE(cycles[3], 8u * cycles[0]);
  EXPECT_LT(cycles[3], 8u * (cycles[0] + 4u));
}

/*!
 * Test that at a level between, planes 0 and 1 are pulses, first, and planes
 * 3 and 2 follow, lit from one interrupt to the next: the copy after the last
 * pulse, and the zeros shifted after plane 2, which the next Update() latches.
 */
TEST_F(OeBamTimerTest, PulsesTheShortPlanesFirstThenLightsTheLong) {
  Timer::Begin(DoingNothing());
  Timer::SetBrightness(oe_bam_test::kTwoPulsesLevel);
  size_t const before{Latched().size()};

  std::vector<Interrupt> const interrupts{
      RunLayer<Timer>(RowAt({1u, 2u, 4u, 8u}))};

  EXPECT_EQ(Pulses(interrupts), (std::vector<bool>{true, true, false, false}));
  EXPECT_EQ(Copies(interrupts), (std::vector<bool>{false, true, false, false}));
  EXPECT_EQ(LatchedFrom(before),
            (std::vector<sim::Bytes>{
                LayerWithRow0(0x01u), Dark(), LayerWithRow0(0x0Au), Dark(),
                LayerWithRow0(0x08u), LayerWithRow0(0x04u)}));
}

/*!
 * Test that SetBrightness() turns compare match B off, as BamTimer<1>
 * does: no plane of the layer whose slices run is shown after it.
 */
TEST_F(OeBamTimerTest, TurnsCompareMatchBOffUntilTheNextLayer) {
  Timer::Begin(DoingNothing());
  Timer::ShowPlanes<Chain>(RowAt({kMaxLevel}), kLayer);

  Timer::SetBrightness(14u);

  EXPECT_FALSE(utl::Bit<uint8_t>::ReadBit(TIMSK1, OCIE1B));
  EXPECT_EQ(Timer::Brightness(), 14u);
}

/*!
 * Test that at a level where no slice is a pulse it shows a layer as
 * BamTimer<1> does at the same level of its own: the same planes at
 * the same matches.
 */
TEST_P(OeBamTimerSameLevelTest, ShowsALayerAsBamTimer) {
  Picture const picture{RowAt({1u, 2u, 4u, 8u})};
  Timer::Begin(DoingNothing());
  Timer::SetBrightness(GetParam().fine);
  size_t const before{Latched().size()};
  std::vector<Interrupt> const with_oe{RunLayer<Timer>(picture)};
  std::vector<sim::Bytes> const latched_with_oe{LatchedFrom(before)};
  mock_pins.writes.clear();
  BamTimer<1>::SetBrightness(GetParam().coarse);

  std::vector<Interrupt> const without{RunLayer<BamTimer<1>>(picture)};

  EXPECT_EQ(Matches(with_oe), Matches(without));
  EXPECT_EQ(Copies(with_oe), Copies(without));
  EXPECT_EQ(LatchedFrom(0u), latched_with_oe);
}

INSTANTIATE_TEST_SUITE_P(
    TheBrightest, OeBamTimerSameLevelTest,
    ::testing::Values(oe_bam_test::SameLevel{255u, 15u},
                      oe_bam_test::SameLevel{238u, 14u},
                      oe_bam_test::SameLevel{221u, 13u}),
    [](::testing::TestParamInfo<oe_bam_test::SameLevel> const& level) {
      return "Level" + std::to_string(level.param.fine);
    });

/*!
 * Test that at each level each interrupt of compare match B ends before the
 * next one's match, or before the top after the last: its pulse and
 * the shift of the next plane, or the shift of the next plane alone, or of the
 * zeros, and the copy where it holds it, with the entry of an interrupt and
 * Timer0's; and that the first comes once Update() has shifted the first plane
 * in.
 */
TEST_P(OeBamTimerLevelTest, HoldsEachInterrupt) {
  Timer::Begin(DoingNothing());
  Timer::SetBrightness(GetParam());

  std::vector<Interrupt> const interrupts{RunLayer<Timer>(RowAt({kMaxLevel}))};

  ASSERT_FALSE(interrupts.empty());
  EXPECT_GE(LeastSpare(interrupts), 0);
  EXPECT_GE(interrupts.front().at, BamTimer<1>::kUpdateCycles + 100u + 80u);
}

INSTANTIATE_TEST_SUITE_P(EveryLevel, OeBamTimerLevelTest,
                         ::testing::ValuesIn(oe_bam_test::EveryLevel()),
                         [](::testing::TestParamInfo<uint8_t> const& level) {
                           return "Level" + std::to_string(level.param);
                         });

}  // namespace
}  // namespace ledcube

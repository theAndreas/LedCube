// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// A sketch that dims the cube, by Timer1 alone or by OE at a pin: the
// README's "Brightness", and examples/Brightness.

#include <Utl.h>
#include <avr/io.h>
#include <gtest/gtest.h>
#include <stddef.h>
#include <stdint.h>
#include <utl/bit.h>
#include <utl/status.h>

#include <string>
#include <vector>

#include "Arduino.h"
#include "ledcube/hardware/Atmega328pTimer1.h"
#include "test/support/fixtures/component/BrightnessFixture.h"

namespace ledcube {
namespace {

/*!
 * Test that a cube that dims, left at the brightness it starts at, shows a
 * layer at once in each interrupt of compare match A, without Light(), and
 * leaves compare match B off.
 */
TEST_F(BrightnessTest, ShowsEachLayerAtOnceAtTheFullItStartsAt) {
  DimmedCube cube;
  StartAllLit<DimmedCube, Atmega328pTimer1>(cube);

  RunLayers(cube, 1u);

  EXPECT_TRUE(LightsAVoxel(LastLatch()));
  EXPECT_FALSE(utl::Bit<uint8_t>::ReadBit(TIMSK1, OCIE1B));
}

/*!
 * Test that at the README's level 8 of 16, as its sketch sets it, a layer
 * is lit by the second interrupt of the two.
 *
 * - The interrupt of compare match A darkens the cube and leaves the layer.
 * - The interrupt of compare match B, which the timer switched on, lights it.
 */
TEST_F(BrightnessTest, LightsEachLayerOnTheSecondInterruptBelowTheFull) {
  DimmedCube cube;
  StartAllLit<DimmedCube, Atmega328pTimer1>(cube);
  ASSERT_EQ(cube.SetBrightness(8u), utl::Status::Ok());

  cube.Update();
  Bytes const after_update{LastLatch()};
  ASSERT_TRUE(utl::Bit<uint8_t>::ReadBit(TIMSK1, OCIE1B));
  cube.Light();

  EXPECT_FALSE(LightsAVoxel(after_update));
  EXPECT_TRUE(LightsAVoxel(LastLatch()));
}

/*!
 * Test that the README's level 8 lights a layer a fifth of its 1.25 ms, as
 * it promises: of the 2500 counts of Timer1, those from compare match B to
 * compare match A are between 18% and 23% of them, as the lightness of CIE
 * 1931 gives 21.3%.
 */
TEST_F(BrightnessTest, LightsALayerAFifthOfItsTimeAtLevel8) {
  DimmedCube cube;
  StartAllLit<DimmedCube, Atmega328pTimer1>(cube);

  ASSERT_EQ(cube.SetBrightness(8u), utl::Status::Ok());

  EXPECT_EQ(OCR1A, 2499u);
  EXPECT_GE(LitCounts(), 450u);
  EXPECT_LE(LitCounts(), 575u);
}

/*!
 * Test that the README's level 1 lights a layer for 9 us, 18 counts of
 * Timer1 at 2 MHz.
 */
TEST_F(BrightnessTest, LightsALayerFor9MicrosecondsAtLevel1) {
  DimmedCube cube;
  StartAllLit<DimmedCube, Atmega328pTimer1>(cube);

  ASSERT_EQ(cube.SetBrightness(1u), utl::Status::Ok());

  EXPECT_GE(LitCounts(), 16u);
  EXPECT_LE(LitCounts(), 20u);
}

/*!
 * Test that the timer's setting at a level lights a layer for fewer counts
 * of Timer1 than the level above, so that a fade up never steps back in the
 * time the timer gives. The light seen of the lowest levels is alike, as the
 * README says: a layer stays lit at least while the zeros that darken it are
 * shifted in.
 */
TEST_P(BrightnessLevelTest, SetsFewerCountsLitThanTheLevelAbove) {
  DimmedCube cube;
  StartAllLit<DimmedCube, Atmega328pTimer1>(cube);

  utl::Status const set{cube.SetBrightness(GetParam())};
  uint16_t const lit{LitCounts()};
  utl::Status const set_above{
      cube.SetBrightness(static_cast<uint8_t>(GetParam() + 1u))};
  uint16_t const lit_above{LitCounts()};

  EXPECT_EQ(set, utl::Status::Ok());
  EXPECT_EQ(set_above, utl::Status::Ok());
  EXPECT_LT(lit, lit_above);
}

// The levels 1 to 13, each with the one above it below the full, 15.
INSTANTIATE_TEST_SUITE_P(BelowTheFull, BrightnessLevelTest,
                         ::testing::Range<uint8_t>(1u, 14u),
                         [](::testing::TestParamInfo<uint8_t> const& level) {
                           return "Level" + std::to_string(level.param);
                         });

/*!
 * Test that at level 0, over two refreshes, neither interrupt shows a layer,
 * though the cube latches the chain at each.
 */
TEST_F(BrightnessTest, ShowsNothingAtLevel0) {
  DimmedCube cube;
  StartAllLit<DimmedCube, Atmega328pTimer1>(cube);
  ASSERT_EQ(cube.SetBrightness(0u), utl::Status::Ok());
  size_t const before{Latched().size()};

  RunLayers(cube, 16u);

  EXPECT_GT(Latched().size(), before);
  EXPECT_EQ(CountLatchesLightingFrom(before), 0u);
}

/*!
 * Test that examples/Brightness, its loop() each millisecond and the cube's
 * interrupts 800 times a second, fades the cube up to the full and down.
 *
 * - At 1.6 s it stands at 8, a layer lit 533 of its 2500 counts, and the
 *   cube shows its layers.
 * - At 3 s at the full, 15, compare match B switched off.
 * - At 3.2 s at 14 again, compare match B on.
 */
TEST_F(BrightnessTest, FadesTheCubeUpAndDownAsTheExampleDoes) {
  DimmedCube cube;
  StartAllLit<DimmedCube, Atmega328pTimer1>(cube);
  FadingSketch sketch;
  ASSERT_EQ(cube.SetBrightness(0u), utl::Status::Ok());

  size_t const before{Latched().size()};
  RunTheSketchUntil(cube, sketch, 1600u);
  uint8_t const level_at_1600{sketch.level()};
  uint16_t const lit_at_1600{LitCounts()};
  size_t const lighting_up_to_1600{CountLatchesLightingFrom(before)};
  RunTheSketchUntil(cube, sketch, 3000u);
  uint8_t const level_at_3000{sketch.level()};
  bool const late_at_3000{utl::Bit<uint8_t>::ReadBit(TIMSK1, OCIE1B)};
  RunTheSketchUntil(cube, sketch, 3200u);
  uint8_t const level_at_3200{sketch.level()};
  bool const late_at_3200{utl::Bit<uint8_t>::ReadBit(TIMSK1, OCIE1B)};

  EXPECT_EQ(level_at_1600, 8u);
  EXPECT_EQ(lit_at_1600, 533u);
  EXPECT_GT(lighting_up_to_1600, 0u);
  EXPECT_EQ(level_at_3000, 15u);
  EXPECT_FALSE(late_at_3000);
  EXPECT_EQ(level_at_3200, 14u);
  EXPECT_TRUE(late_at_3200);
}

/*!
 * Test that the README's cube that dims by OE at D9, at level 1 of 256,
 * lights a layer for a pulse of OE and nothing after it.
 *
 * - The interrupt of compare match A shows the layer for a pulse of OE alone,
 *   the chain holding it while OE is low.
 * - It ends with OE high again or the chain dark, so that nothing is lit
 *   after it.
 */
TEST_F(BrightnessTest, LightsALayerForAPulseOfOutputEnableAtLevel1) {
  OeCube cube;
  StartAllLit<OeCube, OeTimer>(cube);
  ASSERT_EQ(cube.SetBrightness(1u), utl::Status::Ok());

  cube.Update();

  OeLatch const pulse{ShownDuringTheLastPulse()};
  OeLatch const after{LastOeLatch()};
  EXPECT_TRUE(LightsAVoxel(pulse.shown));
  EXPECT_EQ(pulse.output_enable, LOW);
  EXPECT_TRUE((after.output_enable == HIGH) || !LightsAVoxel(after.shown));
}

/*!
 * Test that level 136 of OE's lights a layer as long as level 8 of Timer1
 * alone, as the README's "each 17th level is as bright as one of the 16"
 * says.
 */
TEST_F(BrightnessTest, LightsLevel136OfOutputEnableAsLevel8OfSixteen) {
  OeCube cube;
  StartAllLit<OeCube, OeTimer>(cube);
  ASSERT_EQ(cube.SetBrightness(136u), utl::Status::Ok());

  cube.Update();

  EXPECT_EQ(LitCounts(), 533u);
}

}  // namespace
}  // namespace ledcube

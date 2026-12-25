// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include <Utl.h>
#include <avr/io.h>
#include <gtest/gtest.h>
#include <stddef.h>
#include <stdint.h>
#include <utl/status.h>

#include <string>
#include <vector>

#include "Arduino.h"
#include "test/support/fixtures/unit/ledcube/platform/avr/OeTimerFixture.h"
#include "test/support/lit_cube.h"
#include "test/support/timer1.h"

namespace ledcube {
namespace {

/*!
 * Test that Begin() makes OE at pin 9 an output, written low last, which turns
 * the outputs of the layers' 74HC595 on.
 */
TEST_F(OeTimerTest, MakesOutputEnableAnOutputAtLowOnBegin) {
  Timer::Begin(DoingNothing());

  EXPECT_EQ(mock_pins.modes[kOutputEnablePin], OUTPUT);
  ASSERT_FALSE(mock_pins.writes.empty());
  EXPECT_EQ(mock_pins.writes.back().pin, kOutputEnablePin);
  EXPECT_EQ(mock_pins.writes.back().level, LOW);
}

/*!
 * Test that Begin() and Start() run the clock of the layers as Timer<1> does:
 * the top of 19999.
 */
TEST_F(OeTimerTest, CountsTo19999For800LayersASecond) {
  Timer::Begin(DoingNothing());

  EXPECT_EQ(Timer::Start(), utl::Status::Ok());
  EXPECT_EQ(ICR1, 19999u);
}

/*!
 * Test that Stop() stops the clock of the layers that Start() runs.
 */
TEST_F(OeTimerTest, StopsTheClockOfTheLayersOnStop) {
  Timer::Begin(DoingNothing());
  EXPECT_EQ(Timer::Start(), utl::Status::Ok());

  Timer::Stop();

  EXPECT_EQ(ClockSelect(), 0u);
}

/*!
 * Test that the level before any SetBrightness() is 255, the full of the 256.
 */
TEST_F(OeTimerTest, IsAtTheFullBrightnessAtStart) {
  EXPECT_EQ(Timer::Brightness(), 255u);
}

/*!
 * Test that level 136, beyond the 16 levels of Timer<1>, is kept as
 * set.
 */
TEST_F(OeTimerTest, KeepsTheBrightnessItWasSet) {
  Timer::SetBrightness(136u);

  EXPECT_EQ(Timer::Brightness(), 136u);
}

/*!
 * Test that level 136, 8 times 17, above the levels of a pulse, leaves the next
 * layer to Light().
 *
 * - Starts the cube at 136 with every voxel lit, up to its first layer.
 * - Update() leaves the next layer to Light(): OCR1B at 15729, as at level 8 of
 *   Timer<1>, and OCIE1B on.
 */
TEST_F(OeTimerTest, LightsALayerLateAtTheMiddleLevel) {
  OeCube cube;
  StartLitAt(cube, 136u);

  cube.Update();

  EXPECT_EQ(OCR1B, 15729u);
  EXPECT_EQ(TIMSK1, 0x24u);
}

/*!
 * Test that level 59, the darkest above a pulse, is not pulsed but left to
 * Light(), with OCIE1B on.
 */
TEST_F(OeTimerTest, LightsALayerLateFromLevel59On) {
  OeCube cube;
  StartLitAt(cube, 59u);

  cube.Update();

  EXPECT_EQ(OCR1B, 19215u);
  EXPECT_EQ(TIMSK1, 0x24u);
}

/*!
 * Test that a 1 is written to OCF1B as the layer is left to Light(): a match
 * flagged before would light it at once.
 */
TEST_F(OeTimerTest, ClearsAMatchFlaggedBeforeTheLayerWaits) {
  OeCube cube;
  StartLitAt(cube, 136u);
  TIFR1 = 0u;

  cube.Update();

  EXPECT_EQ(TIFR1, 0x04u);
}

/*!
 * Test that level 58, the brightest a pulse lights, turns OCIE1B off after 136
 * turned it on.
 */
TEST_F(OeTimerTest, NeedsNoSecondInterruptUpToLevel58) {
  OeCube cube;
  StartLitAt(cube, 136u);
  ASSERT_EQ(cube.SetBrightness(58u), utl::Status::Ok());

  cube.Update();

  EXPECT_EQ(TIMSK1, 0x20u);
}

/*!
 * Test that the full level turns OCIE1B off after 136 turned it on: Update()
 * shows the layer itself.
 */
TEST_F(OeTimerTest, NeedsNoSecondInterruptAtTheFullLevel) {
  OeCube cube;
  StartLitAt(cube, 136u);
  ASSERT_EQ(cube.SetBrightness(255u), utl::Status::Ok());

  cube.Update();

  EXPECT_EQ(TIMSK1, 0x20u);
}

/*!
 * Test that 0 turns OCIE1B off after 136 turned it on: SetBrightness() does it,
 * as no Show() comes at 0 to do it.
 */
TEST_F(OeTimerTest, NeedsNoSecondInterruptAtZero) {
  OeCube cube;
  StartLitAt(cube, 136u);
  ASSERT_EQ(cube.SetBrightness(0u), utl::Status::Ok());

  cube.Update();

  EXPECT_EQ(TIMSK1, 0x20u);
}

/*!
 * Test that Light() lights the layer that waits for it though the level changed
 * meanwhile, which left the layer dark before, a flicker as the cube fades.
 *
 * - Starts at 136, and Update() leaves the next layer waiting.
 * - SetBrightness(1), then Light().
 * - The count and OCIE1B stay those of 136, and Light() latches the layer.
 */
TEST_F(OeTimerTest, LightsTheLayerThatWaitsThoughTheLevelChanges) {
  OeCube cube;
  StartLitAt(cube, 136u);
  cube.Update();
  size_t const before{Latches().size()};

  ASSERT_EQ(cube.SetBrightness(1u), utl::Status::Ok());
  cube.Light();

  EXPECT_EQ(OCR1B, 15729u);
  EXPECT_EQ(TIMSK1, 0x24u);
  EXPECT_EQ(LatchesFrom(before), (std::vector<Latch>{{SecondLayer(), LOW}}));
}

/*!
 * Test that a layer whose match is over as it is shifted is shown at once:
 * level 254 lights from count 191 on, and the count is at 191 as the layer is
 * shifted, as the shifting took longer than the layer was to stay dark.
 *
 * - Update() darkens, then latches the layer itself and leaves none waiting.
 */
TEST_F(OeTimerTest, ShowsALayerAtOnceWhoseTimeToLightIsOver) {
  OeCube cube;
  StartLitAt(cube, 254u);
  TCNT1 = 191u;
  size_t const before{Latches().size()};

  cube.Update();

  EXPECT_EQ(LatchesFrom(before),
            (std::vector<Latch>{{Dark(), LOW}, {SecondLayer(), LOW}}));
  EXPECT_FALSE(Timer::LayerWaiting());
}

/*!
 * Test that level 254 with the count at 190, one before the match, leaves the
 * layer for Light() to light.
 */
TEST_F(OeTimerTest, LeavesALayerToLightACountBeforeItsTime) {
  OeCube cube;
  StartLitAt(cube, 254u);
  TCNT1 = 190u;

  cube.Update();

  EXPECT_TRUE(Timer::LayerWaiting());
}

/*!
 * Test that interrupts on before are back on after the level is written with
 * them off, so that an Update() finds all of it or none.
 */
TEST_F(OeTimerTest, TurnsTheInterruptsBackOnAfterItSetsTheLevel) {
  SREG = 0x80u;

  Timer::SetBrightness(136u);

  EXPECT_EQ(SREG, 0x80u);
}

/*!
 * Test that Update() lights level 1, the darkest, by a pulse. The layer is
 * latched with the outputs off, so that the pulse starts with every column on,
 * and ends by a latch of zeros with them on, which empties the gates of the
 * layers (roadmap.md D-10).
 *
 * - Latched: zeros to darken, the layer with OE high, then zeros with OE low.
 */
TEST_F(OeTimerTest, PulsesALayerByOutputEnableAtADarkLevel) {
  OeCube cube;
  StartLitAt(cube, 1u);
  size_t const before{Latches().size()};

  cube.Update();

  EXPECT_EQ(LatchesFrom(before),
            (std::vector<Latch>{
                {Dark(), LOW}, {SecondLayer(), HIGH}, {Dark(), LOW}}));
}

/*!
 * Test that while the pulse of level 1 waits, the chain shows the layer, with
 * OE low.
 */
TEST_F(OeTimerTest, ShowsTheLayerForAsLongAsItPulses) {
  OeCube cube;
  StartLitAt(cube, 1u);

  cube.Update();

  EXPECT_EQ(AtTheLastDelay(), (Latch{SecondLayer(), LOW}));
}

/*!
 * Test that Light() after the pulse of level 1 does not show the layer a second
 * time.
 */
TEST_F(OeTimerTest, LeavesNoLayerWaitingAfterAPulse) {
  OeCube cube;
  StartLitAt(cube, 1u);
  cube.Update();
  size_t const before{Latches().size()};

  cube.Light();

  EXPECT_TRUE(LatchesFrom(before).empty());
}

/*!
 * Test that at level 59, the darkest above a pulse, Light() latches the layer,
 * and nothing waits.
 */
TEST_F(OeTimerTest, LeavesALayerToLightAboveTheDarkLevels) {
  OeCube cube;
  StartLitAt(cube, 59u);
  size_t const before{Latches().size()};

  cube.Update();
  cube.Light();

  EXPECT_EQ(LatchesFrom(before),
            (std::vector<Latch>{{Dark(), LOW}, {SecondLayer(), LOW}}));
  EXPECT_TRUE(mock_pins.delays.empty());
}

/*!
 * Test that at the full level, Update() darkens and latches the layer itself.
 */
TEST_F(OeTimerTest, ShowsALayerAtOnceAtTheFullLevel) {
  OeCube cube;
  StartLitAt(cube, 255u);
  size_t const before{Latches().size()};

  cube.Update();

  EXPECT_EQ(LatchesFrom(before),
            (std::vector<Latch>{{Dark(), LOW}, {SecondLayer(), LOW}}));
}

/*!
 * Test that at level 0, Update() darkens, and neither it nor Light() latches a
 * layer.
 */
TEST_F(OeTimerTest, ShowsNothingAtZero) {
  OeCube cube;
  StartLitAt(cube, 0u);
  size_t const before{Latches().size()};

  cube.Update();
  cube.Light();

  EXPECT_EQ(LatchesFrom(before), (std::vector<Latch>{{Dark(), LOW}}));
}

/*!
 * Test that after a rise from level 1 to the full, the next Update() latches
 * the layer at once, with no pulse.
 */
TEST_F(OeTimerTest, PulsesNoMoreOnceTheLevelRisesToTheFull) {
  OeCube cube;
  StartLitAt(cube, 1u);
  ASSERT_EQ(cube.SetBrightness(255u), utl::Status::Ok());
  size_t const before{Latches().size()};

  cube.Update();

  EXPECT_EQ(LatchesFrom(before),
            (std::vector<Latch>{{Dark(), LOW}, {SecondLayer(), LOW}}));
}

/*!
 * Test that after a drop from level 1 to 0, the next Update() only darkens.
 */
TEST_F(OeTimerTest, StaysDarkOnceTheLevelDropsFromAPulseToZero) {
  OeCube cube;
  StartLitAt(cube, 1u);
  ASSERT_EQ(cube.SetBrightness(0u), utl::Status::Ok());
  size_t const before{Latches().size()};

  cube.Update();

  EXPECT_EQ(LatchesFrom(before), (std::vector<Latch>{{Dark(), LOW}}));
}

/*!
 * Test that after a drop from 136 to level 1 while a layer waits for Light(),
 * the layer left waiting is darkened first, not pulsed with.
 *
 * - Starts at 136, and Update() leaves layer 1 waiting.
 * - SetBrightness(1), then Update().
 * - Latched: zeros, layer 2 with OE high, then zeros again.
 */
TEST_F(OeTimerTest, PulsesTheNextLayerWhenTheLevelDropsBeforeLight) {
  OeCube cube;
  StartLitAt(cube, 136u);
  cube.Update();
  ASSERT_EQ(cube.SetBrightness(1u), utl::Status::Ok());
  size_t const before{Latches().size()};

  cube.Update();

  Bytes const third_layer{0x04, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};
  EXPECT_EQ(
      LatchesFrom(before),
      (std::vector<Latch>{{Dark(), LOW}, {third_layer, HIGH}, {Dark(), LOW}}));
}

/*!
 * Test that a pulse takes the loops of its level's share of the 20000 cycles,
 * for the darkest level, the next, a coarse level and the brightest a pulse
 * lights.
 */
TEST_P(OeTimerPulseTest, PulsesForTheTimeOfTheLevel) {
  OeCube cube;
  StartLitAt(cube, GetParam().level);

  cube.Update();

  ASSERT_FALSE(mock_pins.delays.empty());
  EXPECT_EQ(mock_pins.delays.back().loops, GetParam().loops);
}

INSTANTIATE_TEST_SUITE_P(
    Levels, OeTimerPulseTest,
    ::testing::Values(PulseCase{1u, 2u}, PulseCase{2u, 5u}, PulseCase{17u, 49u},
                      PulseCase{58u, 253u}),
    [](::testing::TestParamInfo<PulseCase> const& pulse_info) {
      return "Level" + std::to_string(pulse_info.param.level);
    });

}  // namespace
}  // namespace ledcube

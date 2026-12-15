// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/hardware/Atmega328pTimer1Oe.h"

#include <Utl.h>
#include <avr/io.h>
#include <gtest/gtest.h>
#include <stddef.h>
#include <stdint.h>
#include <utl/status.h>

#include <string>
#include <vector>

#include "Arduino.h"
#include "test/support/fixtures/unit/ledcube/hardware/Atmega328pTimer1OeFixture.h"

namespace ledcube {
namespace {

using Timer = Atmega328pTimer1Oe<kOutputEnablePin>;

// Tests OE at pin 9: an output, written low last, which turns the outputs of
// the layers' 74HC595 on.
TEST_F(Atmega328pTimer1OeTest, MakesOutputEnableAnOutputAtLowOnBegin) {
  Timer::Begin();

  EXPECT_EQ(mock_pins.modes[kOutputEnablePin], OUTPUT);
  ASSERT_FALSE(mock_pins.writes.empty());
  EXPECT_EQ(mock_pins.writes.back().pin, kOutputEnablePin);
  EXPECT_EQ(mock_pins.writes.back().level, LOW);
}

// Tests the top of 2499 and OCIE1A, the clock of the layers Atmega328pTimer1
// starts as well.
TEST_F(Atmega328pTimer1OeTest, Interrupts800TimesASecondFromBeginOn) {
  Timer::Begin();

  EXPECT_EQ(OCR1A, 2499u);
  EXPECT_EQ(TIMSK1, 0x02u);
}

// Tests the level before any SetBrightness(): 255, the full of the 256.
TEST_F(Atmega328pTimer1OeTest, IsAtTheFullBrightnessAtStart) {
  EXPECT_EQ(Timer::Brightness(), 255u);
}

// Tests level 136, beyond the 16 levels of Atmega328pTimer1.
TEST_F(Atmega328pTimer1OeTest, KeepsTheBrightnessItWasSet) {
  Timer::SetBrightness(136u);

  EXPECT_EQ(Timer::Brightness(), 136u);
}

/*
 * Tests level 136, 8 times 17, above the levels of a pulse.
 * - Starts the cube at 136 with every voxel lit, up to its first layer.
 * - Update() leaves the next layer to Light(): OCR1B at 1966, as at level 8 of
 *   Atmega328pTimer1, and OCIE1B on.
 */
TEST_F(Atmega328pTimer1OeTest, LightsALayerLateAtTheMiddleLevel) {
  OeCube cube;
  StartLitAt(cube, 136u);

  cube.Update();

  EXPECT_EQ(OCR1B, 1966u);
  EXPECT_EQ(TIMSK1, 0x06u);
}

// Tests level 59, the darkest above a pulse, which Light() lights late instead.
TEST_F(Atmega328pTimer1OeTest, LightsALayerLateFromLevel59On) {
  OeCube cube;
  StartLitAt(cube, 59u);

  cube.Update();

  EXPECT_EQ(OCR1B, 2401u);
  EXPECT_EQ(TIMSK1, 0x06u);
}

// Tests the 1 written to OCF1B as the layer is left to Light(): a match
// flagged before would light it at once.
TEST_F(Atmega328pTimer1OeTest, ClearsAMatchFlaggedBeforeTheLayerWaits) {
  OeCube cube;
  StartLitAt(cube, 136u);
  TIFR1 = 0u;

  cube.Update();

  EXPECT_EQ(TIFR1, 0x04u);
}

// Tests level 58, the brightest a pulse lights, after 136 turned OCIE1B on.
TEST_F(Atmega328pTimer1OeTest, NeedsNoSecondInterruptUpToLevel58) {
  OeCube cube;
  StartLitAt(cube, 136u);
  ASSERT_EQ(cube.SetBrightness(58u), utl::Status::Ok());

  cube.Update();

  EXPECT_EQ(TIMSK1, 0x02u);
}

// Tests the full level after 136 turned OCIE1B on: Update() shows the layer
// itself.
TEST_F(Atmega328pTimer1OeTest, NeedsNoSecondInterruptAtTheFullLevel) {
  OeCube cube;
  StartLitAt(cube, 136u);
  ASSERT_EQ(cube.SetBrightness(255u), utl::Status::Ok());

  cube.Update();

  EXPECT_EQ(TIMSK1, 0x02u);
}

// Tests 0 after 136 turned OCIE1B on: SetBrightness() turns it off, as no
// Show() comes at 0 to do it.
TEST_F(Atmega328pTimer1OeTest, NeedsNoSecondInterruptAtZero) {
  OeCube cube;
  StartLitAt(cube, 136u);
  ASSERT_EQ(cube.SetBrightness(0u), utl::Status::Ok());

  cube.Update();

  EXPECT_EQ(TIMSK1, 0x02u);
}

/*
 * Tests a level changed while a layer waits for Light(), which left the layer
 * dark before, a flicker as the cube fades.
 * - Starts at 136, and Update() leaves the next layer waiting.
 * - SetBrightness(1), then Light().
 * - The count and OCIE1B stay those of 136, and Light() latches the layer.
 */
TEST_F(Atmega328pTimer1OeTest, LightsTheLayerThatWaitsThoughTheLevelChanges) {
  OeCube cube;
  StartLitAt(cube, 136u);
  cube.Update();
  size_t const before{Latches().size()};

  ASSERT_EQ(cube.SetBrightness(1u), utl::Status::Ok());
  cube.Light();

  EXPECT_EQ(OCR1B, 1966u);
  EXPECT_EQ(TIMSK1, 0x06u);
  EXPECT_EQ(LatchesFrom(before), (std::vector<Latch>{{SecondLayer(), LOW}}));
}

/*
 * Tests level 254, lit from count 23 on, with the count at 23 as the layer is
 * shifted: the shifting took longer than the layer was to stay dark, and its
 * match is over.
 * - Update() darkens, then latches the layer itself and leaves none waiting.
 */
TEST_F(Atmega328pTimer1OeTest, ShowsALayerAtOnceWhoseTimeToLightIsOver) {
  OeCube cube;
  StartLitAt(cube, 254u);
  TCNT1 = 23u;
  size_t const before{Latches().size()};

  cube.Update();

  EXPECT_EQ(LatchesFrom(before),
            (std::vector<Latch>{{Dark(), LOW}, {SecondLayer(), LOW}}));
  EXPECT_FALSE(Timer::LayerWaiting());
}

// Tests level 254 with the count at 22, one before the match: Light() lights
// the layer.
TEST_F(Atmega328pTimer1OeTest, LeavesALayerToLightACountBeforeItsTime) {
  OeCube cube;
  StartLitAt(cube, 254u);
  TCNT1 = 22u;

  cube.Update();

  EXPECT_TRUE(Timer::LayerWaiting());
}

// Tests the interrupts on before: the level is written with them off, so that
// an Update() finds all of it or none, then they are back on.
TEST_F(Atmega328pTimer1OeTest, TurnsTheInterruptsBackOnAfterItSetsTheLevel) {
  SREG = 0x80u;

  Timer::SetBrightness(136u);

  EXPECT_EQ(SREG, 0x80u);
}

/*
 * Tests level 1, the darkest, which Update() lights by a pulse. The layer is
 * latched with the outputs off, so that the pulse starts with every column on,
 * and ends by a latch of zeros with them on, which empties the gates of the
 * layers (roadmap.md D-10).
 * - Latched: zeros to darken, the layer with OE high, then zeros with OE low.
 */
TEST_F(Atmega328pTimer1OeTest, PulsesALayerByOutputEnableAtADarkLevel) {
  OeCube cube;
  StartLitAt(cube, 1u);
  size_t const before{Latches().size()};

  cube.Update();

  EXPECT_EQ(LatchesFrom(before),
            (std::vector<Latch>{
                {Dark(), LOW}, {SecondLayer(), HIGH}, {Dark(), LOW}}));
}

// Tests what the chain shows while the pulse of level 1 waits: the layer, with
// OE low.
TEST_F(Atmega328pTimer1OeTest, ShowsTheLayerForAsLongAsItPulses) {
  OeCube cube;
  StartLitAt(cube, 1u);

  cube.Update();

  EXPECT_EQ(AtTheLastDelay(), (Latch{SecondLayer(), LOW}));
}

// Tests Light() after the pulse of level 1, which must not show the layer a
// second time.
TEST_F(Atmega328pTimer1OeTest, LeavesNoLayerWaitingAfterAPulse) {
  OeCube cube;
  StartLitAt(cube, 1u);
  cube.Update();
  size_t const before{Latches().size()};

  cube.Light();

  EXPECT_TRUE(LatchesFrom(before).empty());
}

// Tests level 59, the darkest above a pulse: Light() latches the layer, and
// nothing waits.
TEST_F(Atmega328pTimer1OeTest, LeavesALayerToLightAboveTheDarkLevels) {
  OeCube cube;
  StartLitAt(cube, 59u);
  size_t const before{Latches().size()};

  cube.Update();
  cube.Light();

  EXPECT_EQ(LatchesFrom(before),
            (std::vector<Latch>{{Dark(), LOW}, {SecondLayer(), LOW}}));
  EXPECT_TRUE(mock_pins.delays.empty());
}

// Tests the full level: Update() darkens and latches the layer itself.
TEST_F(Atmega328pTimer1OeTest, ShowsALayerAtOnceAtTheFullLevel) {
  OeCube cube;
  StartLitAt(cube, 255u);
  size_t const before{Latches().size()};

  cube.Update();

  EXPECT_EQ(LatchesFrom(before),
            (std::vector<Latch>{{Dark(), LOW}, {SecondLayer(), LOW}}));
}

// Tests level 0: Update() darkens, and neither it nor Light() latches a layer.
TEST_F(Atmega328pTimer1OeTest, ShowsNothingAtZero) {
  OeCube cube;
  StartLitAt(cube, 0u);
  size_t const before{Latches().size()};

  cube.Update();
  cube.Light();

  EXPECT_EQ(LatchesFrom(before), (std::vector<Latch>{{Dark(), LOW}}));
}

// Tests a rise from level 1 to the full: the next Update() latches the layer
// at once, with no pulse.
TEST_F(Atmega328pTimer1OeTest, PulsesNoMoreOnceTheLevelRisesToTheFull) {
  OeCube cube;
  StartLitAt(cube, 1u);
  ASSERT_EQ(cube.SetBrightness(255u), utl::Status::Ok());
  size_t const before{Latches().size()};

  cube.Update();

  EXPECT_EQ(LatchesFrom(before),
            (std::vector<Latch>{{Dark(), LOW}, {SecondLayer(), LOW}}));
}

// Tests a drop from level 1 to 0: the next Update() only darkens.
TEST_F(Atmega328pTimer1OeTest, StaysDarkOnceTheLevelDropsFromAPulseToZero) {
  OeCube cube;
  StartLitAt(cube, 1u);
  ASSERT_EQ(cube.SetBrightness(0u), utl::Status::Ok());
  size_t const before{Latches().size()};

  cube.Update();

  EXPECT_EQ(LatchesFrom(before), (std::vector<Latch>{{Dark(), LOW}}));
}

/*
 * Tests a drop from 136 to level 1 while a layer waits for Light(): the layer
 * left waiting is darkened first, not pulsed with.
 * - Starts at 136, and Update() leaves layer 1 waiting.
 * - SetBrightness(1), then Update().
 * - Latched: zeros, layer 2 with OE high, then zeros again.
 */
TEST_F(Atmega328pTimer1OeTest, PulsesTheNextLayerWhenTheLevelDropsBeforeLight) {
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

// The time of a pulse, 3 cycles of the CPU a loop, of the 20000 of a layer.
struct PulseCase {
  uint8_t level;
  uint8_t loops;
};

class Atmega328pTimer1OePulseTest
    : public Atmega328pTimer1OeTest,
      public ::testing::WithParamInterface<PulseCase> {};

// Tests the darkest level, the next, a coarse level and the brightest a pulse
// lights, each against the loops its share of the 20000 cycles takes.
TEST_P(Atmega328pTimer1OePulseTest, PulsesForTheTimeOfTheLevel) {
  OeCube cube;
  StartLitAt(cube, GetParam().level);

  cube.Update();

  ASSERT_FALSE(mock_pins.delays.empty());
  EXPECT_EQ(mock_pins.delays.back().loops, GetParam().loops);
}

INSTANTIATE_TEST_SUITE_P(
    Levels, Atmega328pTimer1OePulseTest,
    ::testing::Values(PulseCase{1u, 2u}, PulseCase{2u, 5u}, PulseCase{17u, 49u},
                      PulseCase{58u, 253u}),
    [](::testing::TestParamInfo<PulseCase> const& pulse_info) {
      return "Level" + std::to_string(pulse_info.param.level);
    });

}  // namespace
}  // namespace ledcube

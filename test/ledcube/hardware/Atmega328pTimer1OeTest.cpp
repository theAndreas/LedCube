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
#include "ledcube/Frame.h"
#include "ledcube/LedCube.h"
#include "sim/Hc595Chain.h"

namespace ledcube {

// Every member, not only those a test calls: gcov counts a member of a
// template only where it is instantiated (roadmap.md T-12).
template class Atmega328pTimer1Oe<9>;
template class LedCube<11, 13, 10, Atmega328pTimer1Oe<9>>;

namespace {

constexpr uint8_t kDataPin{11};
constexpr uint8_t kClockPin{13};
constexpr uint8_t kStoragePin{10};
constexpr uint8_t kOutputEnablePin{9};

using Timer = Atmega328pTimer1Oe<kOutputEnablePin>;
using Cube = LedCube<kDataPin, kClockPin, kStoragePin, Timer>;
using Chain = sim::Hc595Chain<kDataPin, kClockPin, kStoragePin>;
using sim::Bytes;

// What the chain shows dark.
Bytes Dark() { return {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}; }

// Layer 1 of a frame with every voxel lit, which follows on StartLitAt().
Bytes SecondLayer() {
  return {0x02, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};
}

// A latch of the chain: what it took over, and the level of /OE then.
struct Latch {
  Bytes shown;
  uint8_t output_enable;

  friend bool operator==(Latch const& a, Latch const& b) {
    return (a.shown == b.shown) && (a.output_enable == b.output_enable);
  }
};

class Atmega328pTimer1OeTest : public ::testing::Test {
 protected:
  void TearDown() override {
    mock_pins = MockPins{};
    ResetMockSpi();
    Timer::SetBrightness(Timer::kMaxBrightness);
    Timer::SetLayerWaiting(false);
    TCCR1A = 0u;
    TCCR1B = 0u;
    TIMSK1 = 0u;
    TIFR1 = 0u;
    OCR1A = 0u;
    OCR1B = 0u;
    TCNT1 = 0u;
    SREG = 0u;
  }

  // Starts the cube at `level`, which it does not refuse, with every voxel of
  // its frame lit, up to its first layer.
  static void StartLitAt(Cube& cube, uint8_t level) {
    cube.Begin();
    Timer::Begin();
    ASSERT_EQ(cube.Start(), utl::Status::Ok());
    ASSERT_EQ(cube.SetBrightness(level), utl::Status::Ok());
    ASSERT_EQ(cube.Draw([](Frame& frame) { frame.SetVoxels(); }),
              utl::Status::Ok());
    ASSERT_EQ(cube.SetNextFrameReady(), utl::Status::Ok());
    for (uint8_t i{0}; i < 9; ++i) {
      cube.Update();
      cube.Light();
    }
  }

  // Each latch since the start, in order.
  static std::vector<Latch> Latches() {
    std::vector<Latch> latches;
    Chain chain;
    uint8_t output_enable{HIGH};
    for (PinWrite const& write : mock_pins.writes) {
      if (write.pin == kOutputEnablePin) {
        output_enable = write.level;
      }
      chain.Apply(write);
      for (Bytes const& shown : chain.TakeLatched()) {
        latches.push_back(Latch{shown, output_enable});
      }
    }
    return latches;
  }

  // The latches from the one at `first` on.
  static std::vector<Latch> LatchesFrom(size_t first) {
    std::vector<Latch> const all{Latches()};
    // Parentheses: braces would take the two iterators as elements (T-3).
    return std::vector<Latch>(all.begin() + static_cast<ptrdiff_t>(first),
                              all.end());
  }

  // What the chain holds, and /OE, while the cube waits for the last time.
  static Latch AtTheLastDelay() {
    size_t const writes{mock_pins.delays.back().writes_before};
    Chain chain;
    uint8_t output_enable{HIGH};
    for (size_t i{0}; i < writes; ++i) {
      PinWrite const& write{mock_pins.writes[i]};
      if (write.pin == kOutputEnablePin) {
        output_enable = write.level;
      }
      chain.Apply(write);
    }
    return Latch{chain.latched().back(), output_enable};
  }
};

TEST_F(Atmega328pTimer1OeTest, MakesOutputEnableAnOutputAtLowOnBegin) {
  Timer::Begin();

  EXPECT_EQ(mock_pins.modes[kOutputEnablePin], OUTPUT);
  ASSERT_FALSE(mock_pins.writes.empty());
  EXPECT_EQ(mock_pins.writes.back().pin, kOutputEnablePin);
  EXPECT_EQ(mock_pins.writes.back().level, LOW);
}

TEST_F(Atmega328pTimer1OeTest, Interrupts800TimesASecondFromBeginOn) {
  Timer::Begin();

  EXPECT_EQ(OCR1A, 2499u);
  EXPECT_EQ(TIMSK1, 0x02u);
}

TEST_F(Atmega328pTimer1OeTest, IsAtTheFullBrightnessAtStart) {
  EXPECT_EQ(Timer::Brightness(), 255u);
}

TEST_F(Atmega328pTimer1OeTest, KeepsTheBrightnessItWasSet) {
  Timer::SetBrightness(136u);

  EXPECT_EQ(Timer::Brightness(), 136u);
}

TEST_F(Atmega328pTimer1OeTest, LightsALayerLateAtTheMiddleLevel) {
  Cube cube;
  StartLitAt(cube, 136u);

  cube.Update();

  EXPECT_EQ(OCR1B, 1966u);
  EXPECT_EQ(TIMSK1, 0x06u);
}

TEST_F(Atmega328pTimer1OeTest, LightsALayerLateFromLevel59On) {
  Cube cube;
  StartLitAt(cube, 59u);

  cube.Update();

  EXPECT_EQ(OCR1B, 2401u);
  EXPECT_EQ(TIMSK1, 0x06u);
}

TEST_F(Atmega328pTimer1OeTest, ClearsAMatchFlaggedBeforeTheLayerWaits) {
  Cube cube;
  StartLitAt(cube, 136u);
  TIFR1 = 0u;

  cube.Update();

  EXPECT_EQ(TIFR1, 0x04u);
}

TEST_F(Atmega328pTimer1OeTest, NeedsNoSecondInterruptUpToLevel58) {
  Cube cube;
  StartLitAt(cube, 136u);
  ASSERT_EQ(cube.SetBrightness(58u), utl::Status::Ok());

  cube.Update();

  EXPECT_EQ(TIMSK1, 0x02u);
}

TEST_F(Atmega328pTimer1OeTest, NeedsNoSecondInterruptAtTheFullLevel) {
  Cube cube;
  StartLitAt(cube, 136u);
  ASSERT_EQ(cube.SetBrightness(255u), utl::Status::Ok());

  cube.Update();

  EXPECT_EQ(TIMSK1, 0x02u);
}

TEST_F(Atmega328pTimer1OeTest, NeedsNoSecondInterruptAtZero) {
  Cube cube;
  StartLitAt(cube, 136u);
  ASSERT_EQ(cube.SetBrightness(0u), utl::Status::Ok());

  cube.Update();

  EXPECT_EQ(TIMSK1, 0x02u);
}

// A change of the level while a layer waits for Light() left it dark, a flicker
// as the cube fades.
TEST_F(Atmega328pTimer1OeTest, LightsTheLayerThatWaitsThoughTheLevelChanges) {
  Cube cube;
  StartLitAt(cube, 136u);
  cube.Update();
  size_t const before{Latches().size()};

  ASSERT_EQ(cube.SetBrightness(1u), utl::Status::Ok());
  cube.Light();

  EXPECT_EQ(OCR1B, 1966u);
  EXPECT_EQ(TIMSK1, 0x06u);
  EXPECT_EQ(LatchesFrom(before), (std::vector<Latch>{{SecondLayer(), LOW}}));
}

// The shifting took longer than the layer was to stay dark: its match is over.
TEST_F(Atmega328pTimer1OeTest, ShowsALayerAtOnceWhoseTimeToLightIsOver) {
  Cube cube;
  StartLitAt(cube, 254u);
  TCNT1 = 23u;
  size_t const before{Latches().size()};

  cube.Update();

  EXPECT_EQ(LatchesFrom(before),
            (std::vector<Latch>{{Dark(), LOW}, {SecondLayer(), LOW}}));
  EXPECT_FALSE(Timer::LayerWaiting());
}

TEST_F(Atmega328pTimer1OeTest, LeavesALayerToLightACountBeforeItsTime) {
  Cube cube;
  StartLitAt(cube, 254u);
  TCNT1 = 22u;

  cube.Update();

  EXPECT_TRUE(Timer::LayerWaiting());
}

TEST_F(Atmega328pTimer1OeTest, TurnsTheInterruptsBackOnAfterItSetsTheLevel) {
  SREG = 0x80u;

  Timer::SetBrightness(136u);

  EXPECT_EQ(SREG, 0x80u);
}

// The layer is latched with the outputs off, so that the pulse starts with
// every column on, and ends by a latch of zeros with them on, which empties
// the gates of the layers (roadmap.md D-10).
TEST_F(Atmega328pTimer1OeTest, PulsesALayerByOutputEnableAtADarkLevel) {
  Cube cube;
  StartLitAt(cube, 1u);
  size_t const before{Latches().size()};

  cube.Update();

  EXPECT_EQ(LatchesFrom(before),
            (std::vector<Latch>{
                {Dark(), LOW}, {SecondLayer(), HIGH}, {Dark(), LOW}}));
}

TEST_F(Atmega328pTimer1OeTest, ShowsTheLayerForAsLongAsItPulses) {
  Cube cube;
  StartLitAt(cube, 1u);

  cube.Update();

  EXPECT_EQ(AtTheLastDelay(), (Latch{SecondLayer(), LOW}));
}

TEST_F(Atmega328pTimer1OeTest, LeavesNoLayerWaitingAfterAPulse) {
  Cube cube;
  StartLitAt(cube, 1u);
  cube.Update();
  size_t const before{Latches().size()};

  cube.Light();

  EXPECT_TRUE(LatchesFrom(before).empty());
}

TEST_F(Atmega328pTimer1OeTest, LeavesALayerToLightAboveTheDarkLevels) {
  Cube cube;
  StartLitAt(cube, 59u);
  size_t const before{Latches().size()};

  cube.Update();
  cube.Light();

  EXPECT_EQ(LatchesFrom(before),
            (std::vector<Latch>{{Dark(), LOW}, {SecondLayer(), LOW}}));
  EXPECT_TRUE(mock_pins.delays.empty());
}

TEST_F(Atmega328pTimer1OeTest, ShowsALayerAtOnceAtTheFullLevel) {
  Cube cube;
  StartLitAt(cube, 255u);
  size_t const before{Latches().size()};

  cube.Update();

  EXPECT_EQ(LatchesFrom(before),
            (std::vector<Latch>{{Dark(), LOW}, {SecondLayer(), LOW}}));
}

TEST_F(Atmega328pTimer1OeTest, ShowsNothingAtZero) {
  Cube cube;
  StartLitAt(cube, 0u);
  size_t const before{Latches().size()};

  cube.Update();
  cube.Light();

  EXPECT_EQ(LatchesFrom(before), (std::vector<Latch>{{Dark(), LOW}}));
}

TEST_F(Atmega328pTimer1OeTest, PulsesNoMoreOnceTheLevelRisesToTheFull) {
  Cube cube;
  StartLitAt(cube, 1u);
  ASSERT_EQ(cube.SetBrightness(255u), utl::Status::Ok());
  size_t const before{Latches().size()};

  cube.Update();

  EXPECT_EQ(LatchesFrom(before),
            (std::vector<Latch>{{Dark(), LOW}, {SecondLayer(), LOW}}));
}

TEST_F(Atmega328pTimer1OeTest, StaysDarkOnceTheLevelDropsFromAPulseToZero) {
  Cube cube;
  StartLitAt(cube, 1u);
  ASSERT_EQ(cube.SetBrightness(0u), utl::Status::Ok());
  size_t const before{Latches().size()};

  cube.Update();

  EXPECT_EQ(LatchesFrom(before), (std::vector<Latch>{{Dark(), LOW}}));
}

// The layer left waiting for Light() is darkened first, not pulsed with.
TEST_F(Atmega328pTimer1OeTest, PulsesTheNextLayerWhenTheLevelDropsBeforeLight) {
  Cube cube;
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

TEST_P(Atmega328pTimer1OePulseTest, PulsesForTheTimeOfTheLevel) {
  Cube cube;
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

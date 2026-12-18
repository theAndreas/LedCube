// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// The board a component test runs a sketch on: a cube as the README wires it,
// in a time the test sets, what it shows read back from its pins.

#ifndef LEDCUBE_TEST_SUPPORT_BOARD_H_
#define LEDCUBE_TEST_SUPPORT_BOARD_H_

#include <avr/io.h>
#include <gtest/gtest.h>
#include <stdint.h>
#include <utl/bit.h>
#include <utl/status.h>

#include "Arduino.h"
#include "ledcube/Frame.h"
#include "ledcube/animation/Player.h"
#include "ledcube/attributes.h"
#include "ledcube/effect/random.h"
#include "ledcube/hardware/Atmega328pTimer1.h"
#include "ledcube/hardware/Atmega328pTimer1Bam.h"
#include "ledcube/hardware/Atmega328pTimer1Oe.h"
#include "ledcube/hardware/Atmega328pTimer1OeBam.h"
#include "ledcube/hardware/brightness.h"
#include "sim/Simulation.h"

namespace ledcube {

/*
 * The chain at D11, D13 and D10, SER, SRCLK and RCLK, as the README and the
 * examples wire it: its Update() called 800 times a second, as Timer1 does,
 * and what it latches read back from the pins.
 */
using Board = sim::Simulation<11, 13, 10>;

// The pin of OE where a cube dims by it, D9, as the README's example has it.
constexpr uint8_t kOutputEnablePin{9u};

/*
 * Puts back after each test what a sketch changes beyond its own objects: the
 * pins and the SPI of the mock, Timer1, the brightness the timers keep, and
 * the seed of the effects, so that each test runs as on a board just reset
 * (testing.md TS-17).
 */
class CleanBoard : public ::testing::Test {
 protected:
  void TearDown() override {
    mock_pins = MockPins{};
    ResetMockSpi();
    Atmega328pTimer1::SetBrightness(kMaxBrightness);
    Atmega328pTimer1::SetLayerWaiting(false);
    using Oe = Atmega328pTimer1Oe<kOutputEnablePin>;
    Oe::SetBrightness(Oe::kMaxBrightness);
    Oe::SetLayerWaiting(false);
    Atmega328pTimer1Bam::SetBrightness(Atmega328pTimer1Bam::kMaxBrightness);
    Atmega328pTimer1Bam::SetLayerWaiting(false);
    using OeBam = Atmega328pTimer1OeBam<kOutputEnablePin>;
    OeBam::SetBrightness(OeBam::kMaxBrightness);
    OeBam::SetLayerWaiting(false);
    TCCR1A = 0u;
    TCCR1B = 0u;
    TIMSK1 = 0u;
    TIFR1 = 0u;
    OCR1A = 0u;
    OCR1B = 0u;
    TCNT1 = 0u;
    SREG = 0u;
    SeedEffects(1u);
  }

  // Runs `board` for `milliseconds` with a loop() that does nothing, as a
  // sketch that does all in setup().
  static void Wait(Board& board, uint32_t milliseconds) {
    board.Run(milliseconds, [](uint32_t /*now*/) {});
  }

  // Begins and starts the cube of `board`, as a sketch's setup() does.
  static void Start(Board& board) {
    board.cube().Begin();
    EXPECT_EQ(board.cube().Start(), utl::Status::Ok());
  }

  // Draws `drawing` on the next frame, marks it ready, and returns what the
  // cube shows of it over a refresh once it shows it.
  template <typename Drawing>
  static Frame Show(Board& board, Drawing const& drawing) {
    EXPECT_EQ(board.cube().Draw(drawing), utl::Status::Ok());
    EXPECT_EQ(board.cube().SetNextFrameReady(), utl::Status::Ok());
    WaitUntilShown(board);
    return SeenOverARefresh(board);
  }

  // Runs `board` until the cube shows the frame the sketch marked ready, as
  // next_frame_ready() tells a sketch, for a second at most.
  static void WaitUntilShown(Board& board) {
    for (uint32_t waited{0u}; board.cube().next_frame_ready() &&
                              (waited < sim::kMillisecondsPerSecond);
         waited++) {
      Wait(board, 1u);
    }
  }

  /*
   * What the cube shows over the next refresh, with `loop` as the sketch's
   * loop(); a refresh shows one frame, as the cube changes it only after its
   * top layer.
   */
  template <typename Loop>
  static Frame SeenOverARefresh(Board& board, Loop const& loop) {
    board.Look();
    board.Run(Board::kMillisecondsPerRefresh, loop);
    return board.Look();
  }

  // As above, for a sketch whose loop() does nothing.
  static Frame SeenOverARefresh(Board& board) {
    return SeenOverARefresh(board, [](uint32_t /*now*/) {});
  }

  // Runs `board` for `milliseconds` with a loop() that updates `player`, a
  // Player or a Playlist, as a sketch that plays an animation.
  template <typename Played>
  static void Play(Board& board, Played& player, uint32_t milliseconds) {
    board.Run(milliseconds, [&player, &board](uint32_t now) {
      Discard(player.Update(board.cube(), now));
    });
  }

  // Plays as Play() for `milliseconds`, and returns every voxel the cube lit
  // in a refresh of them.
  template <typename Played>
  static Frame PlayAndSee(Board& board, Played& player, uint32_t milliseconds) {
    Frame seen{};
    Discard(board.Look());
    for (uint32_t played{0u}; played < milliseconds;
         played += Board::kMillisecondsPerRefresh) {
      Play(board, player, Board::kMillisecondsPerRefresh);
      Frame const refresh{board.Look()};
      for (uint8_t z{0u}; z < kLedsPerSide; z++) {
        for (uint8_t y{0u}; y < kLedsPerSide; y++) {
          uint8_t const row{utl::Bit<uint8_t>::Combine(
              seen.GetVoxelsX(y, z), refresh.GetVoxelsX(y, z))};
          seen.SetVoxelsX(y, z, row);
        }
      }
    }
    return seen;
  }

  /*
   * Plays `player`, started at the time 0 with steps of
   * `milliseconds_per_step`, on `board` up to halfway between its step `step`
   * and the next, step 0 the time before its first, and returns what the
   * cube shows over a refresh there.
   */
  template <typename... Animations>
  static Frame SeeAtStep(Board& board, Player<Animations...>& player,
                         uint16_t milliseconds_per_step, uint32_t step) {
    uint32_t const halfway{(step * milliseconds_per_step) +
                           (milliseconds_per_step / 2u)};
    Play(board, player, halfway - board.now());
    return SeenOverARefresh(board, [&player, &board](uint32_t now) {
      Discard(player.Update(board.cube(), now));
    });
  }

  // Runs `board` with `loop` as the sketch's loop() a millisecond at a time
  // until `player` is done, for a minute at most.
  template <typename Loop, typename... Animations>
  static void RunUntilDone(Board& board, Player<Animations...> const& player,
                           Loop const& loop) {
    for (uint32_t ran{0u}; !player.IsDone() && (ran < 60000u); ran++) {
      board.Run(1u, loop);
    }
  }
};

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_BOARD_H_

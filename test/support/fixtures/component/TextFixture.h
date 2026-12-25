// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/component/TextTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_COMPONENT_TEXTFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_COMPONENT_TEXTFIXTURE_H_

#include <Arduino.h>
#include <Utl.h>
#include <stdint.h>
#include <utl/array.h>
#include <utl/attributes.h>
#include <utl/bit.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Player.h"
#include "ledcube/text/ArrivingText.h"
#include "ledcube/text/CirclingText.h"
#include "ledcube/text/CirclingTime.h"
#include "ledcube/text/FlyingText.h"
#include "ledcube/text/ScrollingText.h"
#include "ledcube/text/TimeOfDay.h"
#include "ledcube/text/TurningCharacters.h"
#include "test/support/board.h"
#include "test/support/frames.h"

namespace ledcube {

// A Player of the texts, as a sketch that plays one of them, or several in
// turn.
using TextPlayer = Player<ScrollingText, FlyingText, CirclingText, CirclingTime,
                          TurningCharacters, ArrivingText, RamScrollingText>;

// The texts examples/Texts plays, in its order.
enum class ExampleText : uint8_t {
  kScrolling,
  kFlying,
  kCircling,
  kTurning,
  kArriving
};

// What a cube shows at each of the first 40 steps of a text.
using Steps = utl::array<Frame, 40>;

class TextTest : public CleanBoard {
 protected:
  // The side faces, as masks, of the columns between their corners.
  static constexpr uint8_t kFront{0x01u};
  static constexpr uint8_t kLeft{0x02u};
  static constexpr uint8_t kBack{0x04u};
  static constexpr uint8_t kRight{0x08u};
  // The faces a pair of TurningCharacters stands on.
  static constexpr uint8_t kFrontAndBack{kFront | kBack};
  static constexpr uint8_t kLeftAndRight{kLeft | kRight};
  static constexpr utl::array<uint8_t, 4> kFaces{
      {kFront, kLeft, kBack, kRight}};

  /*
   * The loop() docs/effects.md gives ScrollingText, FlyingText, CirclingText,
   * TurningCharacters and ArrivingText: it starts `Text` of `args` on `player`
   * at the start and each time it is done, and updates it on the cube of
   * `board`.
   */
  template <typename Text, typename... Args>
  static auto StartingAnewOnceDone(Board& board, TextPlayer& player,
                                   Args... args) {
    return [&board, &player, args...](uint32_t now) {
      if (player.IsDone()) {
        player.Start<Text>(args...);
      }
      utl::Discard(player.Update(board.cube(), now));
    };
  }

  /*
   * The loop() of examples/Texts: at the start and each time a text is done, it
   * starts the text `next` names on `player`, each of `args`, and names the one
   * after it, and updates it on the cube of `board`.
   */
  template <typename... Args>
  static auto StartingTheNextOnceDone(Board& board, TextPlayer& player,
                                      ExampleText& next, Args... args) {
    return [&board, &player, &next, args...](uint32_t now) {
      if (player.IsDone()) {
        next = StartExampleText(player, next, args...);
      }
      utl::Discard(player.Update(board.cube(), now));
    };
  }

  // Runs `board` with `loop` until the text `player` plays is done and ten
  // steps of 100 ms into the next, and returns what the cube shows there.
  template <typename Loop>
  static Frame SeeTenStepsIntoTheNext(Board& board, TextPlayer const& player,
                                      Loop const& loop) {
    RunUntilDone(board, player, loop);
    board.Run(1050u, loop);
    return SeenOverARefresh(board, loop);
  }

  // What a board of its own shows ten steps of 100 ms into `Text` of an "A".
  template <typename Text>
  static Frame SeeTenStepsAlone() {
    Board board;
    Start(board);
    TextPlayer player;
    player.Start<Text>(F("A"), uint16_t{100u});
    return SeeAtStep(board, player, 100u, 10u);
  }

  // The loop() of examples/CirclingTime: as above, CirclingTime started with
  // `time` as it is then, which the sketch's clock sets.
  static auto StartingTheTimeAnewOnceDone(Board& board, TextPlayer& player,
                                          TimeOfDay const& time,
                                          uint16_t milliseconds_per_column) {
    return [&board, &player, &time, milliseconds_per_column](uint32_t now) {
      if (player.IsDone()) {
        player.Start<CirclingTime>(time, milliseconds_per_column);
      }
      utl::Discard(player.Update(board.cube(), now));
    };
  }

  // What the cube of `board` shows halfway through each of the first steps of
  // `player`, started at the time 0 with steps of `milliseconds_per_step`.
  static Steps SeeEachStep(Board& board, TextPlayer& player,
                           uint16_t milliseconds_per_step) {
    Steps steps{};
    for (uint32_t step{0u}; step < steps.size(); step++) {
      steps[step] = SeeAtStep(board, player, milliseconds_per_step, step + 1u);
    }
    return steps;
  }

  // The steps at which `a` and `b` show different voxels.
  static uint8_t CountStepsDiffering(Steps const& a, Steps const& b) {
    uint8_t differing{0u};
    for (size_t step{0u}; step < a.size(); step++) {
      bool const differs{CountDiffering(a[step], b[step]) != 0u};
      differing = static_cast<uint8_t>(differing + (differs ? 1u : 0u));
    }
    return differing;
  }

  // The side faces `frame` lights a voxel in between their corners.
  static uint8_t LitFaces(Frame const& frame) {
    uint8_t faces{0u};
    for (uint8_t i{1u}; i < kLastCoordinate; i++) {
      faces = utl::Bit<uint8_t>::Combine(faces, Lit(frame, 0u, i, kFront),
                                         Lit(frame, i, 0u, kLeft),
                                         Lit(frame, kLastCoordinate, i, kBack));
      faces = utl::Bit<uint8_t>::Combine(
          faces, Lit(frame, i, kLastCoordinate, kRight));
    }
    return faces;
  }

  /*
   * Plays `player` on `board` a refresh at a time until it is done, at most
   * `milliseconds`, and returns the side faces in the order the cube first
   * lit them, 0 after the last.
   */
  static utl::array<uint8_t, 4> FacesInTheOrderLit(Board& board,
                                                   TextPlayer& player,
                                                   uint32_t milliseconds) {
    utl::array<uint8_t, 4> order{{0u, 0u, 0u, 0u}};
    uint8_t seen{0u};
    uint8_t count{0u};
    for (uint32_t played{0u}; (played < milliseconds) && !player.IsDone();
         played += Board::kMillisecondsPerRefresh) {
      utl::Discard(board.Look());
      Play(board, player, Board::kMillisecondsPerRefresh);
      uint8_t const lit{LitFaces(board.Look())};
      for (uint8_t const face : kFaces) {
        bool const lit_now{utl::Bit<uint8_t>::ReadBitGroup(lit, face) != 0u};
        bool const lit_before{utl::Bit<uint8_t>::ReadBitGroup(seen, face) !=
                              0u};
        if (lit_now && !lit_before && (count < order.size())) {
          order[count] = face;
          count++;
          seen = utl::Bit<uint8_t>::Combine(seen, face);
        }
      }
    }
    return order;
  }

 private:
  // Starts `text` of `args` on `player`, and returns the one after it.
  template <typename... Args>
  static ExampleText StartExampleText(TextPlayer& player, ExampleText text,
                                      Args... args) {
    ExampleText next{ExampleText::kScrolling};
    switch (text) {
      case ExampleText::kScrolling:
        player.Start<ScrollingText>(args...);
        next = ExampleText::kFlying;
        break;
      case ExampleText::kFlying:
        player.Start<FlyingText>(args...);
        next = ExampleText::kCircling;
        break;
      case ExampleText::kCircling:
        player.Start<CirclingText>(args...);
        next = ExampleText::kTurning;
        break;
      case ExampleText::kTurning:
        player.Start<TurningCharacters>(args...);
        next = ExampleText::kArriving;
        break;
      case ExampleText::kArriving:
        player.Start<ArrivingText>(args...);
        next = ExampleText::kScrolling;
        break;
    }
    return next;
  }

  // `face` if the column at `x` and `y` of `frame` lights a voxel, else 0.
  static uint8_t Lit(Frame const& frame, uint8_t x, uint8_t y, uint8_t face) {
    return (GlyphColumnAt(frame, x, y) != 0u) ? face : 0u;
  }
};

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_COMPONENT_TEXTFIXTURE_H_

// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*
 * A sketch that plays a text by a Player: docs/effects.md's "Text", with
 * ScrollingText, FlyingText, CirclingText, CirclingTime, TurningCharacters and
 * ArrivingText, each alone, and one after another as examples/Texts plays them.
 */

#include <Arduino.h>
#include <gtest/gtest.h>
#include <stdint.h>
#include <utl/array.h>
#include <utl/string_view.h>

#include "ledcube/Frame.h"
#include "ledcube/text/ArrivingText.h"
#include "ledcube/text/CirclingText.h"
#include "ledcube/text/CirclingTime.h"
#include "ledcube/text/FlyingText.h"
#include "ledcube/text/ScrollingText.h"
#include "ledcube/text/TimeOfDay.h"
#include "ledcube/text/TurningCharacters.h"
#include "test/support/board.h"
#include "test/support/fixtures/component/TextFixture.h"
#include "test/support/frames.h"

namespace ledcube {
namespace {

/*!
 * Test that ScrollingText, on an "A", whose 4 columns are 0x7E, 0x11, 0x11
 * and 0x7E, the top pixel as bit 0, comes in at the right of the front face.
 *
 * - After its first step the front face shows the glyph's first column at
 *   y 7, the right, and nothing else.
 * - After its fourth it shows the whole glyph at y 4 to 7, and no other
 *   plane along x a voxel.
 */
TEST_F(TextTest, ScrollsInAtTheRightOfTheFrontFace) {
  Board board;
  Start(board);
  TextPlayer player;
  player.Start<ScrollingText>(F("A"), uint16_t{100u});

  Frame const first{SeeAtStep(board, player, 100u, 1u)};
  Frame const fourth{SeeAtStep(board, player, 100u, 4u)};

  EXPECT_EQ(GlyphColumnAt(first, 0u, 7u), 0x7Eu);
  EXPECT_EQ(GlyphColumnAt(first, 0u, 6u), 0x00u);
  EXPECT_EQ(LitPlanesAlongX(first), 0x01u);
  EXPECT_EQ(GlyphColumnAt(fourth, 0u, 4u), 0x7Eu);
  EXPECT_EQ(GlyphColumnAt(fourth, 0u, 5u), 0x11u);
  EXPECT_EQ(GlyphColumnAt(fourth, 0u, 6u), 0x11u);
  EXPECT_EQ(GlyphColumnAt(fourth, 0u, 7u), 0x7Eu);
  EXPECT_EQ(LitPlanesAlongX(fourth), 0x01u);
}

/*!
 * Test that ScrollingText, on an "A" of 4 columns and its dark one after, is
 * done once it has left the front face, not before.
 *
 * - After its 11th step the glyph's last column, 0x7E, is left at y 0.
 * - After the 13th the face is dark and the text done.
 */
TEST_F(TextTest, IsDoneOnceTheTextHasLeftTheFrontFace) {
  Board board;
  Start(board);
  TextPlayer player;
  player.Start<ScrollingText>(F("A"), uint16_t{100u});

  Frame const leaving{SeeAtStep(board, player, 100u, 11u)};
  bool const done_leaving{player.IsDone()};
  Frame const left{SeeAtStep(board, player, 100u, 13u)};

  EXPECT_EQ(GlyphColumnAt(leaving, 0u, 0u), 0x7Eu);
  EXPECT_FALSE(done_leaving);
  EXPECT_EQ(CountLit(left), 0u);
  EXPECT_TRUE(player.IsDone());
}

/*!
 * Test that RamScrollingText runs a text the sketch keeps in RAM as one in
 * flash: four steps in, "A" lies whole at y 4 to 7 of the front face.
 */
TEST_F(TextTest, ScrollsInATextInRam) {
  Board board;
  Start(board);
  char const message[] = "A";
  TextPlayer player;
  player.Start<RamScrollingText>(utl::string_view{message}, uint16_t{100u});

  Frame const fourth{SeeAtStep(board, player, 100u, 4u)};

  EXPECT_EQ(GlyphColumnAt(fourth, 0u, 4u), 0x7Eu);
  EXPECT_EQ(GlyphColumnAt(fourth, 0u, 5u), 0x11u);
  EXPECT_EQ(GlyphColumnAt(fourth, 0u, 6u), 0x11u);
  EXPECT_EQ(GlyphColumnAt(fourth, 0u, 7u), 0x7Eu);
  EXPECT_EQ(LitPlanesAlongX(fourth), 0x01u);
}

/*!
 * Test that docs/effects.md's loop() of ScrollingText, which starts the text
 * anew once it is done, shows in its second run what it showed in its first.
 *
 * - Four steps into its second run the cube shows what it showed four steps
 *   into its first.
 */
TEST_F(TextTest, ScrollsInAgainOnceStartedAnewAsTheReadmeDoes) {
  Board board;
  Start(board);
  TextPlayer player;
  auto const loop{StartingAnewOnceDone<ScrollingText>(board, player, F("A"),
                                                      uint16_t{100u})};

  board.Run(450u, loop);
  Frame const first_run{SeenOverARefresh(board, loop)};
  RunUntilDone(board, player, loop);
  board.Run(450u, loop);
  Frame const second_run{SeenOverARefresh(board, loop)};

  EXPECT_GT(CountLit(first_run), 0u);
  EXPECT_EQ(CountDiffering(first_run, second_run), 0u);
}

/*!
 * Test that FlyingText on "AB", whose "A" has the columns 0x7E, 0x11, 0x11
 * and 0x7E, flies each character from the back plane to the front.
 *
 * - Before its first step the "A" is in the back plane, x 7, alone.
 * - After its 6th it is in the plane behind the front.
 * - From its 7th to its 14th it holds at the front, in the middle of it.
 * - After its 15th the "B" is in the back plane.
 */
TEST_F(TextTest, FliesEachCharacterFromTheBackToTheFront) {
  Board board;
  Start(board);
  TextPlayer player;
  player.Start<FlyingText>(F("AB"), uint16_t{100u});

  Frame const appeared{SeeAtStep(board, player, 100u, 0u)};
  Frame const behind_the_front{SeeAtStep(board, player, 100u, 6u)};
  Frame const arrived{SeeAtStep(board, player, 100u, 7u)};
  Frame const held{SeeAtStep(board, player, 100u, 14u)};
  Frame const next{SeeAtStep(board, player, 100u, 15u)};

  EXPECT_EQ(LitPlanesAlongX(appeared), 0x80u);
  EXPECT_EQ(LitPlanesAlongX(behind_the_front), 0x02u);
  EXPECT_EQ(LitPlanesAlongX(arrived), 0x01u);
  EXPECT_EQ(GlyphColumnAt(arrived, 0u, 2u), 0x7Eu);
  EXPECT_EQ(GlyphColumnAt(arrived, 0u, 3u), 0x11u);
  EXPECT_EQ(GlyphColumnAt(arrived, 0u, 4u), 0x11u);
  EXPECT_EQ(GlyphColumnAt(arrived, 0u, 5u), 0x7Eu);
  EXPECT_EQ(CountDiffering(arrived, held), 0u);
  EXPECT_EQ(LitPlanesAlongX(next), 0x80u);
  EXPECT_GT(CountDiffering(appeared, next), 0u);
}

/*!
 * Test that FlyingText on "AB" is done once its last character has held at
 * the front, not before.
 *
 * - After its 29th step, the last of the 8 it holds, the "B" is still at
 *   the front.
 * - After its 30th the cube is dark and the text done.
 */
TEST_F(TextTest, IsDoneOnceTheLastCharacterHasHeld) {
  Board board;
  Start(board);
  TextPlayer player;
  player.Start<FlyingText>(F("AB"), uint16_t{100u});

  Frame const holding{SeeAtStep(board, player, 100u, 29u)};
  bool const done_holding{player.IsDone()};
  Frame const over{SeeAtStep(board, player, 100u, 30u)};

  EXPECT_EQ(LitPlanesAlongX(holding), 0x01u);
  EXPECT_FALSE(done_holding);
  EXPECT_EQ(CountLit(over), 0u);
  EXPECT_TRUE(player.IsDone());
}

/*!
 * Test that docs/effects.md's loop() of FlyingText, which starts the text anew
 * once it is done, shows in its second run what it showed in its first.
 *
 * - Four steps into its second run the cube shows what it showed four steps
 *   into its first.
 */
TEST_F(TextTest, FliesInAgainOnceStartedAnewAsTheReadmeDoes) {
  Board board;
  Start(board);
  TextPlayer player;
  auto const loop{
      StartingAnewOnceDone<FlyingText>(board, player, F("A"), uint16_t{100u})};

  board.Run(450u, loop);
  Frame const first_run{SeenOverARefresh(board, loop)};
  RunUntilDone(board, player, loop);
  board.Run(450u, loop);
  Frame const second_run{SeenOverARefresh(board, loop)};

  EXPECT_GT(CountLit(first_run), 0u);
  EXPECT_EQ(CountDiffering(first_run, second_run), 0u);
}

/*!
 * Test that CirclingText on an "A" lights the side faces in the order it
 * runs round them, the front, the left, the back and the right, and is done
 * once it has gone round.
 */
TEST_F(TextTest, RunsRoundTheSideFacesInTurn) {
  Board board;
  Start(board);
  TextPlayer player;
  player.Start<CirclingText>(F("A"), uint16_t{10u});

  utl::array<uint8_t, 4> const order{FacesInTheOrderLit(board, player, 2000u)};

  EXPECT_EQ(order[0], kFront);
  EXPECT_EQ(order[1], kLeft);
  EXPECT_EQ(order[2], kBack);
  EXPECT_EQ(order[3], kRight);
  EXPECT_TRUE(player.IsDone());
}

/*!
 * Test that docs/effects.md's loop() of CirclingText, which starts the text
 * anew once it is done, shows in its second run what it showed in its first.
 *
 * - Four steps into its second run the cube shows what it showed four steps
 *   into its first.
 */
TEST_F(TextTest, RunsRoundAgainOnceStartedAnewAsTheReadmeDoes) {
  Board board;
  Start(board);
  TextPlayer player;
  auto const loop{StartingAnewOnceDone<CirclingText>(board, player, F("A"),
                                                     uint16_t{100u})};

  board.Run(450u, loop);
  Frame const first_run{SeenOverARefresh(board, loop)};
  RunUntilDone(board, player, loop);
  board.Run(450u, loop);
  Frame const second_run{SeenOverARefresh(board, loop)};

  EXPECT_GT(CountLit(first_run), 0u);
  EXPECT_EQ(CountDiffering(first_run, second_run), 0u);
}

/*!
 * Test that CirclingTime on 9:05 shows what CirclingText shows of "09:05",
 * the one played first, then the other, each on a board of its own: at each
 * of their first 40 steps the two cubes show the same, a text lit.
 */
TEST_F(TextTest, RunsATimeAsItsHoursAndMinutesWithLeadingZeros) {
  Board time_board;
  TextPlayer time;
  Board text_board;
  TextPlayer text;

  Start(time_board);
  time.Start<CirclingTime>(TimeOfDay{9u, 5u}, uint16_t{100u});
  Steps const of_time{SeeEachStep(time_board, time, 100u)};
  Start(text_board);
  text.Start<CirclingText>(F("09:05"), uint16_t{100u});
  Steps const of_text{SeeEachStep(text_board, text, 100u)};

  EXPECT_GT(CountLit(of_text[20]), 0u);
  EXPECT_EQ(CountStepsDiffering(of_time, of_text), 0u);
}

/*!
 * Test that CirclingTime on 24:00, a time beyond the day, shows what
 * CirclingText shows of "--:--", the one played first, then the other, each
 * on a board of its own: at each of their first 40 steps the two cubes show
 * the same, a text lit.
 */
TEST_F(TextTest, RunsATimeBeyondTheDayAsDashes) {
  Board time_board;
  TextPlayer time;
  Board text_board;
  TextPlayer text;

  Start(time_board);
  time.Start<CirclingTime>(TimeOfDay{24u, 0u}, uint16_t{100u});
  Steps const of_time{SeeEachStep(time_board, time, 100u)};
  Start(text_board);
  text.Start<CirclingText>(F("--:--"), uint16_t{100u});
  Steps const of_text{SeeEachStep(text_board, text, 100u)};

  EXPECT_GT(CountLit(of_text[20]), 0u);
  EXPECT_EQ(CountStepsDiffering(of_time, of_text), 0u);
}

/*!
 * Test that the loop() of examples/CirclingTime, which starts the time anew
 * once it is done, circles in each run the time its clock has then.
 *
 * - The first run circles 12:00; before the second the clock turns to 12:01.
 * - 24 steps into the second run, the last digit on the belt, the cube shows
 *   what CirclingText shows of "12:01" there, and not what the first run
 *   showed.
 */
TEST_F(TextTest, RunsTheTimeOfThenOnceStartedAnewAsTheExampleDoes) {
  Board text_board;
  Start(text_board);
  TextPlayer text;
  text.Start<CirclingText>(F("12:01"), uint16_t{100u});
  Frame const of_text{SeeAtStep(text_board, text, 100u, 24u)};
  Board board;
  Start(board);
  TextPlayer player;
  TimeOfDay time{12u, 0u};
  auto const loop{StartingTheTimeAnewOnceDone(board, player, time, 100u)};

  board.Run(2450u, loop);
  Frame const first_run{SeenOverARefresh(board, loop)};
  RunUntilDone(board, player, loop);
  time = TimeOfDay{12u, 1u};
  board.Run(2450u, loop);
  Frame const second_run{SeenOverARefresh(board, loop)};

  EXPECT_EQ(CountDiffering(second_run, of_text), 0u);
  EXPECT_GT(CountDiffering(first_run, second_run), 0u);
}

/*!
 * Test that TurningCharacters on "AB" shows the pair on opposite faces and
 * turns it a quarter at a time, and is done after its round.
 *
 * - Before its first step "A" stands on the front and "B" on the back.
 * - After its 14th, a quarter on, they stand on the left and the right.
 * - After its 28th, a half on, they stand on the back and the front.
 * - After its 56th, a round on, the cube is dark and the text done.
 */
TEST_F(TextTest, TurnsAPairOnOppositeFacesAQuarterAtATime) {
  Board board;
  Start(board);
  TextPlayer player;
  player.Start<TurningCharacters>(F("AB"), uint16_t{100u});

  Frame const start{SeeAtStep(board, player, 100u, 0u)};
  Frame const quarter{SeeAtStep(board, player, 100u, 14u)};
  Frame const half{SeeAtStep(board, player, 100u, 28u)};
  Frame const round{SeeAtStep(board, player, 100u, 56u)};

  EXPECT_EQ(LitFaces(start), kFrontAndBack);
  EXPECT_EQ(GlyphColumnAt(start, 0u, 2u), 0x7Eu);
  EXPECT_EQ(GlyphColumnAt(start, 0u, 3u), 0x11u);
  EXPECT_EQ(LitFaces(quarter), kLeftAndRight);
  EXPECT_EQ(LitFaces(half), kFrontAndBack);
  EXPECT_GT(CountDiffering(start, half), 0u);
  EXPECT_EQ(CountLit(round), 0u);
  EXPECT_TRUE(player.IsDone());
}

/*!
 * Test that docs/effects.md's loop() of TurningCharacters, which starts the
 * text anew once it is done, shows in its second run what it showed in its
 * first.
 *
 * - Four steps into its second run the cube shows what it showed four steps
 *   into its first.
 */
TEST_F(TextTest, TurnsAgainOnceStartedAnewAsTheReadmeDoes) {
  Board board;
  Start(board);
  TextPlayer player;
  auto const loop{StartingAnewOnceDone<TurningCharacters>(
      board, player, F("AB"), uint16_t{100u})};

  board.Run(450u, loop);
  Frame const first_run{SeenOverARefresh(board, loop)};
  RunUntilDone(board, player, loop);
  board.Run(450u, loop);
  Frame const second_run{SeenOverARefresh(board, loop)};

  EXPECT_GT(CountLit(first_run), 0u);
  EXPECT_EQ(CountDiffering(first_run, second_run), 0u);
}

/*!
 * Test that ArrivingText on "AB", whose "A" has the columns 0x7E, 0x11, 0x11
 * and 0x7E, brings each character in at the left, round onto the back, to
 * the front, and flashes it there.
 *
 * - Before its first step a column is lit at the corner of the front and the
 *   left, which no side face counts between its corners.
 * - After its 12th "A" stands in the middle of the back, the plane x 7 alone.
 * - After its 19th it stands at the front, in the middle of it.
 * - After its 20th the cube is dark, the first flash; after its 21st it is lit
 *   again.
 * - After its 26th "B" comes in at the corner.
 */
TEST_F(TextTest, BringsEachCharacterInRoundTheLeftToTheFront) {
  Board board;
  Start(board);
  TextPlayer player;
  player.Start<ArrivingText>(F("AB"), uint16_t{100u});

  Frame const coming_in{SeeAtStep(board, player, 100u, 0u)};
  Frame const at_the_back{SeeAtStep(board, player, 100u, 12u)};
  Frame const at_the_front{SeeAtStep(board, player, 100u, 19u)};
  Frame const flash_dark{SeeAtStep(board, player, 100u, 20u)};
  Frame const flash_lit{SeeAtStep(board, player, 100u, 21u)};
  Frame const next{SeeAtStep(board, player, 100u, 26u)};

  EXPECT_EQ(LitFaces(coming_in), 0u);
  EXPECT_GT(CountLit(coming_in), 0u);
  EXPECT_EQ(LitPlanesAlongX(at_the_back), 0x80u);
  EXPECT_EQ(LitPlanesAlongX(at_the_front), 0x01u);
  EXPECT_EQ(GlyphColumnAt(at_the_front, 0u, 2u), 0x7Eu);
  EXPECT_EQ(GlyphColumnAt(at_the_front, 0u, 3u), 0x11u);
  EXPECT_EQ(CountLit(flash_dark), 0u);
  EXPECT_EQ(CountDiffering(at_the_front, flash_lit), 0u);
  EXPECT_EQ(LitFaces(next), 0u);
  EXPECT_GT(CountDiffering(coming_in, next), 0u);
}

/*!
 * Test that docs/effects.md's loop() of ArrivingText, which starts the text
 * anew once it is done, shows in its second run what it showed in its first.
 *
 * - Four steps into its second run the cube shows what it showed four steps
 *   into its first.
 */
TEST_F(TextTest, ArrivesAgainOnceStartedAnewAsTheReadmeDoes) {
  Board board;
  Start(board);
  TextPlayer player;
  auto const loop{StartingAnewOnceDone<ArrivingText>(board, player, F("A"),
                                                     uint16_t{100u})};

  board.Run(450u, loop);
  Frame const first_run{SeenOverARefresh(board, loop)};
  RunUntilDone(board, player, loop);
  board.Run(450u, loop);
  Frame const second_run{SeenOverARefresh(board, loop)};

  EXPECT_GT(CountLit(first_run), 0u);
  EXPECT_EQ(CountDiffering(first_run, second_run), 0u);
}

/*!
 * Test that the loop() of examples/Texts plays its five texts in turn, each
 * once it finds the one before done, and the first again after the last.
 *
 * - Ten steps into each, where all five show an "A" at another place or turned
 *   another way, the cube shows what it shows of that text played alone.
 */
TEST_F(TextTest, PlaysTheFiveTextsInTurnAsTheExampleDoes) {
  Board board;
  Start(board);
  TextPlayer player;
  ExampleText next{ExampleText::kScrolling};
  auto const loop{
      StartingTheNextOnceDone(board, player, next, F("A"), uint16_t{100u})};

  Frame const scrolling{SeeTenStepsIntoTheNext(board, player, loop)};
  Frame const flying{SeeTenStepsIntoTheNext(board, player, loop)};
  Frame const circling{SeeTenStepsIntoTheNext(board, player, loop)};
  Frame const turning{SeeTenStepsIntoTheNext(board, player, loop)};
  Frame const arriving{SeeTenStepsIntoTheNext(board, player, loop)};
  Frame const scrolling_again{SeeTenStepsIntoTheNext(board, player, loop)};

  EXPECT_EQ(CountDiffering(scrolling, SeeTenStepsAlone<ScrollingText>()), 0u);
  EXPECT_EQ(CountDiffering(flying, SeeTenStepsAlone<FlyingText>()), 0u);
  EXPECT_EQ(CountDiffering(circling, SeeTenStepsAlone<CirclingText>()), 0u);
  EXPECT_EQ(CountDiffering(turning, SeeTenStepsAlone<TurningCharacters>()), 0u);
  EXPECT_EQ(CountDiffering(arriving, SeeTenStepsAlone<ArrivingText>()), 0u);
  EXPECT_EQ(CountDiffering(scrolling_again, scrolling), 0u);
  // Else one text could stand for the next.
  EXPECT_GT(CountDiffering(scrolling, flying), 0u);
  EXPECT_GT(CountDiffering(flying, circling), 0u);
  EXPECT_GT(CountDiffering(circling, turning), 0u);
  EXPECT_GT(CountDiffering(turning, arriving), 0u);
  EXPECT_GT(CountDiffering(arriving, scrolling), 0u);
}

}  // namespace
}  // namespace ledcube

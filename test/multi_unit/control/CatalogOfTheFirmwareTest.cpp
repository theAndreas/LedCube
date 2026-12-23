// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include <gtest/gtest.h>
#include <stdint.h>

#include <string>

#include "extras/control/board/SimulatedBoard.h"
#include "extras/control/messages/message_catalog.h"
#include "test/support/fixtures/multi_unit/control/CatalogOfTheFirmwareFixture.h"

namespace control {
namespace {

/*!
 * Test that the catalog sends the letters the firmware takes, no more and no
 * less, and knows each the firmware answers.
 */
TEST_P(CatalogLettersTest, HasTheLettersOfTheFirmware) {
  LettersCase const& sample{GetParam()};
  SimulatedBoard board;
  board.Begin(1u);

  EXPECT_EQ(LettersTaken(board, sample.message), sample.taken);
  EXPECT_EQ(LettersSent(sample.message), sample.taken);
  EXPECT_EQ(LettersAnswered(board.Send(std::to_string(sample.message))),
            sample.answered);
  EXPECT_TRUE(HasEach(sample.message, sample.answered));
}

INSTANTIATE_TEST_SUITE_P(
    Messages, CatalogLettersTest,
    ::testing::Values(LettersCase{"Action", 1u, "A", "R"},
                      LettersCase{"Brightness", 2u, "B", "B"},
                      LettersCase{"Effect", 3u, "ES", "ES"},
                      LettersCase{"Playlist", 4u, "AM", "AM"},
                      LettersCase{"Text", 5u, "KST", "KST"},
                      LettersCase{"Voxel", 6u, "LXYZ", "XYZL"},
                      LettersCase{"Time", 7u, "HM", "HM"},
                      LettersCase{"Status", 8u, "", "VUF"}),
    NameOfCase<LettersCase>);

/*!
 * Test that the firmware takes the least and the greatest value the catalog
 * gives an option, and refuses one more as out of range.
 */
TEST_P(CatalogBoundsTest, HasTheBoundsOfTheFirmware) {
  NumberCase const& sample{GetParam()};
  Option const* const option{message_catalog::FindOption(
      *message_catalog::FindMessage(sample.message), sample.letter)};
  ASSERT_NE(option, nullptr);
  SimulatedBoard board;
  board.Begin(1u);

  EXPECT_TRUE(IsTaken(board, sample, option->minimum));
  EXPECT_TRUE(IsTaken(board, sample, option->maximum));
  EXPECT_TRUE(IsRefused(board, sample, option->maximum + 1u, '4'));
}

INSTANTIATE_TEST_SUITE_P(
    Options, CatalogBoundsTest,
    ::testing::Values(
        NumberCase{"Action", 1u, 'A'}, NumberCase{"Brightness", 2u, 'B'},
        NumberCase{"Effect", 3u, 'E'}, NumberCase{"SpeedOfAnEffect", 3u, 'S'},
        NumberCase{"Playlist", 4u, 'A'}, NumberCase{"Order", 4u, 'M'},
        NumberCase{"KindOfText", 5u, 'K'}, NumberCase{"SpeedOfAText", 5u, 'S'},
        NumberCase{"VoxelX", 6u, 'X'}, NumberCase{"VoxelY", 6u, 'Y'},
        NumberCase{"VoxelZ", 6u, 'Z'}, NumberCase{"VoxelLit", 6u, 'L'},
        NumberCase{"Hour", 7u, 'H'}, NumberCase{"Minute", 7u, 'M'}),
    NameOfCase<NumberCase>);

/*!
 * Test that the firmware has no action below the first of the catalog, the one
 * option whose least value is not 0.
 */
TEST_F(CatalogOfTheFirmwareTest, StartsTheActionsWhereTheFirmwareDoes) {
  SimulatedBoard board;
  board.Begin(1u);

  EXPECT_TRUE(IsRefused(board, NumberCase{"Action", 1u, 'A'}, 0u, '4'));
}

/*!
 * Test that each effect of the firmware is named after its class, at its
 * number.
 */
TEST_F(CatalogOfTheFirmwareTest, NamesEachEffectAfterItsClass) {
  EXPECT_EQ(NamesOf(3u, 'E'), LabelsOfTheFirmware());
}

/*!
 * Test that the names of the other values stand in the order
 * docs/serial-commands.md gives their numbers.
 */
TEST_F(CatalogOfTheFirmwareTest, NamesTheValuesInTheOrderOfTheirNumbers) {
  EXPECT_EQ(NamesOf(1u, 'A'),
            (Labels{"Start", "Stop", "Next", "Clear", "Save"}));
  EXPECT_EQ(NamesOf(1u, 'R'), (Labels{"Off", "On"}));
  EXPECT_EQ(NamesOf(4u, 'A'), (Labels{"Effect alone", "Shown"}));
  EXPECT_EQ(NamesOf(4u, 'M'), (Labels{"In order", "Shuffled"}));
  EXPECT_EQ(NamesOf(5u, 'K'),
            (Labels{"Scrolling", "Flying", "Circling", "Turning", "Arriving"}));
  EXPECT_EQ(NamesOf(6u, 'L'), (Labels{"Dark", "Lit"}));
}

}  // namespace
}  // namespace control

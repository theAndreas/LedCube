// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "extras/control/messages/message_catalog.h"

#include <gtest/gtest.h>

#include "extras/firmware/src/Messages.h"
#include "extras/firmware/src/Settings.h"
#include "test/support/fixtures/unit/control/messages/message_catalog_fixture.h"

namespace control {
namespace {

/*!
 * Test that the catalog holds the eight messages of the firmware, by their
 * numbers from 1 to 8.
 */
TEST(MessageCatalogTest, HoldsTheMessagesOfTheFirmware) {
  EXPECT_EQ(NumbersOf(message_catalog::Messages()),
            (Numbers{firmware::kActionMessage, firmware::kBrightnessMessage,
                     firmware::kEffectMessage, firmware::kPlaylistMessage,
                     firmware::kTextMessage, firmware::kVoxelMessage,
                     firmware::kTimeMessage, firmware::kStatusMessage}));
}

/*!
 * Test that no message has more options than kMostOptions, and the voxel's
 * as many.
 */
TEST(MessageCatalogTest, GivesTheMostOptionsOfAMessage) {
  EXPECT_EQ(MostOptionsOf(message_catalog::Messages()),
            message_catalog::kMostOptions);
}

/*!
 * Test that message 3 is found by its number, as the effect.
 */
TEST(MessageCatalogTest, FindsAMessageByItsNumber) {
  Message const* const found{message_catalog::FindMessage(3u)};

  ASSERT_NE(found, nullptr);
  EXPECT_EQ(found->label, "Effect");
}

/*!
 * Test that no message is found below the first number and above the last.
 */
TEST(MessageCatalogTest, FindsNoMessageOfANumberBeyondThem) {
  EXPECT_EQ(message_catalog::FindMessage(0u), nullptr);
  EXPECT_EQ(message_catalog::FindMessage(9u), nullptr);
}

/*!
 * Test that the options of the voxel are found by their letters, in the
 * order the firmware answers them.
 */
TEST(MessageCatalogTest, GivesTheOptionsOfAMessageInTheOrderOfTheAnswer) {
  Message const& voxel{*message_catalog::FindMessage(6u)};

  EXPECT_EQ(LettersOf(voxel), "XYZL");
}

/*!
 * Test that an option is found by its letter, the speed of an effect.
 */
TEST(MessageCatalogTest, FindsAnOptionByItsLetter) {
  Message const& effect{*message_catalog::FindMessage(3u)};

  Option const* const found{message_catalog::FindOption(effect, 'S')};

  ASSERT_NE(found, nullptr);
  EXPECT_EQ(found->label, "Milliseconds per step");
  EXPECT_EQ(found->maximum, 65535u);
}

/*!
 * Test that a letter the message has no option of finds none.
 */
TEST(MessageCatalogTest, FindsNoOptionOfALetterTheMessageLacks) {
  Message const& effect{*message_catalog::FindMessage(3u)};

  EXPECT_EQ(message_catalog::FindOption(effect, 'Q'), nullptr);
}

/*!
 * Test that a value is named from the least of its option, the action 2 as
 * the second.
 */
TEST(MessageCatalogTest, FindsTheNameOfAValue) {
  Option const& action{
      *message_catalog::FindOption(*message_catalog::FindMessage(1u), 'A')};

  EXPECT_EQ(message_catalog::FindValueName(action, "2"), "Stop");
}

/*!
 * Test that a value below the least, above the greatest and not a number has
 * no name.
 */
TEST(MessageCatalogTest, FindsNoNameOfAValueBeyondThem) {
  Option const& action{
      *message_catalog::FindOption(*message_catalog::FindMessage(1u), 'A')};

  EXPECT_EQ(message_catalog::FindValueName(action, "0"), "");
  EXPECT_EQ(message_catalog::FindValueName(action, "6"), "");
  EXPECT_EQ(message_catalog::FindValueName(action, "70000"), "");
  EXPECT_EQ(message_catalog::FindValueName(action, "2x"), "");
  EXPECT_EQ(message_catalog::FindValueName(action, ""), "");
}

/*!
 * Test that the effect is named by one name for each effect of the firmware,
 * the first, the last and one between in the places examples/Effects gives
 * them.
 */
TEST(MessageCatalogTest, NamesEachEffectOfTheFirmware) {
  Option const& effect{EffectOption()};

  EXPECT_EQ(effect.value_names.size(), firmware::kEffects);
  EXPECT_EQ(effect.maximum, 167u);
  EXPECT_EQ(effect.value_names[0], "Sine wave");
  EXPECT_EQ(effect.value_names[37], "Spinning slab");
  EXPECT_EQ(effect.value_names[167], "Cell division");
}

/*!
 * Test that the effects after the Hilbert curve are named in the order of
 * examples/Effects, each at its own number, so that no two are swapped.
 */
TEST(MessageCatalogTest, NamesTheLastEffectsInTheirOrder) {
  Option const& effect{EffectOption()};

  EXPECT_EQ(effect.value_names[65], "Hilbert curve");
  EXPECT_EQ(effect.value_names[66], "Fireworks");
  EXPECT_EQ(effect.value_names[67], "Snake");
  EXPECT_EQ(effect.value_names[68], "Metaballs");
  EXPECT_EQ(effect.value_names[69], "Starfield");
  EXPECT_EQ(effect.value_names[70], "Orbiting balls");
  EXPECT_EQ(effect.value_names[71], "Twisting surface");
  EXPECT_EQ(effect.value_names[72], "Sorted columns");
  EXPECT_EQ(effect.value_names[74], "Bird");
  EXPECT_EQ(effect.value_names[75], "Crystal");
  EXPECT_EQ(effect.value_names[76], "Jellyfish");
  EXPECT_EQ(effect.value_names[77], "Pipes");
  EXPECT_EQ(effect.value_names[78], "Life in space");
  EXPECT_EQ(effect.value_names[79], "Plasma");
  EXPECT_EQ(effect.value_names[80], "Gyroid");
  EXPECT_EQ(effect.value_names[81], "Flower");
  EXPECT_EQ(effect.value_names[82], "Sandpile");
  EXPECT_EQ(effect.value_names[83], "Torus knot");
  EXPECT_EQ(effect.value_names[84], "Water surface");
  EXPECT_EQ(effect.value_names[85], "Maze");
  EXPECT_EQ(effect.value_names[86], "Snakes");
  EXPECT_EQ(effect.value_names[87], "Tesseract");
  EXPECT_EQ(effect.value_names[88], "Black hole");
  EXPECT_EQ(effect.value_names[89], "Volcano");
  EXPECT_EQ(effect.value_names[90], "Aquarium");
  EXPECT_EQ(effect.value_names[91], "Morphing solids");
  EXPECT_EQ(effect.value_names[92], "Marble run");
  EXPECT_EQ(effect.value_names[93], "Roller coaster");
  EXPECT_EQ(effect.value_names[94], "Dominoes");
  EXPECT_EQ(effect.value_names[95], "Beating heart");
  EXPECT_EQ(effect.value_names[96], "Tunnel");
  EXPECT_EQ(effect.value_names[97], "Space invaders");
  EXPECT_EQ(effect.value_names[98], "Langtons ant");
  EXPECT_EQ(effect.value_names[99], "Butterfly");
  EXPECT_EQ(effect.value_names[100], "Galaxy");
  EXPECT_EQ(effect.value_names[101], "Lorenz attractor");
  EXPECT_EQ(effect.value_names[102], "Sloshing water");
  EXPECT_EQ(effect.value_names[103], "Fireflies");
  EXPECT_EQ(effect.value_names[104], "Double pendulum");
  EXPECT_EQ(effect.value_names[105], "Rocket launch");
  EXPECT_EQ(effect.value_names[106], "Spinning top");
  EXPECT_EQ(effect.value_names[107], "Forest fire");
  EXPECT_EQ(effect.value_names[108], "Dandelion");
  EXPECT_EQ(effect.value_names[109], "Ferris wheel");
  EXPECT_EQ(effect.value_names[110], "Moebius strip");
  EXPECT_EQ(effect.value_names[111], "Ising model");
  EXPECT_EQ(effect.value_names[112], "Rolling cube");
  EXPECT_EQ(effect.value_names[113], "Vibrating plate");
  EXPECT_EQ(effect.value_names[114], "Inchworm");
  EXPECT_EQ(effect.value_names[115], "Dna");
  EXPECT_EQ(effect.value_names[116], "Wind turbine");
  EXPECT_EQ(effect.value_names[117], "Carousel");
  EXPECT_EQ(effect.value_names[118], "Spring");
  EXPECT_EQ(effect.value_names[119], "Umbrella");
  EXPECT_EQ(effect.value_names[120], "Sailboat");
  EXPECT_EQ(effect.value_names[121], "Hot air balloon");
  EXPECT_EQ(effect.value_names[122], "Lighthouse");
  EXPECT_EQ(effect.value_names[123], "Flag");
  EXPECT_EQ(effect.value_names[124], "Crane");
  EXPECT_EQ(effect.value_names[125], "Candle");
  EXPECT_EQ(effect.value_names[126], "Saturn");
  EXPECT_EQ(effect.value_names[127], "Spider");
  EXPECT_EQ(effect.value_names[128], "Trampoline");
  EXPECT_EQ(effect.value_names[129], "Seasons");
  EXPECT_EQ(effect.value_names[130], "Gyroscope");
  EXPECT_EQ(effect.value_names[131], "Pumpjack");
  EXPECT_EQ(effect.value_names[132], "Staircase");
  EXPECT_EQ(effect.value_names[133], "Kite");
  EXPECT_EQ(effect.value_names[134], "Water wheel");
  EXPECT_EQ(effect.value_names[135], "Slinky");
  EXPECT_EQ(effect.value_names[136], "Hanoi towers");
  EXPECT_EQ(effect.value_names[137], "Moon phases");
  EXPECT_EQ(effect.value_names[138], "Helicopter");
  EXPECT_EQ(effect.value_names[139], "Northern lights");
  EXPECT_EQ(effect.value_names[140], "Yo yo");
  EXPECT_EQ(effect.value_names[141], "Metronome");
  EXPECT_EQ(effect.value_names[142], "Submarine");
  EXPECT_EQ(effect.value_names[143], "Well");
  EXPECT_EQ(effect.value_names[144], "Frog");
  EXPECT_EQ(effect.value_names[145], "Menger sponge");
  EXPECT_EQ(effect.value_names[146], "Drawbridge");
  EXPECT_EQ(effect.value_names[147], "Solar eclipse");
  EXPECT_EQ(effect.value_names[148], "Whale");
  EXPECT_EQ(effect.value_names[149], "Lava lamp");
  EXPECT_EQ(effect.value_names[150], "Octopus");
  EXPECT_EQ(effect.value_names[151], "Lift");
  EXPECT_EQ(effect.value_names[152], "Popcorn");
  EXPECT_EQ(effect.value_names[153], "Parachutist");
  EXPECT_EQ(effect.value_names[154], "Seesaw");
  EXPECT_EQ(effect.value_names[155], "Chick");
  EXPECT_EQ(effect.value_names[156], "Mushroom");
  EXPECT_EQ(effect.value_names[157], "Snail");
  EXPECT_EQ(effect.value_names[158], "Conveyor belt");
  EXPECT_EQ(effect.value_names[159], "Dripstone cave");
  EXPECT_EQ(effect.value_names[160], "Knights tour");
  EXPECT_EQ(effect.value_names[161], "Eight queens");
  EXPECT_EQ(effect.value_names[162], "Percolation");
  EXPECT_EQ(effect.value_names[163], "Caterpillar");
  EXPECT_EQ(effect.value_names[164], "Shadow letters");
  EXPECT_EQ(effect.value_names[165], "Melting crystal");
  EXPECT_EQ(effect.value_names[166], "Plasma ball");
}

/*!
 * Test that the kind of a text is named by one name for each kind of the
 * firmware.
 */
TEST(MessageCatalogTest, NamesEachKindOfText) {
  Option const& kind{
      *message_catalog::FindOption(*message_catalog::FindMessage(5u), 'K')};

  EXPECT_EQ(kind.value_names.size(), firmware::kTextKinds);
  EXPECT_EQ(kind.value_names[2], "Circling");
}

/*!
 * Test that the actions are named from 1, as start is 1.
 */
TEST(MessageCatalogTest, NamesTheActionsFromStart) {
  Option const& action{
      *message_catalog::FindOption(*message_catalog::FindMessage(1u), 'A')};

  EXPECT_EQ(action.minimum, 1u);
  EXPECT_EQ(action.value_names[0], "Start");
  EXPECT_EQ(action.value_names[4], "Save");
}

/*!
 * Test that whether the cube runs, which message 1 answers, is marked as
 * only answered, and the action it takes is not.
 */
TEST(MessageCatalogTest, MarksAFieldOnlyAnswered) {
  Message const& action{*message_catalog::FindMessage(1u)};

  EXPECT_TRUE(message_catalog::FindOption(action, 'R')->answered_only);
  EXPECT_FALSE(message_catalog::FindOption(action, 'A')->answered_only);
}

/*!
 * Test that the text of message 5 is a text, not a number.
 */
TEST(MessageCatalogTest, TakesTheTextAsAText) {
  Option const& text{
      *message_catalog::FindOption(*message_catalog::FindMessage(5u), 'T')};

  EXPECT_EQ(text.argument, Argument::kText);
}

}  // namespace
}  // namespace control

// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/multi_unit/control/CatalogOfTheFirmwareTest.cpp
// share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_MULTI_UNIT_CONTROL_CATALOGOFTHEFIRMWAREFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_MULTI_UNIT_CONTROL_CATALOGOFTHEFIRMWAREFIXTURE_H_

#include <gtest/gtest.h>
#include <stddef.h>
#include <stdint.h>

#include <ostream>
#include <string>
#include <string_view>
#include <vector>

#include "extras/control/board/SimulatedBoard.h"
#include "extras/control/messages/compose_line.h"
#include "extras/control/messages/message_catalog.h"
#include "extras/firmware/src/Animations.h"
#include "test/support/fixtures/unit/control/board/SimulatedBoardFixture.h"

namespace control {

// A message, the letters the firmware takes and those it answers.
struct LettersCase {
  char const* name;
  uint8_t message;
  char const* taken;
  char const* answered;
};

// An option of a number that a message takes.
struct NumberCase {
  char const* name;
  uint8_t message;
  char letter;
};

inline void PrintTo(LettersCase const& sample, std::ostream* out) {
  *out << sample.name;
}
inline void PrintTo(NumberCase const& sample, std::ostream* out) {
  *out << sample.name;
}

template <typename Case>
std::string NameOfCase(::testing::TestParamInfo<Case> const& info) {
  return info.param.name;
}

// The answer of `board` to `message` with one option, without its line's end.
inline std::string AnswerTo(SimulatedBoard& board, uint8_t message, char letter,
                            std::string const& value) {
  std::string const answer{
      board.Send(ComposeLine(message, {ChosenOption{letter, value}}))};
  return answer.substr(0u, answer.find('\r'));
}

// Whether `board` answers a value of an option by the error `code`.
inline bool IsRefused(SimulatedBoard& board, NumberCase const& option,
                      uint32_t value, char code) {
  std::string error{"Error="};
  error += code;
  error += ':';
  error += option.letter;
  std::string const answer{
      AnswerTo(board, option.message, option.letter, std::to_string(value))};
  return answer.find(error) != std::string::npos;
}

// Whether `board` carries a value of an option out, without any error.
inline bool IsTaken(SimulatedBoard& board, NumberCase const& option,
                    uint32_t value) {
  std::string const answer{
      AnswerTo(board, option.message, option.letter, std::to_string(value))};
  return answer.find("Error=") == std::string::npos;
}

// The letters from A to Z `board` does not answer as unknown to `message`.
inline std::string LettersTaken(SimulatedBoard& board, uint8_t message) {
  std::string taken;
  for (char letter{'A'}; letter <= 'Z'; ++letter) {
    std::string const answer{AnswerTo(board, message, letter, "")};
    if (answer.find("Error=3") == std::string::npos) {
      taken += letter;
    }
  }
  return taken;
}

// The letters of the values in an answer, `<letter>=<value>` behind a space.
inline std::string LettersAnswered(std::string_view answer) {
  std::string letters;
  for (size_t at{answer.find('=')}; at != std::string_view::npos;
       at = answer.find('=', at + 1u)) {
    letters += answer[at - 1u];
  }
  return letters;
}

// The letters of the catalog's options of `message` that are sent, from A to
// Z, as LettersTaken() gives those of the firmware.
inline std::string LettersSent(uint8_t message) {
  std::string sent;
  for (char letter{'A'}; letter <= 'Z'; ++letter) {
    Option const* const option{message_catalog::FindOption(
        *message_catalog::FindMessage(message), letter)};
    if ((option != nullptr) && !option->answered_only) {
      sent += letter;
    }
  }
  return sent;
}

// Whether the catalog has an option of `message` for each of `letters`.
inline bool HasEach(uint8_t message, std::string_view letters) {
  Message const& found{*message_catalog::FindMessage(message)};
  bool all{true};
  for (char const letter : letters) {
    all = all && (message_catalog::FindOption(found, letter) != nullptr);
  }
  return all;
}

using Labels = std::vector<std::string>;

// The class of an effect in words, `SineWave` as "Sine wave", as the compiler
// names the type of this function, so that the name follows the firmware.
template <typename Effect>
std::string WordsOf() {
  std::string_view const function{
      static_cast<char const*>(__PRETTY_FUNCTION__)};
  constexpr std::string_view kBefore{"Effect = ledcube::"};
  size_t const begin{function.find(kBefore) + kBefore.size()};
  size_t const end{function.find_first_of(";]", begin)};
  std::string words;
  for (char const c : function.substr(begin, end - begin)) {
    bool const capital{(c >= 'A') && (c <= 'Z')};
    if (capital && !words.empty()) {
      words += ' ';
      words += static_cast<char>(c - 'A' + 'a');
    } else {
      words += c;
    }
  }
  return words;
}

// The label of an animation, if it is an effect of a number.
template <typename Animation>
struct LabelOf {
  static void AddTo(Labels& /*labels*/) {}
};
template <typename Effect, uint8_t Number>
struct LabelOf<firmware::Paced<Effect, Number>> {
  static void AddTo(Labels& labels) { labels.push_back(WordsOf<Effect>()); }
};

template <typename... Animations>
struct EffectLabels {
  static Labels Get() {
    Labels labels;
    (LabelOf<Animations>::AddTo(labels), ...);
    return labels;
  }
};

// The effects of the firmware in words, by their numbers.
inline Labels LabelsOfTheFirmware() {
  return firmware::WithAnimations<EffectLabels>::Get();
}

// The names the catalog gives the values of an option.
inline Labels NamesOf(uint8_t message, char letter) {
  Option const& option{*message_catalog::FindOption(
      *message_catalog::FindMessage(message), letter)};
  Labels names;
  for (std::string_view const name : option.value_names) {
    names.emplace_back(name);
  }
  return names;
}

class CatalogOfTheFirmwareTest : public SimulatedBoardTest {};
class CatalogLettersTest : public SimulatedBoardTest,
                           public ::testing::WithParamInterface<LettersCase> {};
class CatalogBoundsTest : public SimulatedBoardTest,
                          public ::testing::WithParamInterface<NumberCase> {};

}  // namespace control

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_MULTI_UNIT_CONTROL_CATALOGOFTHEFIRMWAREFIXTURE_H_

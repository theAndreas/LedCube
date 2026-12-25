// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// The messages a program on the PC sends, one a line, and their answers, as
// docs/serial-commands.md gives them.

#ifndef LEDCUBE_EXTRAS_FIRMWARE_SRC_MESSAGES_H_
#define LEDCUBE_EXTRAS_FIRMWARE_SRC_MESSAGES_H_

#include <Utl.h>
#include <avr/pgmspace.h>
#include <stdint.h>
#include <utl/array.h>
#include <utl/command/command_answer.h>
#include <utl/command/command_error.h>
#include <utl/command/option.h>
#include <utl/command/read_command.h>
#include <utl/command/read_options.h>
#include <utl/flash_span.h>
#include <utl/reference_wrapper.h>
#include <utl/string_view.h>
#include <utl/utility.h>

#include "Settings.h"
#include "Version.h"
#include "ledcube/attributes.h"
#include "ledcube/text/TimeOfDay.h"

namespace firmware {

// The numbers of the messages.
inline constexpr uint8_t kActionMessage{1u};
inline constexpr uint8_t kBrightnessMessage{2u};
inline constexpr uint8_t kEffectMessage{3u};
inline constexpr uint8_t kPlaylistMessage{4u};
inline constexpr uint8_t kTextMessage{5u};
inline constexpr uint8_t kVoxelMessage{6u};
inline constexpr uint8_t kTimeMessage{7u};
inline constexpr uint8_t kStatusMessage{8u};

// The actions of message 1, by their value of -A.
enum class Action : uint8_t {
  kStart = 1,
  kStop = 2,
  kNext = 3,
  kClear = 4,
  kSave = 5
};

// What the board reads of itself for a message, at the time of its line.
struct Readings {
  uint32_t now;          // millis()
  uint16_t free_memory;  // Bytes between the stack and the variables
};

/*
 * The tables of the options of each message, in flash. Of a type of their own
 * size each, instantiated here before the messages that read them: avr-gcc 7.3
 * otherwise takes the first table of a size for one to initialize at run time,
 * and refuses it in flash (roadmap.md W-1).
 */
inline constexpr utl::array<utl::Option, 1> kActionOptions PROGMEM{
    {{'A', utl::OptionType::kUint8}}};
inline constexpr utl::array<utl::Option, 1> kBrightnessOptions PROGMEM{
    {{'B', utl::OptionType::kUint8}}};
inline constexpr utl::array<utl::Option, 2> kEffectOptions PROGMEM{
    {{'E', utl::OptionType::kUint8}, {'S', utl::OptionType::kUint16}}};
inline constexpr utl::array<utl::Option, 2> kPlaylistOptions PROGMEM{
    {{'A', utl::OptionType::kUint8}, {'M', utl::OptionType::kUint8}}};
inline constexpr utl::array<utl::Option, 3> kTextOptions PROGMEM{
    {{'K', utl::OptionType::kUint8},
     {'S', utl::OptionType::kUint16},
     {'T', utl::OptionType::kText}}};
inline constexpr utl::array<utl::Option, 4> kVoxelOptions PROGMEM{
    {{'X', utl::OptionType::kUint8},
     {'Y', utl::OptionType::kUint8},
     {'Z', utl::OptionType::kUint8},
     {'L', utl::OptionType::kUint8}}};
inline constexpr utl::array<utl::Option, 2> kTimeOptions PROGMEM{
    {{'H', utl::OptionType::kUint8}, {'M', utl::OptionType::kUint8}}};

/*
 * Carries out the messages on a Show, and the action save on the Persistence
 * that keeps its settings, `Store`, and answers each with what it holds then,
 * so that a message without an option asks for it. It keeps what the messages
 * choose beside the show: the kind of text and the voxel a message names.
 */
template <typename Show, typename Store>
class Messages {
 public:
  Messages(Show& show, Store& store) : show_{show}, store_{store} {}

  /*
   * Carries out the message of `line`, which was cut where `too_long`, and
   * answers it on `answer`, ended.
   */
  void Handle(utl::string_view line, bool too_long, Readings readings,
              utl::CommandAnswer& answer) {
    if (too_long) {
      answer.PrintError(utl::CommandError::kLineTooLong);
    } else {
      utl::Command const message{utl::ReadCommand(line, kStatusMessage)};
      if (message.number == utl::kNoCommand) {
        answer.PrintError(utl::CommandError::kUnknownCommand);
      } else {
        answer.PrintCommand(message.number);
        Carry(message, readings, answer);
      }
    }
    answer.End();
  }

 private:
  static constexpr uint8_t kVoxelsPerAxis{8u};
  static constexpr uint32_t kMillisecondsPerSecond{1000u};

  void Carry(utl::Command const& message, Readings readings,
             utl::CommandAnswer& answer) {
    switch (message.number) {
      case kActionMessage:
        Act(message.options, answer);
        break;
      case kBrightnessMessage:
        SetBrightness(message.options, answer);
        break;
      case kEffectMessage:
        SetEffect(message.options, answer);
        break;
      case kPlaylistMessage:
        SetPlaylist(message.options, readings, answer);
        break;
      case kTextMessage:
        SetText(message.options, answer);
        break;
      case kVoxelMessage:
        SetVoxel(message.options, answer);
        break;
      case kTimeMessage:
        SetTime(message.options, readings, answer);
        break;
      default:
        Report(message.options, readings, answer);
        break;
    }
  }

  // The value of a number below `end`, or an answer that it is out of range.
  static bool IsBelow(uint8_t value, uint8_t end, char name,
                      utl::CommandAnswer& answer) {
    bool const below{value < end};
    if (!below) {
      answer.PrintError(utl::CommandError::kOutOfRange, name);
    }
    return below;
  }

  static uint8_t AsNumber(bool value) { return value ? 1u : 0u; }

  void Act(utl::string_view options, utl::CommandAnswer& answer) {
    utl::ReadOptions(
        options, utl::flash_span<utl::Option>{kActionOptions},
        [this, &answer](utl::OptionArgument const& option) {
          uint8_t const value{*option.value.get_if<uint8_t>()};
          bool const known{(value >= utl::to_underlying(Action::kStart)) &&
                           (value <= utl::to_underlying(Action::kSave))};
          if (!known) {
            answer.PrintError(utl::CommandError::kOutOfRange, option.name);
          } else {
            Do(static_cast<Action>(value));
          }
        },
        answer);
    answer.PrintField('R', AsNumber(show_.get().IsRunning()));
  }

  void Do(Action action) {
    if (action == Action::kStart) {
      // Fails only with the cube not begun, which setup() has done.
      ledcube::Discard(show_.get().Run());
    } else if (action == Action::kStop) {
      ledcube::Discard(show_.get().Halt());
    } else if (action == Action::kNext) {
      show_.get().Next();
    } else if (action == Action::kClear) {
      show_.get().Clear();
    } else {
      store_.get().Save();
    }
  }

  void SetBrightness(utl::string_view options, utl::CommandAnswer& answer) {
    utl::ReadOptions(
        options, utl::flash_span<utl::Option>{kBrightnessOptions},
        [this](utl::OptionArgument const& option) {
          // Cannot fail: the cube is begun, and dims in 256 levels by OE.
          ledcube::Discard(
              show_.get().SetBrightness(*option.value.get_if<uint8_t>()));
        },
        answer);
    answer.PrintField('B', show_.get().brightness());
  }

  void SetEffect(utl::string_view options, utl::CommandAnswer& answer) {
    utl::ReadOptions(
        options, utl::flash_span<utl::Option>{kEffectOptions},
        [this, &answer](utl::OptionArgument const& option) {
          if (option.name == 'E') {
            uint8_t const effect{*option.value.get_if<uint8_t>()};
            if (IsBelow(effect, kEffects, option.name, answer)) {
              show_.get().PlayEffect(effect);
            }
          } else {
            show_.get().SetEffectSpeed(show_.get().effect(),
                                       *option.value.get_if<uint16_t>());
          }
        },
        answer);
    uint8_t const effect{show_.get().effect()};
    answer.PrintField('E', effect);
    answer.PrintField('S', TheSettings().effect_speeds[effect]);
  }

  void SetPlaylist(utl::string_view options, Readings readings,
                   utl::CommandAnswer& answer) {
    utl::ReadOptions(
        options, utl::flash_span<utl::Option>{kPlaylistOptions},
        [this, &answer, readings](utl::OptionArgument const& option) {
          uint8_t const value{*option.value.get_if<uint8_t>()};
          if (IsBelow(value, 2u, option.name, answer)) {
            SetPlaylistOption(option.name, value != 0u, readings.now);
          }
        },
        answer);
    answer.PrintField('A', AsNumber(show_.get().IsPlaylistShown()));
    answer.PrintField('M', AsNumber(show_.get().IsShuffled()));
  }

  void SetPlaylistOption(char name, bool on, uint32_t now) {
    if (name == 'A') {
      ShowPlaylist(on);
    } else if (on) {
      show_.get().Shuffle(now);
    } else {
      show_.get().PlayInOrder();
    }
  }

  void ShowPlaylist(bool shown) {
    if (shown) {
      show_.get().ShowPlaylist();
    } else {
      show_.get().ShowEffect();
    }
  }

  void SetText(utl::string_view options, utl::CommandAnswer& answer) {
    utl::ReadOptions(
        options, utl::flash_span<utl::Option>{kTextOptions},
        [this, &answer](utl::OptionArgument const& option) {
          if (option.name == 'K') {
            uint8_t const kind{*option.value.get_if<uint8_t>()};
            if (IsBelow(kind, kTextKinds, option.name, answer)) {
              kind_ = kind;
              show_.get().PlayText(kind);
            }
          } else if (option.name == 'S') {
            show_.get().SetTextSpeed(kind_, *option.value.get_if<uint16_t>());
          } else {
            show_.get().SetText(*option.value.get_if<utl::string_view>());
          }
        },
        answer);
    answer.PrintField('K', kind_);
    answer.PrintField('S', TheSettings().text_speeds[kind_]);
    answer.PrintField('T', TheSettings().Text());
  }

  void SetVoxel(utl::string_view options, utl::CommandAnswer& answer) {
    utl::ReadOptions(
        options, utl::flash_span<utl::Option>{kVoxelOptions},
        [this, &answer](utl::OptionArgument const& option) {
          uint8_t const value{*option.value.get_if<uint8_t>()};
          if (option.name == 'L') {
            if (IsBelow(value, 2u, option.name, answer)) {
              show_.get().SetVoxel(x_, y_, z_, value != 0u);
            }
          } else if (IsBelow(value, kVoxelsPerAxis, option.name, answer)) {
            Choose(option);
          } else {
            // Answered: the voxel chosen stays.
          }
        },
        answer);
    answer.PrintField('X', x_);
    answer.PrintField('Y', y_);
    answer.PrintField('Z', z_);
    answer.PrintField('L', AsNumber(show_.get().GetVoxel(x_, y_, z_)));
  }

  // Chooses the voxel's position along the axis the option names.
  void Choose(utl::OptionArgument const& option) {
    uint8_t const position{*option.value.get_if<uint8_t>()};
    if (option.name == 'X') {
      x_ = position;
    } else if (option.name == 'Y') {
      y_ = position;
    } else {
      z_ = position;
    }
  }

  void SetTime(utl::string_view options, Readings readings,
               utl::CommandAnswer& answer) {
    ledcube::TimeOfDay time{show_.get().time()};
    bool set{false};
    utl::ReadOptions(
        options, utl::flash_span<utl::Option>{kTimeOptions},
        [&time, &set, &answer](utl::OptionArgument const& option) {
          uint8_t const value{*option.value.get_if<uint8_t>()};
          bool const hours{option.name == 'H'};
          uint8_t const end{hours ? kHoursPerDay : kMinutesPerHour};
          if (IsBelow(value, end, option.name, answer)) {
            (hours ? time.hours : time.minutes) = value;
            set = true;
          }
        },
        answer);
    if (set) {
      show_.get().SetTime(time, readings.now);
    }
    answer.PrintField('H', show_.get().time().hours);
    answer.PrintField('M', show_.get().time().minutes);
  }

  static void Report(utl::string_view options, Readings readings,
                     utl::CommandAnswer& answer) {
    // No option: each answers that the table holds none.
    utl::ReadOptions(
        options, utl::flash_span<utl::Option>{},
        [](utl::OptionArgument const& /*option*/) {}, answer);
    answer.PrintField('V', utl::string_view{LEDCUBE_FIRMWARE_VERSION});
    answer.PrintField('U', readings.now / kMillisecondsPerSecond);
    answer.PrintField('F', readings.free_memory);
  }

  static constexpr uint8_t kHoursPerDay{24u};
  static constexpr uint8_t kMinutesPerHour{60u};

  utl::reference_wrapper<Show> show_;
  utl::reference_wrapper<Store> store_;
  uint8_t kind_{0u};
  uint8_t x_{0u};
  uint8_t y_{0u};
  uint8_t z_{0u};
};

}  // namespace firmware

#endif  // LEDCUBE_EXTRAS_FIRMWARE_SRC_MESSAGES_H_

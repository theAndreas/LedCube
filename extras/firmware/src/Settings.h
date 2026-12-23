// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the messages change of the animations, which a Playlist and a Player
// make by their default constructors, so that they read it here.

#ifndef LEDCUBE_EXTRAS_FIRMWARE_SRC_SETTINGS_H_
#define LEDCUBE_EXTRAS_FIRMWARE_SRC_SETTINGS_H_

#include <Utl.h>
#include <stddef.h>
#include <stdint.h>
#include <utl/array.h>
#include <utl/string_view.h>

#include "ledcube/text/TimeOfDay.h"

namespace firmware {

// The effects of the show, by their number in a message, 0 to 37.
inline constexpr uint8_t kEffects{38u};
// The kinds a text runs in, by their number in a message: scrolling, flying,
// circling, turning and arriving.
inline constexpr uint8_t kTextKinds{5u};
// The longest line of a message, as W-1 measured the parser with.
inline constexpr size_t kLineLength{50u};
// "5 -T" stands in front of the text in the shortest line that sets it, so a
// text is never longer than the rest of the line.
inline constexpr size_t kTextCapacity{kLineLength - 4u};

/*
 * The time of a step of each effect and each kind of text, the text, and the
 * time of day the clocks show. A message writes it; an animation reads it when
 * it is made, so that it shows a change from its next start on.
 */
struct Settings {
  utl::array<uint16_t, kEffects> effect_speeds;
  utl::array<uint16_t, kTextKinds> text_speeds;
  utl::array<char, kTextCapacity> text;
  uint8_t text_length;
  ledcube::TimeOfDay time;

  // The text, as the texts run it.
  utl::string_view Text() const {
    return utl::string_view{text.data(), text_length};
  }
};

// What the firmware starts with: each effect at its own time of a step, the
// texts as their examples run, "LedCube", and midnight.
Settings DefaultSettings();

// The settings the animations read, one for the firmware.
extern Settings settings;

}  // namespace firmware

#endif  // LEDCUBE_EXTRAS_FIRMWARE_SRC_SETTINGS_H_

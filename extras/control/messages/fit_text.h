// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// A text as a message of the firmware can carry it.

#ifndef LEDCUBE_EXTRAS_CONTROL_MESSAGES_FIT_TEXT_H_
#define LEDCUBE_EXTRAS_CONTROL_MESSAGES_FIT_TEXT_H_

#include <string>
#include <string_view>

namespace control {

/*
 * Returns `text`, in UTF-8, as message 5 can carry it: without each `-`, which
 * would end it and begin another option, and without control characters, as an
 * LF would end the line; and cut to firmware::kTextCapacity bytes, before a
 * letter that does not fit whole.
 */
std::string FitText(std::string_view text);

}  // namespace control

#endif  // LEDCUBE_EXTRAS_CONTROL_MESSAGES_FIT_TEXT_H_

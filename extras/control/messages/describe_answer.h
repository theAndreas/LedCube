// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// An answer of the firmware read back into the names of the message catalog.

#ifndef LEDCUBE_EXTRAS_CONTROL_MESSAGES_DESCRIBE_ANSWER_H_
#define LEDCUBE_EXTRAS_CONTROL_MESSAGES_DESCRIBE_ANSWER_H_

#include <string>
#include <string_view>

namespace control {

/*
 * Returns `line`, an answer without its line's end, as the names behind it,
 * one value a line, each ended by LF; or an empty string where it is no
 * answer, so that the program shows it as it came:
 *
 *   3 Error=4:E E=0 S=40
 *      Effect
 *         Error = Out of range (4)
 *         Option = E
 *         Effect = Sine wave (0)
 *         Milliseconds per step = 40
 *
 * An answer starts with the number of a message and holds a value at least,
 * `<letter>=<value>` or an error, `Error=<code>`, or `Error=<code>:<letter>`
 * for an option; a line of an error alone, `Error=2`, is one too. The value of
 * a text of the last option of a message runs to the end of the line, as the
 * text of message 5 may hold spaces. A value the catalog names reads `<label> =
 * <name> (<value>)`; a letter the message has no option of stays as it came, as
 * it says that the catalog fell behind the firmware.
 */
std::string DescribeAnswer(std::string_view line);

}  // namespace control

#endif  // LEDCUBE_EXTRAS_CONTROL_MESSAGES_DESCRIBE_ANSWER_H_

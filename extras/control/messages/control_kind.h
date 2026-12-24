// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// By which control the panel of the window sets an option of a message.

#ifndef LEDCUBE_EXTRAS_CONTROL_MESSAGES_CONTROL_KIND_H_
#define LEDCUBE_EXTRAS_CONTROL_MESSAGES_CONTROL_KIND_H_

#include <stdint.h>

#include "extras/control/messages/message_catalog.h"

namespace control {

enum class ControlKind : uint8_t {
  kButtons,  // A button for each name: the actions, which are done, not kept
  kChoice,   // A list of the names
  kSlider,   // A level, as the brightness
  kNumber,   // A number typed or stepped
  kText,     // A text typed
  kReading   // Shown alone, as it is only answered
};

// Returns the control that sets `option` of `message`, from what the catalog
// says of them, so that a message added to it has its controls.
ControlKind ControlKindOf(Message const& message, Option const& option);

}  // namespace control

#endif  // LEDCUBE_EXTRAS_CONTROL_MESSAGES_CONTROL_KIND_H_

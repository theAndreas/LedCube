// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "extras/control/messages/control_kind.h"

#include <stdint.h>

#include "extras/control/messages/message_catalog.h"
#include "extras/firmware/src/Messages.h"

namespace control {

ControlKind ControlKindOf(Message const& message, Option const& option) {
  ControlKind kind{ControlKind::kNumber};
  if (option.answered_only) {
    kind = ControlKind::kReading;
  } else if (option.argument == Argument::kText) {
    kind = ControlKind::kText;
  } else if (message.number == firmware::kActionMessage) {
    kind = ControlKind::kButtons;
  } else if (!option.value_names.empty()) {
    kind = ControlKind::kChoice;
  } else if (message.number == firmware::kBrightnessMessage) {
    kind = ControlKind::kSlider;
  } else {
    // A number, typed or stepped.
  }
  return kind;
}

}  // namespace control

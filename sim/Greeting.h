// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// The text the simulator's show plays.

#ifndef LEDCUBE_SIM_GREETING_H_
#define LEDCUBE_SIM_GREETING_H_

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/text/ScrollingText.h"

namespace ledcube::sim {

// A text for a playlist, which makes each animation by its default
// constructor, as ScrollingText.h shows.
class Greeting {
 public:
  Greeting();

  void Step() { text_.Step(); }
  void Draw(Frame& frame) const { text_.Draw(frame); }
  [[nodiscard]] bool IsDone() const { return text_.IsDone(); }
  [[nodiscard]] uint16_t GetMillisecondsPerStep() const {
    return text_.GetMillisecondsPerStep();
  }

 private:
  ScrollingText text_;
};

}  // namespace ledcube::sim

#endif  // LEDCUBE_SIM_GREETING_H_

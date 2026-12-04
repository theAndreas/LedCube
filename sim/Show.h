// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the simulator plays, in the terminal and in the browser alike.

#ifndef LEDCUBE_SIM_SHOW_H_
#define LEDCUBE_SIM_SHOW_H_

#include <stdint.h>

#include "ledcube/animation/Playlist.h"
#include "ledcube/attributes.h"
#include "ledcube/effect/SineWave.h"
#include "sim/Greeting.h"

namespace ledcube::sim {

// The library's animations as a sketch would play them: SineWave for 10 s,
// then the greeting once, and again.
class Show {
 public:
  Show();

  // Plays on at `now`, as a sketch's loop() does with millis().
  template <typename Cube>
  void Update(Cube& cube, uint32_t now) {
    // Refused while the frame drawn before waits to be shown: drawn again at
    // the next call.
    Discard(playlist_.Update(cube, now));
  }

 private:
  Playlist<SineWave, Greeting> playlist_;
};

}  // namespace ledcube::sim

#endif  // LEDCUBE_SIM_SHOW_H_

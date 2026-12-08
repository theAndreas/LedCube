// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "sim/Show.h"

#include <avr/pgmspace.h>
#include <stdint.h>
#include <utl/array.h>
#include <utl/flash_span.h>

#include "ledcube/animation/Playlist.h"
#include "ledcube/animation/Transition.h"

namespace ledcube::sim {

namespace {

// The wave for 10 s, after a dissolve of 1 s, then the greeting once, after a
// wipe down of 0.8 s, which wipes the wave away, as the greeting starts dark.
constexpr utl::array<PlaylistEntry, 2> kEntries PROGMEM{
    {{0u, 10u, 0u, Transition::kDissolve, 10u},
     {1u, 0u, 1u, Transition::kWipeDown, 8u}}};

}  // namespace

Show::Show() : playlist_{utl::flash_span<PlaylistEntry>{kEntries}} {
  playlist_.UseTransitions();
}

}  // namespace ledcube::sim

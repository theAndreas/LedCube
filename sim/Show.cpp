// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "sim/Show.h"

#include <avr/pgmspace.h>
#include <stdint.h>
#include <utl/array.h>
#include <utl/flash_span.h>

#include "ledcube/animation/Playlist.h"

namespace ledcube::sim {

namespace {

// The wave for 10 s, then the greeting once.
constexpr utl::array<PlaylistEntry, 2> kEntries PROGMEM{
    {{0u, 10u, 0u}, {1u, 0u, 1u}}};

}  // namespace

Show::Show() : playlist_{utl::flash_span<PlaylistEntry>{kEntries}} {}

}  // namespace ledcube::sim

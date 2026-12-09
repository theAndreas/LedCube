// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/Error.h"

#include <Utl.h>
#include <avr/pgmspace.h>
#include <utl/error_group.h>

namespace ledcube {

// NOLINTNEXTLINE(modernize-avoid-c-arrays): a text, coding-style.md T-20
constexpr char kErrorGroup[] PROGMEM = "ledcube";

constexpr utl::ErrorTable<Error> kErrors PROGMEM{kErrorGroup};

}  // namespace ledcube

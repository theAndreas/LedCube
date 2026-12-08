// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// LEDCUBE_USE_SPI at a value that is no switch: #if would take it as on.
//
// Expected: LEDCUBE_USE_SPI is 1 or 0

// NOLINTNEXTLINE(cppcoreguidelines-macro-usage): the switch under test
#define LEDCUBE_USE_SPI 2

#include "ledcube/config.h"

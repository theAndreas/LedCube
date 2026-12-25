// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/picture/Pen.h"

#include <Utl.h>
#include <stdint.h>
#include <utl/min_max.h>

#include "ledcube/picture/level.h"

namespace ledcube {

Pen::Pen(uint8_t level) : code_{internal::ToCode(utl::Min(level, kMaxLevel))} {}

}  // namespace ledcube

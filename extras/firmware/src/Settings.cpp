// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "Settings.h"

namespace firmware {

Settings& TheSettings() {
  static Settings settings{kDefaultSettings};
  return settings;
}

}  // namespace firmware

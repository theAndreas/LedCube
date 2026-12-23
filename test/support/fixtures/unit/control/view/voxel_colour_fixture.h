// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/control/view/voxel_colour_test.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_CONTROL_VIEW_VOXEL_COLOUR_FIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_CONTROL_VIEW_VOXEL_COLOUR_FIXTURE_H_

#include <ios>
#include <ostream>

#include "extras/control/view/voxel_colour.h"

namespace control {

// A colour as #RRGGBB, so that a test that fails shows it.
inline void PrintTo(Rgb colour, std::ostream* out) {
  std::ios_base::fmtflags const flags{out->flags()};
  *out << '#' << std::hex << std::uppercase;
  for (unsigned int const channel :
       {unsigned{colour.red}, unsigned{colour.green}, unsigned{colour.blue}}) {
    *out << ((channel < 0x10u) ? "0" : "") << channel;
  }
  out->flags(flags);
}

}  // namespace control

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_CONTROL_VIEW_VOXEL_COLOUR_FIXTURE_H_

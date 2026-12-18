// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/hardware/oe_pulse.h"

#include <gtest/gtest.h>

#include <string>
#include <vector>

#include "test/support/fixtures/unit/ledcube/hardware/oe_pulse_fixture.h"

namespace ledcube::internal {
namespace {

/*!
 * Test that a pulse latches the layer with OE high, so that it starts dark,
 * lights it by OE low for the wait, and ends it by a latch of the zeros with OE
 * still low, which pulls the gates of the layers down.
 */
TEST_F(OePulseTest, LightsTheLayerByOeLowAndEndsItByALatchOfZeros) {
  PulseAtOe<PulseRecordingChain, RecordingOutputEnable>(
      [] { PulseSteps().emplace_back("wait"); });

  EXPECT_EQ(PulseSteps(), (std::vector<std::string>{"OE high", "show", "OE low",
                                                    "wait", "darken"}));
}

}  // namespace
}  // namespace ledcube::internal

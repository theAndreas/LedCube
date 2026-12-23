// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "extras/control/messages/control_kind.h"

#include <gtest/gtest.h>

#include "extras/control/messages/message_catalog.h"
#include "test/support/fixtures/unit/control/messages/control_kind_fixture.h"

namespace control {
namespace {

/*!
 * Test that an option is set by the control that fits its values.
 */
TEST_P(ControlKindTest, FitsTheValuesOfTheOption) {
  KindCase const& sample{GetParam()};
  Message const& message{*message_catalog::FindMessage(sample.message)};

  EXPECT_EQ(ControlKindOf(message,
                          *message_catalog::FindOption(message, sample.letter)),
            sample.kind);
}

INSTANTIATE_TEST_SUITE_P(
    Options, ControlKindTest,
    ::testing::Values(KindCase{"Action", 1u, 'A', ControlKind::kButtons},
                      KindCase{"Running", 1u, 'R', ControlKind::kReading},
                      KindCase{"Brightness", 2u, 'B', ControlKind::kSlider},
                      KindCase{"Effect", 3u, 'E', ControlKind::kChoice},
                      KindCase{"Speed", 3u, 'S', ControlKind::kNumber},
                      KindCase{"Order", 4u, 'M', ControlKind::kChoice},
                      KindCase{"Text", 5u, 'T', ControlKind::kText},
                      KindCase{"VoxelX", 6u, 'X', ControlKind::kNumber},
                      KindCase{"Hour", 7u, 'H', ControlKind::kNumber},
                      KindCase{"Version", 8u, 'V', ControlKind::kReading}),
    NameOfKindCase);

}  // namespace
}  // namespace control

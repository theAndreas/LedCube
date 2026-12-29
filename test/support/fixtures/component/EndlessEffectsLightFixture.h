// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/component/EndlessEffectsLightTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_COMPONENT_ENDLESSEFFECTSLIGHTFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_COMPONENT_ENDLESSEFFECTSLIGHTFIXTURE_H_

#include "test/support/each_effect.h"

namespace ledcube {

template <typename Effect>
class EndlessEffectsLightTest : public EachEffectOnABoard {};

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_COMPONENT_ENDLESSEFFECTSLIGHTFIXTURE_H_

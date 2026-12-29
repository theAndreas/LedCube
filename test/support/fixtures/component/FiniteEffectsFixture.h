// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/component/FiniteEffectsTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_COMPONENT_FINITEEFFECTSFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_COMPONENT_FINITEEFFECTSFIXTURE_H_

#include "test/support/each_effect.h"

namespace ledcube {

template <typename Case>
class FiniteEffectsTest : public EachEffectOnABoard {};

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_COMPONENT_FINITEEFFECTSFIXTURE_H_

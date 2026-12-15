// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/component/EffectsTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_COMPONENT_EFFECTSFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_COMPONENT_EFFECTSFIXTURE_H_

#include <gtest/gtest.h>
#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Playlist.h"
#include "ledcube/effect/BouncingBall.h"
#include "ledcube/effect/BouncingPlane.h"
#include "ledcube/effect/CosineSurface.h"
#include "ledcube/effect/DigitalRain.h"
#include "ledcube/effect/Equalizer.h"
#include "ledcube/effect/FallingBlocks.h"
#include "ledcube/effect/Heartbeat.h"
#include "ledcube/effect/Helix.h"
#include "ledcube/effect/Hourglass.h"
#include "ledcube/effect/Lightning.h"
#include "ledcube/effect/PendulumWave.h"
#include "ledcube/effect/PulsingCube.h"
#include "ledcube/effect/PulsingSphere.h"
#include "ledcube/effect/Rain.h"
#include "ledcube/effect/RandomFill.h"
#include "ledcube/effect/SineWave.h"
#include "ledcube/effect/SpinningPlane.h"
#include "ledcube/effect/Splash.h"
#include "ledcube/effect/UpAndDown.h"
#include "test/support/board.h"

namespace ledcube {

// The effects of the README's "Effects", SineWave and those of its table.
using Effects =
    ::testing::Types<SineWave, CosineSurface, BouncingPlane, PulsingCube,
                     PulsingSphere, SpinningPlane, Helix, PendulumWave,
                     BouncingBall, Heartbeat, Rain, RandomFill, Lightning,
                     Splash, DigitalRain, UpAndDown, Hourglass, Equalizer,
                     FallingBlocks>;

// Those it says are never done.
using EndlessEffects =
    ::testing::Types<SineWave, CosineSurface, SpinningPlane, Helix, Rain,
                     DigitalRain, Equalizer, FallingBlocks>;

// The playlist of examples/Effects, its effects in its order.
using EffectsShow =
    Playlist<SineWave, BouncingPlane, PulsingCube, PulsingSphere, CosineSurface,
             SpinningPlane, Helix, PendulumWave, BouncingBall, Heartbeat, Rain,
             RandomFill, Lightning, Splash, DigitalRain, UpAndDown, Hourglass,
             Equalizer, FallingBlocks>;

template <typename Effect>
class EffectsTest : public CleanBoard {};

template <typename Case>
class FiniteEffectsTest : public CleanBoard {};

template <typename Effect>
class EndlessEffectsTest : public CleanBoard {};

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_COMPONENT_EFFECTSFIXTURE_H_

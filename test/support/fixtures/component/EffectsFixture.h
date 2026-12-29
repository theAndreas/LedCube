// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/component/EffectsTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_COMPONENT_EFFECTSFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_COMPONENT_EFFECTSFIXTURE_H_

#include <gtest/gtest.h>
#include <stddef.h>
#include <stdint.h>
#include <utl/status.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Playlist.h"
#include "ledcube/effect/Aquarium.h"
#include "ledcube/effect/Atom.h"
#include "ledcube/effect/BeatingHeart.h"
#include "ledcube/effect/Bird.h"
#include "ledcube/effect/BitPatterns.h"
#include "ledcube/effect/BlackHole.h"
#include "ledcube/effect/BouncingBall.h"
#include "ledcube/effect/BouncingBox.h"
#include "ledcube/effect/BouncingPlane.h"
#include "ledcube/effect/Bubbles.h"
#include "ledcube/effect/Butterfly.h"
#include "ledcube/effect/Candle.h"
#include "ledcube/effect/Carousel.h"
#include "ledcube/effect/ChristmasTree.h"
#include "ledcube/effect/CirclingArrow.h"
#include "ledcube/effect/CornerCubes.h"
#include "ledcube/effect/CosineSurface.h"
#include "ledcube/effect/Crane.h"
#include "ledcube/effect/Crystal.h"
#include "ledcube/effect/Dandelion.h"
#include "ledcube/effect/DiagonalPlane.h"
#include "ledcube/effect/Dice.h"
#include "ledcube/effect/DigitalRain.h"
#include "ledcube/effect/Dna.h"
#include "ledcube/effect/Dominoes.h"
#include "ledcube/effect/DoublePendulum.h"
#include "ledcube/effect/DroppingLayer.h"
#include "ledcube/effect/Equalizer.h"
#include "ledcube/effect/Eraser.h"
#include "ledcube/effect/FallingBlocks.h"
#include "ledcube/effect/FerrisWheel.h"
#include "ledcube/effect/FillingBox.h"
#include "ledcube/effect/FillingPlanes.h"
#include "ledcube/effect/Fire.h"
#include "ledcube/effect/Fireflies.h"
#include "ledcube/effect/Fireworks.h"
#include "ledcube/effect/Flag.h"
#include "ledcube/effect/Flower.h"
#include "ledcube/effect/FoldingPlane.h"
#include "ledcube/effect/ForestFire.h"
#include "ledcube/effect/Fountain.h"
#include "ledcube/effect/Galaxy.h"
#include "ledcube/effect/GrowingBox.h"
#include "ledcube/effect/Gyroid.h"
#include "ledcube/effect/Heartbeat.h"
#include "ledcube/effect/Helix.h"
#include "ledcube/effect/HilbertCurve.h"
#include "ledcube/effect/HotAirBalloon.h"
#include "ledcube/effect/Hourglass.h"
#include "ledcube/effect/Inchworm.h"
#include "ledcube/effect/IsingModel.h"
#include "ledcube/effect/Jellyfish.h"
#include "ledcube/effect/LangtonsAnt.h"
#include "ledcube/effect/LifeHistory.h"
#include "ledcube/effect/LifeInSpace.h"
#include "ledcube/effect/Lighthouse.h"
#include "ledcube/effect/Lightning.h"
#include "ledcube/effect/LissajousTrail.h"
#include "ledcube/effect/LoopingBall.h"
#include "ledcube/effect/LorenzAttractor.h"
#include "ledcube/effect/MarbleRun.h"
#include "ledcube/effect/Maze.h"
#include "ledcube/effect/Metaballs.h"
#include "ledcube/effect/MoebiusStrip.h"
#include "ledcube/effect/MorphingSolids.h"
#include "ledcube/effect/NestedCubes.h"
#include "ledcube/effect/NewtonsCradle.h"
#include "ledcube/effect/OrbitingBalls.h"
#include "ledcube/effect/PendulumWave.h"
#include "ledcube/effect/Pipes.h"
#include "ledcube/effect/Plasma.h"
#include "ledcube/effect/Pong.h"
#include "ledcube/effect/PressedVoxels.h"
#include "ledcube/effect/PulsingCube.h"
#include "ledcube/effect/PulsingSphere.h"
#include "ledcube/effect/Radar.h"
#include "ledcube/effect/Rain.h"
#include "ledcube/effect/RandomFill.h"
#include "ledcube/effect/Ripples.h"
#include "ledcube/effect/RisingPyramid.h"
#include "ledcube/effect/RocketLaunch.h"
#include "ledcube/effect/RollerCoaster.h"
#include "ledcube/effect/RollingCube.h"
#include "ledcube/effect/Sailboat.h"
#include "ledcube/effect/Sandpile.h"
#include "ledcube/effect/SettlingSnow.h"
#include "ledcube/effect/SidewaysWave.h"
#include "ledcube/effect/SineWave.h"
#include "ledcube/effect/SlidingCubes.h"
#include "ledcube/effect/SloshingWater.h"
#include "ledcube/effect/Snake.h"
#include "ledcube/effect/Snakes.h"
#include "ledcube/effect/SortedColumns.h"
#include "ledcube/effect/SoundWave.h"
#include "ledcube/effect/SpaceInvaders.h"
#include "ledcube/effect/Sparkle.h"
#include "ledcube/effect/SpinningFrame.h"
#include "ledcube/effect/SpinningPlane.h"
#include "ledcube/effect/SpinningSlab.h"
#include "ledcube/effect/SpinningSmiley.h"
#include "ledcube/effect/SpinningTop.h"
#include "ledcube/effect/Splash.h"
#include "ledcube/effect/Spring.h"
#include "ledcube/effect/Starfield.h"
#include "ledcube/effect/Swarm.h"
#include "ledcube/effect/SwingingBalls.h"
#include "ledcube/effect/Tesseract.h"
#include "ledcube/effect/TippingPlane.h"
#include "ledcube/effect/TogglingPoint.h"
#include "ledcube/effect/Tornado.h"
#include "ledcube/effect/TorusKnot.h"
#include "ledcube/effect/Tunnel.h"
#include "ledcube/effect/TurningSlices.h"
#include "ledcube/effect/TurningWireframe.h"
#include "ledcube/effect/TwistedPlane.h"
#include "ledcube/effect/TwistingSurface.h"
#include "ledcube/effect/Umbrella.h"
#include "ledcube/effect/UnfoldingVoxel.h"
#include "ledcube/effect/UpAndDown.h"
#include "ledcube/effect/VibratingPlate.h"
#include "ledcube/effect/Volcano.h"
#include "ledcube/effect/WanderingLine.h"
#include "ledcube/effect/WanderingSphere.h"
#include "ledcube/effect/WaterSurface.h"
#include "ledcube/effect/WindTurbine.h"
#include "ledcube/effect/WindingPlane.h"
#include "test/support/board.h"

namespace ledcube {

// The effects of docs/effects.md's "Effects", SineWave and those of its table.
using Effects = ::testing::Types<
    SineWave, CosineSurface, BouncingPlane, PulsingCube, PulsingSphere,
    SpinningPlane, Helix, PendulumWave, BouncingBall, Heartbeat, Rain,
    RandomFill, Lightning, Splash, DigitalRain, UpAndDown, Hourglass, Equalizer,
    FallingBlocks, GrowingBox, BouncingBox, DiagonalPlane, NestedCubes, Tornado,
    Fire, BitPatterns, TurningWireframe, Fountain, SettlingSnow, Bubbles,
    SlidingCubes, LifeHistory, TurningSlices, Swarm, SoundWave, Dice, Pong,
    SpinningSlab, TwistedPlane, SpinningFrame, WindingPlane, TippingPlane,
    FoldingPlane, FillingPlanes, FillingBox, UnfoldingVoxel, RisingPyramid,
    Sparkle, TogglingPoint, Eraser, PressedVoxels, DroppingLayer, SwingingBalls,
    WanderingSphere, LoopingBall, CornerCubes, NewtonsCradle, Atom,
    ChristmasTree, SpinningSmiley, CirclingArrow, WanderingLine, Ripples,
    SidewaysWave, LissajousTrail, HilbertCurve, Fireworks, Snake, Metaballs,
    Starfield, OrbitingBalls, TwistingSurface, SortedColumns, Radar, Bird,
    Crystal, Jellyfish, Pipes, LifeInSpace, Plasma, Gyroid, Flower, Sandpile,
    TorusKnot, WaterSurface, Maze, Snakes, Tesseract, BlackHole, Volcano,
    Aquarium, MorphingSolids, MarbleRun, RollerCoaster, Dominoes, BeatingHeart,
    Tunnel, SpaceInvaders, LangtonsAnt, Butterfly, Galaxy, LorenzAttractor,
    SloshingWater, Fireflies, DoublePendulum, RocketLaunch, SpinningTop,
    ForestFire, Dandelion, FerrisWheel, MoebiusStrip, IsingModel, RollingCube,
    VibratingPlate, Inchworm, Dna, WindTurbine, Carousel, Spring, Umbrella,
    Sailboat, HotAirBalloon, Lighthouse, Flag, Crane, Candle>;

// An effect, and the milliseconds after which docs/effects.md's table says it
// is done.
template <typename EffectType, uint32_t DoneAfter>
struct Finite {
  using Effect = EffectType;
  static constexpr uint32_t kDoneAfter{DoneAfter};
};

// The effects the table gives a time to be done after.
using FiniteEffects = ::testing::Types<
    Finite<BouncingPlane, 2600u>, Finite<PulsingCube, 600u>,
    Finite<PulsingSphere, 800u>, Finite<PendulumWave, 10200u>,
    Finite<BouncingBall, 2000u>, Finite<Heartbeat, 800u>,
    Finite<RandomFill, 3800u>, Finite<Lightning, 500u>, Finite<Splash, 660u>,
    Finite<UpAndDown, 8650u>, Finite<Hourglass, 6600u>,
    Finite<GrowingBox, 1500u>, Finite<BouncingBox, 5000u>,
    Finite<DiagonalPlane, 2100u>, Finite<NestedCubes, 560u>,
    Finite<BitPatterns, 12800u>, Finite<TurningWireframe, 20480u>,
    Finite<WindingPlane, 5460u>, Finite<FoldingPlane, 1920u>,
    Finite<FillingPlanes, 3840u>, Finite<FillingBox, 1500u>,
    Finite<UnfoldingVoxel, 2100u>, Finite<RisingPyramid, 1200u>,
    Finite<Sparkle, 3040u>, Finite<Eraser, 12000u>,
    Finite<PressedVoxels, 1400u>, Finite<DroppingLayer, 2100u>,
    Finite<CornerCubes, 1440u>, Finite<NewtonsCradle, 980u>,
    Finite<HilbertCurve, 10240u>, Finite<Fireworks, 1440u>,
    Finite<SortedColumns, 5040u>, Finite<Jellyfish, 8320u>,
    Finite<Flower, 10800u>, Finite<Volcano, 9500u>, Finite<Dominoes, 4400u>,
    Finite<LangtonsAnt, 30000u>, Finite<RocketLaunch, 10800u>,
    Finite<Dandelion, 11500u>>;

// The effects the table says are never done.
using EndlessEffects = ::testing::Types<
    SineWave, CosineSurface, SpinningPlane, Helix, Rain, DigitalRain, Equalizer,
    FallingBlocks, Tornado, Fire, Fountain, Bubbles, LifeHistory, TurningSlices,
    Swarm, SoundWave, SpinningSlab, TwistedPlane, SpinningFrame, TippingPlane,
    TogglingPoint, SwingingBalls, WanderingSphere, LoopingBall, Atom,
    ChristmasTree, SpinningSmiley, CirclingArrow, WanderingLine, Ripples,
    SidewaysWave, LissajousTrail, Snake, Metaballs, Starfield, OrbitingBalls,
    TwistingSurface, Radar, Bird, LifeInSpace, Plasma, Gyroid, Sandpile,
    TorusKnot, WaterSurface, Snakes, Tesseract, BlackHole, Aquarium,
    MorphingSolids, MarbleRun, RollerCoaster, BeatingHeart, Tunnel, Butterfly,
    Galaxy, LorenzAttractor, SloshingWater, Fireflies, DoublePendulum,
    SpinningTop, ForestFire, FerrisWheel, MoebiusStrip, IsingModel, RollingCube,
    VibratingPlate, Inchworm, Dna, WindTurbine, Carousel, Spring, Umbrella,
    Sailboat, HotAirBalloon, Lighthouse, Flag, Crane, Candle>;

// The playlist of examples/Effects, its effects in its order.
using EffectsShow = Playlist<
    SineWave, BouncingPlane, PulsingCube, PulsingSphere, CosineSurface,
    SpinningPlane, Helix, PendulumWave, BouncingBall, Heartbeat, Rain,
    RandomFill, Lightning, Splash, DigitalRain, UpAndDown, Hourglass, Equalizer,
    FallingBlocks, GrowingBox, BouncingBox, DiagonalPlane, NestedCubes, Tornado,
    Fire, BitPatterns, TurningWireframe, Fountain, SettlingSnow, Bubbles,
    SlidingCubes, LifeHistory, TurningSlices, Swarm, SoundWave, Dice, Pong,
    SpinningSlab, TwistedPlane, SpinningFrame, WindingPlane, TippingPlane,
    FoldingPlane, FillingPlanes, FillingBox, UnfoldingVoxel, RisingPyramid,
    Sparkle, TogglingPoint, Eraser, PressedVoxels, DroppingLayer, SwingingBalls,
    WanderingSphere, LoopingBall, CornerCubes, NewtonsCradle, Atom,
    ChristmasTree, SpinningSmiley, CirclingArrow, WanderingLine, Ripples,
    SidewaysWave, LissajousTrail, HilbertCurve, Fireworks, Snake, Metaballs,
    Starfield, OrbitingBalls, TwistingSurface, SortedColumns, Radar, Bird,
    Crystal, Jellyfish, Pipes, LifeInSpace, Plasma, Gyroid, Flower, Sandpile,
    TorusKnot, WaterSurface, Maze, Snakes, Tesseract, BlackHole, Volcano,
    Aquarium, MorphingSolids, MarbleRun, RollerCoaster, Dominoes, BeatingHeart,
    Tunnel, SpaceInvaders, LangtonsAnt, Butterfly, Galaxy, LorenzAttractor,
    SloshingWater, Fireflies, DoublePendulum, RocketLaunch, SpinningTop,
    ForestFire, Dandelion, FerrisWheel, MoebiusStrip, IsingModel, RollingCube,
    VibratingPlate, Inchworm, Dna, WindTurbine, Carousel, Spring, Umbrella,
    Sailboat, HotAirBalloon, Lighthouse, Flag, Crane, Candle>;

// The playlist of examples/FewEffects, its effects in its order.
using FewEffectsShow = Playlist<SineWave, BouncingPlane, PulsingCube, Helix,
                                Rain, Heartbeat, Fireworks, Snake>;

template <typename Effect>
class EffectsTest : public CleanBoard {};

template <typename Case>
class FiniteEffectsTest : public CleanBoard {};

template <typename Effect>
class EndlessEffectsTest : public CleanBoard {};

class PlayingEffectsTest : public CleanBoard {
 protected:
  // Leaves the entries of `show` from `first` up to `target` out, and skips the
  // one that plays, the one before `first`, so that `target` plays next.
  template <typename Show>
  static void SkipTo(Show& show, size_t first, size_t target) {
    for (size_t position{first}; position < target; position++) {
      EXPECT_EQ(show.SetFavourite(position, false), utl::Status::Ok());
    }
    show.Skip();
  }
};

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_COMPONENT_EFFECTSFIXTURE_H_

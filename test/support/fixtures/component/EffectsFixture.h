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
#include "test/support/board.h"
#include "test/support/each_effect.h"

namespace ledcube {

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
    Sailboat, HotAirBalloon, Lighthouse, Flag, Crane, Candle, Saturn, Spider,
    Trampoline, Seasons, Gyroscope, Pumpjack, Staircase, Kite, WaterWheel,
    Slinky, HanoiTowers, MoonPhases, Helicopter, NorthernLights, YoYo,
    Metronome, Submarine, Well, Frog, MengerSponge, Drawbridge, SolarEclipse,
    Whale, LavaLamp, Octopus, Lift, Popcorn, Parachutist, Seesaw, Chick,
    Mushroom, Snail, ConveyorBelt, DripstoneCave, KnightsTour, EightQueens,
    Percolation, Caterpillar, ShadowLetters, MeltingCrystal, PlasmaBall,
    CellDivision>;

// The playlist of examples/FewEffects, its effects in its order.
using FewEffectsShow = Playlist<SineWave, BouncingPlane, PulsingCube, Helix,
                                Rain, Heartbeat, Fireworks, Snake>;

template <typename Effect>
class EffectsDoneByChanceTest : public EachEffectOnABoard {};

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

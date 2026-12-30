// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the simulator plays, in the terminal and in the browser alike.

#ifndef LEDCUBE_SIM_SHOW_H_
#define LEDCUBE_SIM_SHOW_H_

#include <Utl.h>
#include <stdint.h>
#include <utl/array.h>
#include <utl/attributes.h>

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
#include "ledcube/effect/Caterpillar.h"
#include "ledcube/effect/CellDivision.h"
#include "ledcube/effect/Chick.h"
#include "ledcube/effect/ChristmasTree.h"
#include "ledcube/effect/CirclingArrow.h"
#include "ledcube/effect/ConveyorBelt.h"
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
#include "ledcube/effect/Drawbridge.h"
#include "ledcube/effect/DripstoneCave.h"
#include "ledcube/effect/DroppingLayer.h"
#include "ledcube/effect/EightQueens.h"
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
#include "ledcube/effect/Frog.h"
#include "ledcube/effect/Galaxy.h"
#include "ledcube/effect/GrowingBox.h"
#include "ledcube/effect/Gyroid.h"
#include "ledcube/effect/Gyroscope.h"
#include "ledcube/effect/HanoiTowers.h"
#include "ledcube/effect/Heartbeat.h"
#include "ledcube/effect/Helicopter.h"
#include "ledcube/effect/Helix.h"
#include "ledcube/effect/HilbertCurve.h"
#include "ledcube/effect/HotAirBalloon.h"
#include "ledcube/effect/Hourglass.h"
#include "ledcube/effect/Inchworm.h"
#include "ledcube/effect/IsingModel.h"
#include "ledcube/effect/Jellyfish.h"
#include "ledcube/effect/Kite.h"
#include "ledcube/effect/KnightsTour.h"
#include "ledcube/effect/LangtonsAnt.h"
#include "ledcube/effect/LavaLamp.h"
#include "ledcube/effect/LifeHistory.h"
#include "ledcube/effect/LifeInSpace.h"
#include "ledcube/effect/Lift.h"
#include "ledcube/effect/Lighthouse.h"
#include "ledcube/effect/Lightning.h"
#include "ledcube/effect/LissajousTrail.h"
#include "ledcube/effect/LoopingBall.h"
#include "ledcube/effect/LorenzAttractor.h"
#include "ledcube/effect/MarbleRun.h"
#include "ledcube/effect/Maze.h"
#include "ledcube/effect/MeltingCrystal.h"
#include "ledcube/effect/MengerSponge.h"
#include "ledcube/effect/Metaballs.h"
#include "ledcube/effect/Metronome.h"
#include "ledcube/effect/MoebiusStrip.h"
#include "ledcube/effect/MoonPhases.h"
#include "ledcube/effect/MorphingSolids.h"
#include "ledcube/effect/Mushroom.h"
#include "ledcube/effect/NestedCubes.h"
#include "ledcube/effect/NewtonsCradle.h"
#include "ledcube/effect/NorthernLights.h"
#include "ledcube/effect/Octopus.h"
#include "ledcube/effect/OrbitingBalls.h"
#include "ledcube/effect/Parachutist.h"
#include "ledcube/effect/PendulumWave.h"
#include "ledcube/effect/Percolation.h"
#include "ledcube/effect/Pipes.h"
#include "ledcube/effect/Plasma.h"
#include "ledcube/effect/PlasmaBall.h"
#include "ledcube/effect/Pong.h"
#include "ledcube/effect/Popcorn.h"
#include "ledcube/effect/PressedVoxels.h"
#include "ledcube/effect/PulsingCube.h"
#include "ledcube/effect/PulsingSphere.h"
#include "ledcube/effect/Pumpjack.h"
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
#include "ledcube/effect/Saturn.h"
#include "ledcube/effect/Seasons.h"
#include "ledcube/effect/Seesaw.h"
#include "ledcube/effect/SettlingSnow.h"
#include "ledcube/effect/ShadowLetters.h"
#include "ledcube/effect/SidewaysWave.h"
#include "ledcube/effect/SineWave.h"
#include "ledcube/effect/SlidingCubes.h"
#include "ledcube/effect/Slinky.h"
#include "ledcube/effect/SloshingWater.h"
#include "ledcube/effect/Snail.h"
#include "ledcube/effect/Snake.h"
#include "ledcube/effect/Snakes.h"
#include "ledcube/effect/SolarEclipse.h"
#include "ledcube/effect/SortedColumns.h"
#include "ledcube/effect/SoundWave.h"
#include "ledcube/effect/SpaceInvaders.h"
#include "ledcube/effect/Sparkle.h"
#include "ledcube/effect/Spider.h"
#include "ledcube/effect/SpinningFrame.h"
#include "ledcube/effect/SpinningPlane.h"
#include "ledcube/effect/SpinningSlab.h"
#include "ledcube/effect/SpinningSmiley.h"
#include "ledcube/effect/SpinningTop.h"
#include "ledcube/effect/Splash.h"
#include "ledcube/effect/Spring.h"
#include "ledcube/effect/Staircase.h"
#include "ledcube/effect/Starfield.h"
#include "ledcube/effect/Submarine.h"
#include "ledcube/effect/Swarm.h"
#include "ledcube/effect/SwingingBalls.h"
#include "ledcube/effect/Tesseract.h"
#include "ledcube/effect/TippingPlane.h"
#include "ledcube/effect/TogglingPoint.h"
#include "ledcube/effect/Tornado.h"
#include "ledcube/effect/TorusKnot.h"
#include "ledcube/effect/Trampoline.h"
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
#include "ledcube/effect/WaterWheel.h"
#include "ledcube/effect/Well.h"
#include "ledcube/effect/Whale.h"
#include "ledcube/effect/WindTurbine.h"
#include "ledcube/effect/WindingPlane.h"
#include "ledcube/effect/YoYo.h"
#include "sim/Greeting.h"

namespace ledcube::sim {

/*
 * The library's animations as a sketch would play them, with transitions:
 * SineWave, the greeting, then every effect, and again.
 */
class Show {
 public:
  // What the show has to play, by its numbers.
  using Animations = Playlist<
      SineWave, Greeting, BouncingPlane, PulsingCube, PulsingSphere,
      CosineSurface, SpinningPlane, Helix, PendulumWave, BouncingBall,
      Heartbeat, Rain, RandomFill, Lightning, Splash, DigitalRain, UpAndDown,
      Hourglass, Equalizer, FallingBlocks, GrowingBox, BouncingBox,
      DiagonalPlane, NestedCubes, Tornado, Fire, BitPatterns, TurningWireframe,
      Fountain, SettlingSnow, Bubbles, SlidingCubes, LifeHistory, TurningSlices,
      Swarm, SoundWave, Dice, Pong, SpinningSlab, TwistedPlane, SpinningFrame,
      WindingPlane, TippingPlane, FoldingPlane, FillingPlanes, FillingBox,
      UnfoldingVoxel, RisingPyramid, Sparkle, TogglingPoint, Eraser,
      PressedVoxels, DroppingLayer, SwingingBalls, WanderingSphere, LoopingBall,
      CornerCubes, NewtonsCradle, Atom, ChristmasTree, SpinningSmiley,
      CirclingArrow, WanderingLine, Ripples, SidewaysWave, LissajousTrail,
      HilbertCurve, Fireworks, Snake, Metaballs, Starfield, OrbitingBalls,
      TwistingSurface, SortedColumns, Radar, Bird, Crystal, Jellyfish, Pipes,
      LifeInSpace, Plasma, Gyroid, Flower, Sandpile, TorusKnot, WaterSurface,
      Maze, Snakes, Tesseract, BlackHole, Volcano, Aquarium, MorphingSolids,
      MarbleRun, RollerCoaster, Dominoes, BeatingHeart, Tunnel, SpaceInvaders,
      LangtonsAnt, Butterfly, Galaxy, LorenzAttractor, SloshingWater, Fireflies,
      DoublePendulum, RocketLaunch, SpinningTop, ForestFire, Dandelion,
      FerrisWheel, MoebiusStrip, IsingModel, RollingCube, VibratingPlate,
      Inchworm, Dna, WindTurbine, Carousel, Spring, Umbrella, Sailboat,
      HotAirBalloon, Lighthouse, Flag, Crane, Candle, Saturn, Spider,
      Trampoline, Seasons, Gyroscope, Pumpjack, Staircase, Kite, WaterWheel,
      Slinky, HanoiTowers, MoonPhases, Helicopter, NorthernLights, YoYo,
      Metronome, Submarine, Well, Frog, MengerSponge, Drawbridge, SolarEclipse,
      Whale, LavaLamp, Octopus, Lift, Popcorn, Parachutist, Seesaw, Chick,
      Mushroom, Snail, ConveyorBelt, DripstoneCave, KnightsTour, EightQueens,
      Percolation, Caterpillar, ShadowLetters, MeltingCrystal, PlasmaBall,
      CellDivision>;

  // What it plays, in this order.
  static utl::array<PlaylistEntry, 169> const kEntries;

  Show();

  // Plays on at `now`, as a sketch's loop() does with millis().
  template <typename Cube>
  void Update(Cube& cube, uint32_t now) {
    // Refused while the frame drawn before waits to be shown: drawn again at
    // the next call.
    utl::Discard(playlist_.Update(cube, now));
  }

 private:
  Animations playlist_;
};

}  // namespace ledcube::sim

#endif  // LEDCUBE_SIM_SHOW_H_

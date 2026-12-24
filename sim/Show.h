// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the simulator plays, in the terminal and in the browser alike.

#ifndef LEDCUBE_SIM_SHOW_H_
#define LEDCUBE_SIM_SHOW_H_

#include <stdint.h>

#include "ledcube/animation/Playlist.h"
#include "ledcube/attributes.h"
#include "ledcube/effect/Atom.h"
#include "ledcube/effect/BitPatterns.h"
#include "ledcube/effect/BouncingBall.h"
#include "ledcube/effect/BouncingBox.h"
#include "ledcube/effect/BouncingPlane.h"
#include "ledcube/effect/Bubbles.h"
#include "ledcube/effect/ChristmasTree.h"
#include "ledcube/effect/CirclingArrow.h"
#include "ledcube/effect/CornerCubes.h"
#include "ledcube/effect/CosineSurface.h"
#include "ledcube/effect/DiagonalPlane.h"
#include "ledcube/effect/Dice.h"
#include "ledcube/effect/DigitalRain.h"
#include "ledcube/effect/DroppingLayer.h"
#include "ledcube/effect/Equalizer.h"
#include "ledcube/effect/Eraser.h"
#include "ledcube/effect/FallingBlocks.h"
#include "ledcube/effect/FillingBox.h"
#include "ledcube/effect/FillingPlanes.h"
#include "ledcube/effect/Fire.h"
#include "ledcube/effect/FoldingPlane.h"
#include "ledcube/effect/Fountain.h"
#include "ledcube/effect/GrowingBox.h"
#include "ledcube/effect/Heartbeat.h"
#include "ledcube/effect/Helix.h"
#include "ledcube/effect/HilbertCurve.h"
#include "ledcube/effect/Hourglass.h"
#include "ledcube/effect/LifeHistory.h"
#include "ledcube/effect/Lightning.h"
#include "ledcube/effect/LissajousTrail.h"
#include "ledcube/effect/LoopingBall.h"
#include "ledcube/effect/NestedCubes.h"
#include "ledcube/effect/NewtonsCradle.h"
#include "ledcube/effect/PendulumWave.h"
#include "ledcube/effect/Pong.h"
#include "ledcube/effect/PressedVoxels.h"
#include "ledcube/effect/PulsingCube.h"
#include "ledcube/effect/PulsingSphere.h"
#include "ledcube/effect/Rain.h"
#include "ledcube/effect/RandomFill.h"
#include "ledcube/effect/Ripples.h"
#include "ledcube/effect/RisingPyramid.h"
#include "ledcube/effect/SettlingSnow.h"
#include "ledcube/effect/SidewaysWave.h"
#include "ledcube/effect/SineWave.h"
#include "ledcube/effect/SlidingCubes.h"
#include "ledcube/effect/SoundWave.h"
#include "ledcube/effect/Sparkle.h"
#include "ledcube/effect/SpinningFrame.h"
#include "ledcube/effect/SpinningPlane.h"
#include "ledcube/effect/SpinningSlab.h"
#include "ledcube/effect/SpinningSmiley.h"
#include "ledcube/effect/Splash.h"
#include "ledcube/effect/Swarm.h"
#include "ledcube/effect/SwingingBalls.h"
#include "ledcube/effect/TippingPlane.h"
#include "ledcube/effect/TogglingPoint.h"
#include "ledcube/effect/Tornado.h"
#include "ledcube/effect/TurningSlices.h"
#include "ledcube/effect/TurningWireframe.h"
#include "ledcube/effect/TwistedPlane.h"
#include "ledcube/effect/UnfoldingVoxel.h"
#include "ledcube/effect/UpAndDown.h"
#include "ledcube/effect/WanderingLine.h"
#include "ledcube/effect/WanderingSphere.h"
#include "ledcube/effect/WindingPlane.h"
#include "sim/Greeting.h"

namespace ledcube::sim {

/*
 * The library's animations as a sketch would play them, with transitions:
 * SineWave, the greeting, then the effects but three that a playlist has no
 * entry left for, and again; Show.cpp lists them.
 */
class Show {
 public:
  Show();

  // Plays on at `now`, as a sketch's loop() does with millis().
  template <typename Cube>
  void Update(Cube& cube, uint32_t now) {
    // Refused while the frame drawn before waits to be shown: drawn again at
    // the next call.
    Discard(playlist_.Update(cube, now));
  }

 private:
  Playlist<SineWave, Greeting, BouncingPlane, PulsingCube, PulsingSphere,
           CosineSurface, SpinningPlane, Helix, PendulumWave, BouncingBall,
           Heartbeat, Rain, RandomFill, Lightning, Splash, DigitalRain,
           UpAndDown, Hourglass, Equalizer, FallingBlocks, GrowingBox,
           BouncingBox, DiagonalPlane, NestedCubes, Tornado, Fire, BitPatterns,
           TurningWireframe, Fountain, SettlingSnow, Bubbles, SlidingCubes,
           LifeHistory, TurningSlices, Swarm, SoundWave, Dice, Pong,
           SpinningSlab, TwistedPlane, WindingPlane, TippingPlane, FoldingPlane,
           FillingPlanes, UnfoldingVoxel, RisingPyramid, Sparkle, TogglingPoint,
           Eraser, PressedVoxels, DroppingLayer, SwingingBalls, WanderingSphere,
           CornerCubes, NewtonsCradle, Atom, ChristmasTree, SpinningSmiley,
           CirclingArrow, WanderingLine, Ripples, SidewaysWave, LissajousTrail,
           HilbertCurve>
      playlist_;
};

}  // namespace ledcube::sim

#endif  // LEDCUBE_SIM_SHOW_H_

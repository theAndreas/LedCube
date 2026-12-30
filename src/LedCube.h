// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief The header a sketch includes, before any other of the library.
 *
 * It includes all of the library. arduino-cli finds a library only by a
 * header that lies directly in its `src/`, not by one in a folder below, and
 * it goes through a sketch's includes in order. Once this header has found
 * the library, `src/` is on the include path, and a header below it can be
 * included by its path in every file after it.
 */

/*
 * The name is the library's, as Arduino expects, not lower case as Google's.
 * The export pragmas tell clang-tidy's include-cleaner that this header
 * provides what it includes.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_H_
#define LEDCUBE_SRC_LEDCUBE_H_

#include "ledcube/LedCube.h"                  // IWYU pragma: export
#include "ledcube/animation/Animation.h"      // IWYU pragma: export
#include "ledcube/animation/Player.h"         // IWYU pragma: export
#include "ledcube/animation/Playlist.h"       // IWYU pragma: export
#include "ledcube/effect/AnalogClock.h"       // IWYU pragma: export
#include "ledcube/effect/Aquarium.h"          // IWYU pragma: export
#include "ledcube/effect/Atom.h"              // IWYU pragma: export
#include "ledcube/effect/BeatingHeart.h"      // IWYU pragma: export
#include "ledcube/effect/Bird.h"              // IWYU pragma: export
#include "ledcube/effect/BitPatterns.h"       // IWYU pragma: export
#include "ledcube/effect/BlackHole.h"         // IWYU pragma: export
#include "ledcube/effect/BouncingBall.h"      // IWYU pragma: export
#include "ledcube/effect/BouncingBox.h"       // IWYU pragma: export
#include "ledcube/effect/BouncingPlane.h"     // IWYU pragma: export
#include "ledcube/effect/Bubbles.h"           // IWYU pragma: export
#include "ledcube/effect/Butterfly.h"         // IWYU pragma: export
#include "ledcube/effect/Candle.h"            // IWYU pragma: export
#include "ledcube/effect/Carousel.h"          // IWYU pragma: export
#include "ledcube/effect/Caterpillar.h"       // IWYU pragma: export
#include "ledcube/effect/CellDivision.h"      // IWYU pragma: export
#include "ledcube/effect/Chick.h"             // IWYU pragma: export
#include "ledcube/effect/ChristmasTree.h"     // IWYU pragma: export
#include "ledcube/effect/CirclingArrow.h"     // IWYU pragma: export
#include "ledcube/effect/ConveyorBelt.h"      // IWYU pragma: export
#include "ledcube/effect/CornerCubes.h"       // IWYU pragma: export
#include "ledcube/effect/CosineSurface.h"     // IWYU pragma: export
#include "ledcube/effect/Crane.h"             // IWYU pragma: export
#include "ledcube/effect/Crystal.h"           // IWYU pragma: export
#include "ledcube/effect/Dandelion.h"         // IWYU pragma: export
#include "ledcube/effect/DiagonalPlane.h"     // IWYU pragma: export
#include "ledcube/effect/Dice.h"              // IWYU pragma: export
#include "ledcube/effect/DigitalRain.h"       // IWYU pragma: export
#include "ledcube/effect/Dna.h"               // IWYU pragma: export
#include "ledcube/effect/Dominoes.h"          // IWYU pragma: export
#include "ledcube/effect/DoublePendulum.h"    // IWYU pragma: export
#include "ledcube/effect/Drawbridge.h"        // IWYU pragma: export
#include "ledcube/effect/DripstoneCave.h"     // IWYU pragma: export
#include "ledcube/effect/DroppingLayer.h"     // IWYU pragma: export
#include "ledcube/effect/EightQueens.h"       // IWYU pragma: export
#include "ledcube/effect/Equalizer.h"         // IWYU pragma: export
#include "ledcube/effect/Eraser.h"            // IWYU pragma: export
#include "ledcube/effect/FallingBlocks.h"     // IWYU pragma: export
#include "ledcube/effect/FerrisWheel.h"       // IWYU pragma: export
#include "ledcube/effect/FillingBox.h"        // IWYU pragma: export
#include "ledcube/effect/FillingPlanes.h"     // IWYU pragma: export
#include "ledcube/effect/Fire.h"              // IWYU pragma: export
#include "ledcube/effect/Fireflies.h"         // IWYU pragma: export
#include "ledcube/effect/Fireworks.h"         // IWYU pragma: export
#include "ledcube/effect/Flag.h"              // IWYU pragma: export
#include "ledcube/effect/Flower.h"            // IWYU pragma: export
#include "ledcube/effect/FoldingPlane.h"      // IWYU pragma: export
#include "ledcube/effect/ForestFire.h"        // IWYU pragma: export
#include "ledcube/effect/Fountain.h"          // IWYU pragma: export
#include "ledcube/effect/Frog.h"              // IWYU pragma: export
#include "ledcube/effect/Galaxy.h"            // IWYU pragma: export
#include "ledcube/effect/GrowingBox.h"        // IWYU pragma: export
#include "ledcube/effect/Gyroid.h"            // IWYU pragma: export
#include "ledcube/effect/Gyroscope.h"         // IWYU pragma: export
#include "ledcube/effect/HanoiTowers.h"       // IWYU pragma: export
#include "ledcube/effect/Heartbeat.h"         // IWYU pragma: export
#include "ledcube/effect/Helicopter.h"        // IWYU pragma: export
#include "ledcube/effect/Helix.h"             // IWYU pragma: export
#include "ledcube/effect/HilbertCurve.h"      // IWYU pragma: export
#include "ledcube/effect/HotAirBalloon.h"     // IWYU pragma: export
#include "ledcube/effect/Hourglass.h"         // IWYU pragma: export
#include "ledcube/effect/Inchworm.h"          // IWYU pragma: export
#include "ledcube/effect/IsingModel.h"        // IWYU pragma: export
#include "ledcube/effect/Jellyfish.h"         // IWYU pragma: export
#include "ledcube/effect/Kite.h"              // IWYU pragma: export
#include "ledcube/effect/KnightsTour.h"       // IWYU pragma: export
#include "ledcube/effect/LangtonsAnt.h"       // IWYU pragma: export
#include "ledcube/effect/LavaLamp.h"          // IWYU pragma: export
#include "ledcube/effect/LifeHistory.h"       // IWYU pragma: export
#include "ledcube/effect/LifeInSpace.h"       // IWYU pragma: export
#include "ledcube/effect/Lift.h"              // IWYU pragma: export
#include "ledcube/effect/Lighthouse.h"        // IWYU pragma: export
#include "ledcube/effect/Lightning.h"         // IWYU pragma: export
#include "ledcube/effect/LissajousTrail.h"    // IWYU pragma: export
#include "ledcube/effect/LoopingBall.h"       // IWYU pragma: export
#include "ledcube/effect/LorenzAttractor.h"   // IWYU pragma: export
#include "ledcube/effect/MarbleRun.h"         // IWYU pragma: export
#include "ledcube/effect/Maze.h"              // IWYU pragma: export
#include "ledcube/effect/MeltingCrystal.h"    // IWYU pragma: export
#include "ledcube/effect/MengerSponge.h"      // IWYU pragma: export
#include "ledcube/effect/Metaballs.h"         // IWYU pragma: export
#include "ledcube/effect/Metronome.h"         // IWYU pragma: export
#include "ledcube/effect/MoebiusStrip.h"      // IWYU pragma: export
#include "ledcube/effect/MoonPhases.h"        // IWYU pragma: export
#include "ledcube/effect/MorphingSolids.h"    // IWYU pragma: export
#include "ledcube/effect/Mushroom.h"          // IWYU pragma: export
#include "ledcube/effect/NestedCubes.h"       // IWYU pragma: export
#include "ledcube/effect/NewtonsCradle.h"     // IWYU pragma: export
#include "ledcube/effect/NorthernLights.h"    // IWYU pragma: export
#include "ledcube/effect/Octopus.h"           // IWYU pragma: export
#include "ledcube/effect/OrbitingBalls.h"     // IWYU pragma: export
#include "ledcube/effect/Parachutist.h"       // IWYU pragma: export
#include "ledcube/effect/PendulumWave.h"      // IWYU pragma: export
#include "ledcube/effect/Percolation.h"       // IWYU pragma: export
#include "ledcube/effect/Pipes.h"             // IWYU pragma: export
#include "ledcube/effect/Plasma.h"            // IWYU pragma: export
#include "ledcube/effect/PlasmaBall.h"        // IWYU pragma: export
#include "ledcube/effect/Pong.h"              // IWYU pragma: export
#include "ledcube/effect/Popcorn.h"           // IWYU pragma: export
#include "ledcube/effect/PressedVoxels.h"     // IWYU pragma: export
#include "ledcube/effect/PulsingCube.h"       // IWYU pragma: export
#include "ledcube/effect/PulsingSphere.h"     // IWYU pragma: export
#include "ledcube/effect/Pumpjack.h"          // IWYU pragma: export
#include "ledcube/effect/Radar.h"             // IWYU pragma: export
#include "ledcube/effect/Rain.h"              // IWYU pragma: export
#include "ledcube/effect/RandomFill.h"        // IWYU pragma: export
#include "ledcube/effect/Ripples.h"           // IWYU pragma: export
#include "ledcube/effect/RisingPyramid.h"     // IWYU pragma: export
#include "ledcube/effect/RocketLaunch.h"      // IWYU pragma: export
#include "ledcube/effect/RollerCoaster.h"     // IWYU pragma: export
#include "ledcube/effect/RollingCube.h"       // IWYU pragma: export
#include "ledcube/effect/Sailboat.h"          // IWYU pragma: export
#include "ledcube/effect/Sandpile.h"          // IWYU pragma: export
#include "ledcube/effect/Saturn.h"            // IWYU pragma: export
#include "ledcube/effect/Seasons.h"           // IWYU pragma: export
#include "ledcube/effect/Seesaw.h"            // IWYU pragma: export
#include "ledcube/effect/SettlingSnow.h"      // IWYU pragma: export
#include "ledcube/effect/ShadowLetters.h"     // IWYU pragma: export
#include "ledcube/effect/SidewaysWave.h"      // IWYU pragma: export
#include "ledcube/effect/SineWave.h"          // IWYU pragma: export
#include "ledcube/effect/SlidingCubes.h"      // IWYU pragma: export
#include "ledcube/effect/Slinky.h"            // IWYU pragma: export
#include "ledcube/effect/SloshingWater.h"     // IWYU pragma: export
#include "ledcube/effect/Snail.h"             // IWYU pragma: export
#include "ledcube/effect/Snake.h"             // IWYU pragma: export
#include "ledcube/effect/Snakes.h"            // IWYU pragma: export
#include "ledcube/effect/SolarEclipse.h"      // IWYU pragma: export
#include "ledcube/effect/SortedColumns.h"     // IWYU pragma: export
#include "ledcube/effect/SoundWave.h"         // IWYU pragma: export
#include "ledcube/effect/SpaceInvaders.h"     // IWYU pragma: export
#include "ledcube/effect/Sparkle.h"           // IWYU pragma: export
#include "ledcube/effect/Spider.h"            // IWYU pragma: export
#include "ledcube/effect/SpinningFrame.h"     // IWYU pragma: export
#include "ledcube/effect/SpinningPlane.h"     // IWYU pragma: export
#include "ledcube/effect/SpinningSlab.h"      // IWYU pragma: export
#include "ledcube/effect/SpinningSmiley.h"    // IWYU pragma: export
#include "ledcube/effect/SpinningTop.h"       // IWYU pragma: export
#include "ledcube/effect/Splash.h"            // IWYU pragma: export
#include "ledcube/effect/Spring.h"            // IWYU pragma: export
#include "ledcube/effect/Staircase.h"         // IWYU pragma: export
#include "ledcube/effect/Starfield.h"         // IWYU pragma: export
#include "ledcube/effect/Submarine.h"         // IWYU pragma: export
#include "ledcube/effect/Swarm.h"             // IWYU pragma: export
#include "ledcube/effect/SwingingBalls.h"     // IWYU pragma: export
#include "ledcube/effect/Tesseract.h"         // IWYU pragma: export
#include "ledcube/effect/TippingPlane.h"      // IWYU pragma: export
#include "ledcube/effect/TogglingPoint.h"     // IWYU pragma: export
#include "ledcube/effect/Tornado.h"           // IWYU pragma: export
#include "ledcube/effect/TorusKnot.h"         // IWYU pragma: export
#include "ledcube/effect/Trampoline.h"        // IWYU pragma: export
#include "ledcube/effect/Tunnel.h"            // IWYU pragma: export
#include "ledcube/effect/TurningSlices.h"     // IWYU pragma: export
#include "ledcube/effect/TurningWireframe.h"  // IWYU pragma: export
#include "ledcube/effect/TwistedPlane.h"      // IWYU pragma: export
#include "ledcube/effect/TwistingSurface.h"   // IWYU pragma: export
#include "ledcube/effect/Umbrella.h"          // IWYU pragma: export
#include "ledcube/effect/UnfoldingVoxel.h"    // IWYU pragma: export
#include "ledcube/effect/UpAndDown.h"         // IWYU pragma: export
#include "ledcube/effect/VibratingPlate.h"    // IWYU pragma: export
#include "ledcube/effect/Volcano.h"           // IWYU pragma: export
#include "ledcube/effect/WanderingLine.h"     // IWYU pragma: export
#include "ledcube/effect/WanderingSphere.h"   // IWYU pragma: export
#include "ledcube/effect/WaterSurface.h"      // IWYU pragma: export
#include "ledcube/effect/WaterWheel.h"        // IWYU pragma: export
#include "ledcube/effect/Well.h"              // IWYU pragma: export
#include "ledcube/effect/Whale.h"             // IWYU pragma: export
#include "ledcube/effect/WindTurbine.h"       // IWYU pragma: export
#include "ledcube/effect/WindingPlane.h"      // IWYU pragma: export
#include "ledcube/effect/WiringCheck.h"       // IWYU pragma: export
#include "ledcube/effect/YoYo.h"              // IWYU pragma: export
#include "ledcube/effect/random.h"            // IWYU pragma: export
#include "ledcube/graphics/draw.h"            // IWYU pragma: export
#include "ledcube/graphics/transform.h"       // IWYU pragma: export
#include "ledcube/math/Xorshift32.h"          // IWYU pragma: export
#include "ledcube/math/distance.h"            // IWYU pragma: export
#include "ledcube/math/sine.h"                // IWYU pragma: export
#include "ledcube/picture/Pen.h"              // IWYU pragma: export
#include "ledcube/picture/Picture.h"          // IWYU pragma: export
#include "ledcube/text/ArrivingText.h"        // IWYU pragma: export
#include "ledcube/text/CirclingText.h"        // IWYU pragma: export
#include "ledcube/text/CirclingTime.h"        // IWYU pragma: export
#include "ledcube/text/FlyingText.h"          // IWYU pragma: export
#include "ledcube/text/ScrollingText.h"       // IWYU pragma: export
#include "ledcube/text/TimeOfDay.h"           // IWYU pragma: export
#include "ledcube/text/TurningCharacters.h"   // IWYU pragma: export
// The controllers whose timers the library drives: the Uno's and the Mega's by
// AtmegaTimer, those of an STM32 by its core.
#if defined(__AVR_ATmega328P__) || defined(__AVR_ATmega2560__) || \
    defined(ARDUINO_ARCH_STM32)
#include "ledcube/hardware/BamTimer.h"  // IWYU pragma: export
#include "ledcube/hardware/Timer.h"     // IWYU pragma: export
#endif
// AtmegaTimer's alone.
#if defined(__AVR_ATmega328P__) || defined(__AVR_ATmega2560__)
#include "ledcube/platform/avr/OeBamTimer.h"  // IWYU pragma: export
#include "ledcube/platform/avr/OeTimer.h"     // IWYU pragma: export
#endif

#endif  // LEDCUBE_SRC_LEDCUBE_H_

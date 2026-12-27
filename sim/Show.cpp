// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "sim/Show.h"

#include <avr/pgmspace.h>
#include <stdint.h>
#include <utl/array.h>
#include <utl/flash_span.h>

#include "ledcube/animation/Playlist.h"
#include "ledcube/animation/Transition.h"

namespace ledcube::sim {

namespace {

/*
 * The wave for 10 s, after a dissolve of 1 s, then the greeting once, after a
 * wipe down of 0.8 s, which wipes the wave away, as the greeting starts dark;
 * then the plane twice, the sphere three times, the surface for 10 s, the
 * spinning plane and the helix for 8 s, the pendulums and the ball once, the
 * heart four beats, the rain for 10 s, the random fill once, four strikes of
 * lightning, three splashes, the digital rain for 10 s, the voxels up and down
 * once, the hourglass twice, the equalizer for 10 s, the falling blocks for 20
 * s, the growing box three times, the bouncing box once, the diagonal plane
 * twice, the nested cubes four times, the tornado for 8 s, the fire for 10 s,
 * the bit patterns once, the turning wireframe once, the fountain for 10 s, the
 * settling snow once, the bubbles for 10 s, the sliding cubes once, the life
 * for 10 s, the turning slices for 10 s, the swarm for 10 s, the sound waves
 * for 10 s, the die thrown twice and a game of pong of 60 s at most; then the
 * effects of examples/MoreEffects as it plays them. Left out are PulsingCube,
 * SpinningSlab, SpinningFrame, WindingPlane, TippingPlane, FillingBox,
 * PressedVoxels, SwingingBalls, WanderingSphere, LoopingBall and SidewaysWave,
 * the likest to others, as a playlist takes 64 entries at most. Each after a
 * transition of its own, or a cut into what starts dark.
 */
constexpr utl::array<PlaylistEntry, 64> kEntries PROGMEM{
    {{0u, 10u, 0u, Transition::kDissolve, 10u},
     {1u, 0u, 1u, Transition::kWipeDown, 8u},
     {2u, 0u, 2u, Transition::kDissolve, 5u},
     {3u, 0u, 3u, Transition::kDissolve, 5u},
     {4u, 10u, 0u, Transition::kWipeUp, 8u},
     {5u, 8u, 0u, Transition::kDissolve, 8u},
     {6u, 8u, 0u, Transition::kWipeAlongY, 5u},
     {7u, 0u, 1u, Transition::kDissolve, 10u},
     {8u, 0u, 1u, Transition::kWipeDown, 5u},
     {9u, 0u, 4u, Transition::kDissolve, 5u},
     {10u, 10u, 0u, Transition::kWipeDown, 5u},
     {11u, 0u, 1u, Transition::kCut, 0u},
     {12u, 0u, 4u, Transition::kCut, 0u},
     {13u, 0u, 3u, Transition::kWipeDown, 5u},
     {14u, 10u, 0u, Transition::kDissolve, 8u},
     {15u, 0u, 1u, Transition::kDissolve, 5u},
     {16u, 0u, 2u, Transition::kWipeDown, 5u},
     {17u, 10u, 0u, Transition::kWipeUp, 5u},
     {18u, 20u, 0u, Transition::kWipeDown, 5u},
     {19u, 0u, 3u, Transition::kCut, 0u},
     {20u, 0u, 1u, Transition::kDissolve, 5u},
     {21u, 0u, 2u, Transition::kWipeAlongX, 5u},
     {22u, 0u, 4u, Transition::kDissolve, 5u},
     {23u, 8u, 0u, Transition::kWipeUp, 5u},
     {24u, 10u, 0u, Transition::kWipeDown, 5u},
     {25u, 0u, 1u, Transition::kDissolve, 5u},
     {26u, 0u, 1u, Transition::kWipeAlongX, 5u},
     {27u, 10u, 0u, Transition::kWipeUp, 5u},
     {28u, 0u, 1u, Transition::kWipeDown, 5u},
     {29u, 10u, 0u, Transition::kDissolve, 5u},
     {30u, 0u, 1u, Transition::kDissolve, 5u},
     {31u, 10u, 0u, Transition::kWipeUp, 5u},
     {32u, 10u, 0u, Transition::kDissolve, 5u},
     {33u, 10u, 0u, Transition::kWipeAlongY, 5u},
     {34u, 10u, 0u, Transition::kWipeAlongX, 5u},
     {35u, 0u, 2u, Transition::kDissolve, 5u},
     {36u, 60u, 1u, Transition::kDissolve, 5u},
     {37u, 8u, 0u, Transition::kDissolve, 5u},
     {38u, 0u, 2u, Transition::kDissolve, 5u},
     {39u, 0u, 1u, Transition::kWipeDown, 5u},
     {40u, 0u, 2u, Transition::kWipeAlongY, 5u},
     {41u, 0u, 3u, Transition::kDissolve, 5u},
     {42u, 0u, 2u, Transition::kWipeUp, 5u},
     {43u, 15u, 0u, Transition::kDissolve, 5u},
     {44u, 0u, 1u, Transition::kWipeAlongX, 5u},
     {45u, 0u, 2u, Transition::kWipeDown, 5u},
     {46u, 0u, 3u, Transition::kWipeUp, 5u},
     {47u, 0u, 8u, Transition::kDissolve, 5u},
     {48u, 8u, 0u, Transition::kWipeAlongX, 5u},
     {49u, 10u, 0u, Transition::kDissolve, 5u},
     {50u, 10u, 0u, Transition::kWipeDown, 5u},
     {51u, 8u, 0u, Transition::kDissolve, 5u},
     {52u, 10u, 0u, Transition::kWipeAlongY, 5u},
     {53u, 10u, 0u, Transition::kDissolve, 5u},
     {54u, 10u, 0u, Transition::kDissolve, 5u},
     {55u, 0u, 1u, Transition::kWipeAlongX, 5u},
     {56u, 0u, 6u, Transition::kDissolve, 5u},
     {57u, 15u, 0u, Transition::kWipeUp, 5u},
     {58u, 15u, 0u, Transition::kDissolve, 5u},
     {59u, 10u, 0u, Transition::kDissolve, 5u},
     {60u, 10u, 0u, Transition::kWipeAlongX, 5u},
     {61u, 10u, 0u, Transition::kDissolve, 5u},
     {62u, 0u, 2u, Transition::kWipeUp, 5u},
     {63u, 12u, 0u, Transition::kDissolve, 5u}}};

}  // namespace

Show::Show() : playlist_{utl::flash_span<PlaylistEntry>{kEntries}} {
  playlist_.UseTransitions();
}

}  // namespace ledcube::sim

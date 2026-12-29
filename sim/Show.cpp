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

/*
 * The wave for 10 s, after a dissolve of 1 s, then the greeting once, after a
 * wipe down of 0.8 s, which wipes the wave away, as the greeting starts dark;
 * then the plane twice, the cube four times, the sphere three times, the
 * surface for 10 s, the spinning plane and the helix for 8 s, the pendulums and
 * the ball once, the heart four beats, the rain for 10 s, the random fill once,
 * four strikes of lightning, three splashes, the digital rain for 10 s, the
 * voxels up and down once, the hourglass twice, the equalizer for 10 s, the
 * falling blocks for 20 s, the growing box three times, the bouncing box once,
 * the diagonal plane twice, the nested cubes four times, the tornado for 8 s,
 * the fire for 10 s, the bit patterns once, the turning wireframe once, the
 * fountain for 10 s, the settling snow once, the bubbles for 10 s, the sliding
 * cubes once, the life for 10 s, the turning slices for 10 s, the swarm for 10
 * s, the sound waves for 10 s, the die thrown twice, a game of pong of 60 s at
 * most and the spinning slab for 8 s; then the other effects as
 * examples/Effects plays them. Each after a transition of its own, or a cut
 * into what starts dark.
 */
constexpr utl::array<PlaylistEntry, 151> Show::kEntries PROGMEM{
    {{0u, 10u, 0u, Transition::kDissolve, 10u},
     {1u, 0u, 1u, Transition::kWipeDown, 8u},
     {2u, 0u, 2u, Transition::kDissolve, 5u},
     {3u, 0u, 4u, Transition::kWipeAlongX, 5u},
     {4u, 0u, 3u, Transition::kDissolve, 5u},
     {5u, 10u, 0u, Transition::kWipeUp, 8u},
     {6u, 8u, 0u, Transition::kDissolve, 8u},
     {7u, 8u, 0u, Transition::kWipeAlongY, 5u},
     {8u, 0u, 1u, Transition::kDissolve, 10u},
     {9u, 0u, 1u, Transition::kWipeDown, 5u},
     {10u, 0u, 4u, Transition::kDissolve, 5u},
     {11u, 10u, 0u, Transition::kWipeDown, 5u},
     {12u, 0u, 1u, Transition::kCut, 0u},
     {13u, 0u, 4u, Transition::kCut, 0u},
     {14u, 0u, 3u, Transition::kWipeDown, 5u},
     {15u, 10u, 0u, Transition::kDissolve, 8u},
     {16u, 0u, 1u, Transition::kDissolve, 5u},
     {17u, 0u, 2u, Transition::kWipeDown, 5u},
     {18u, 10u, 0u, Transition::kWipeUp, 5u},
     {19u, 20u, 0u, Transition::kWipeDown, 5u},
     {20u, 0u, 3u, Transition::kCut, 0u},
     {21u, 0u, 1u, Transition::kDissolve, 5u},
     {22u, 0u, 2u, Transition::kWipeAlongX, 5u},
     {23u, 0u, 4u, Transition::kDissolve, 5u},
     {24u, 8u, 0u, Transition::kWipeUp, 5u},
     {25u, 10u, 0u, Transition::kWipeDown, 5u},
     {26u, 0u, 1u, Transition::kDissolve, 5u},
     {27u, 0u, 1u, Transition::kWipeAlongX, 5u},
     {28u, 10u, 0u, Transition::kWipeUp, 5u},
     {29u, 0u, 1u, Transition::kWipeDown, 5u},
     {30u, 10u, 0u, Transition::kDissolve, 5u},
     {31u, 0u, 1u, Transition::kDissolve, 5u},
     {32u, 10u, 0u, Transition::kWipeUp, 5u},
     {33u, 10u, 0u, Transition::kDissolve, 5u},
     {34u, 10u, 0u, Transition::kWipeAlongY, 5u},
     {35u, 10u, 0u, Transition::kWipeAlongX, 5u},
     {36u, 0u, 2u, Transition::kDissolve, 5u},
     {37u, 60u, 1u, Transition::kDissolve, 5u},
     {38u, 8u, 0u, Transition::kDissolve, 5u},
     {39u, 8u, 0u, Transition::kDissolve, 5u},
     {40u, 8u, 0u, Transition::kWipeUp, 5u},
     {41u, 0u, 1u, Transition::kDissolve, 5u},
     {42u, 8u, 0u, Transition::kWipeAlongX, 5u},
     {43u, 0u, 2u, Transition::kDissolve, 5u},
     {44u, 0u, 1u, Transition::kWipeDown, 5u},
     {45u, 0u, 4u, Transition::kDissolve, 5u},
     {46u, 0u, 2u, Transition::kWipeAlongY, 5u},
     {47u, 0u, 3u, Transition::kDissolve, 5u},
     {48u, 0u, 2u, Transition::kWipeUp, 5u},
     {49u, 15u, 0u, Transition::kDissolve, 5u},
     {50u, 0u, 1u, Transition::kWipeAlongX, 5u},
     {51u, 0u, 3u, Transition::kDissolve, 5u},
     {52u, 0u, 2u, Transition::kWipeDown, 5u},
     {53u, 8u, 0u, Transition::kDissolve, 5u},
     {54u, 10u, 0u, Transition::kWipeAlongY, 5u},
     {55u, 8u, 0u, Transition::kDissolve, 5u},
     {56u, 0u, 3u, Transition::kWipeUp, 5u},
     {57u, 0u, 8u, Transition::kDissolve, 5u},
     {58u, 8u, 0u, Transition::kWipeAlongX, 5u},
     {59u, 10u, 0u, Transition::kDissolve, 5u},
     {60u, 10u, 0u, Transition::kWipeDown, 5u},
     {61u, 8u, 0u, Transition::kDissolve, 5u},
     {62u, 10u, 0u, Transition::kWipeAlongY, 5u},
     {63u, 10u, 0u, Transition::kDissolve, 5u},
     {64u, 8u, 0u, Transition::kWipeUp, 5u},
     {65u, 10u, 0u, Transition::kDissolve, 5u},
     {66u, 0u, 1u, Transition::kWipeAlongX, 5u},
     {67u, 0u, 6u, Transition::kDissolve, 5u},
     {68u, 15u, 0u, Transition::kWipeUp, 5u},
     {69u, 15u, 0u, Transition::kDissolve, 5u},
     {70u, 10u, 0u, Transition::kDissolve, 5u},
     {71u, 10u, 0u, Transition::kWipeAlongX, 5u},
     {72u, 10u, 0u, Transition::kDissolve, 5u},
     {73u, 0u, 2u, Transition::kWipeUp, 5u},
     {74u, 12u, 0u, Transition::kDissolve, 5u},
     {75u, 12u, 0u, Transition::kDissolve, 5u},
     {76u, 0u, 1u, Transition::kWipeAlongY, 5u},
     {77u, 0u, 2u, Transition::kDissolve, 5u},
     {78u, 0u, 1u, Transition::kWipeUp, 5u},
     {79u, 20u, 0u, Transition::kDissolve, 5u},
     {80u, 12u, 0u, Transition::kDissolve, 5u},
     {81u, 12u, 0u, Transition::kWipeUp, 5u},
     {82u, 0u, 1u, Transition::kDissolve, 5u},
     {83u, 20u, 0u, Transition::kWipeAlongX, 5u},
     {84u, 12u, 0u, Transition::kDissolve, 5u},
     {85u, 20u, 0u, Transition::kWipeUp, 5u},
     {86u, 0u, 1u, Transition::kDissolve, 5u},
     {87u, 15u, 0u, Transition::kWipeAlongX, 5u},
     {88u, 16u, 0u, Transition::kDissolve, 5u},
     {89u, 15u, 0u, Transition::kWipeUp, 5u},
     {90u, 0u, 1u, Transition::kDissolve, 5u},
     {91u, 15u, 0u, Transition::kWipeAlongY, 5u},
     {92u, 18u, 0u, Transition::kDissolve, 5u},
     {93u, 20u, 0u, Transition::kDissolve, 5u},
     {94u, 15u, 0u, Transition::kWipeUp, 5u},
     {95u, 0u, 2u, Transition::kDissolve, 5u},
     {96u, 12u, 0u, Transition::kWipeAlongX, 5u},
     {97u, 15u, 0u, Transition::kDissolve, 5u},
     {98u, 0u, 2u, Transition::kWipeDown, 5u},
     {99u, 0u, 1u, Transition::kDissolve, 5u},
     {100u, 20u, 0u, Transition::kWipeUp, 5u},
     {101u, 15u, 0u, Transition::kDissolve, 5u},
     {102u, 20u, 0u, Transition::kWipeAlongY, 5u},
     {103u, 20u, 0u, Transition::kDissolve, 5u},
     {104u, 30u, 0u, Transition::kDissolve, 5u},
     {105u, 20u, 0u, Transition::kWipeUp, 5u},
     {106u, 0u, 1u, Transition::kDissolve, 5u},
     {107u, 20u, 0u, Transition::kDissolve, 5u},
     {108u, 30u, 0u, Transition::kWipeUp, 5u},
     {109u, 0u, 1u, Transition::kDissolve, 5u},
     {110u, 20u, 0u, Transition::kWipeAlongX, 5u},
     {111u, 15u, 0u, Transition::kDissolve, 5u},
     {112u, 30u, 0u, Transition::kDissolve, 5u},
     {113u, 12u, 0u, Transition::kWipeUp, 5u},
     {114u, 20u, 0u, Transition::kDissolve, 5u},
     {115u, 16u, 0u, Transition::kWipeAlongX, 5u},
     {116u, 11u, 0u, Transition::kDissolve, 5u},
     {117u, 20u, 0u, Transition::kDissolve, 5u},
     {118u, 15u, 0u, Transition::kWipeDown, 5u},
     {119u, 12u, 0u, Transition::kWipeUp, 5u},
     {120u, 10u, 0u, Transition::kDissolve, 5u},
     {121u, 14u, 0u, Transition::kWipeAlongX, 5u},
     {122u, 16u, 0u, Transition::kDissolve, 5u},
     {123u, 12u, 0u, Transition::kDissolve, 5u},
     {124u, 10u, 0u, Transition::kWipeAlongX, 5u},
     {125u, 24u, 0u, Transition::kWipeUp, 5u},
     {126u, 16u, 0u, Transition::kDissolve, 5u},
     {127u, 11u, 0u, Transition::kDissolve, 5u},
     {128u, 16u, 0u, Transition::kWipeDown, 5u},
     {129u, 10u, 0u, Transition::kWipeUp, 5u},
     {130u, 27u, 0u, Transition::kDissolve, 5u},
     {131u, 11u, 0u, Transition::kDissolve, 5u},
     {132u, 11u, 0u, Transition::kWipeUp, 5u},
     {133u, 10u, 0u, Transition::kWipeAlongX, 5u},
     {134u, 13u, 0u, Transition::kDissolve, 5u},
     {135u, 10u, 0u, Transition::kWipeDown, 5u},
     {136u, 13u, 0u, Transition::kDissolve, 5u},
     {137u, 24u, 0u, Transition::kWipeUp, 5u},
     {138u, 20u, 0u, Transition::kDissolve, 5u},
     {139u, 21u, 0u, Transition::kWipeUp, 5u},
     {140u, 16u, 0u, Transition::kDissolve, 5u},
     {141u, 12u, 0u, Transition::kWipeDown, 5u},
     {142u, 18u, 0u, Transition::kWipeAlongX, 5u},
     {143u, 21u, 0u, Transition::kWipeUp, 5u},
     {144u, 21u, 0u, Transition::kWipeDown, 5u},
     {145u, 20u, 0u, Transition::kDissolve, 5u},
     {146u, 16u, 0u, Transition::kWipeAlongX, 5u},
     {147u, 21u, 0u, Transition::kWipeUp, 5u},
     {148u, 21u, 0u, Transition::kDissolve, 5u},
     {149u, 21u, 0u, Transition::kWipeDown, 5u},
     {150u, 21u, 0u, Transition::kWipeUp, 5u}}};

Show::Show() : playlist_{utl::flash_span<PlaylistEntry>{kEntries}} {
  playlist_.UseTransitions();
}

}  // namespace ledcube::sim

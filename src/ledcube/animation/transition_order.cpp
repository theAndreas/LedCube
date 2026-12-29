// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/animation/transition_order.h"

#include <Utl.h>
#include <avr/pgmspace.h>
#include <stdint.h>
#include <utl/array.h>
#include <utl/flash_span.h>
#include <utl/utility.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Transition.h"
#include "ledcube/math/distance.h"
#include "ledcube/math/square_root.h"

namespace ledcube {
namespace internal {
namespace {

constexpr uint16_t kVoxels{512u};

// The planes aslant, x + y + z each the same, from 0 at a corner to 21.
constexpr uint8_t kAslantPlanes{(3u * kLastCoordinate) + 1u};

// The shells about the center, by their radius in half voxels, rounded down: 1
// next to the center to 12 at a corner.
constexpr uint8_t kShells{12u};

// The sectors of the hand that sweeps about the axis.
constexpr uint8_t kSectorsPerQuarter{8u};
constexpr uint8_t kSectors{4u * kSectorsPerQuarter};

// The blocks are 2 voxels wide each way. They come in this order, as an odd
// number has no divisor in common with their number.
constexpr uint8_t kBlockWidth{2u};
constexpr uint8_t kBlocksPerSide{kLedsPerSide / kBlockWidth};
constexpr uint8_t kBlocks{kBlocksPerSide * kBlocksPerSide * kBlocksPerSide};
constexpr uint8_t kBlocksOn{37u};

/*
 * What pours down starts in each column with one of these delays, in layers,
 * and by as many more from a column to the next. With 11 of them, no columns
 * side by side, nor on a diagonal, start together.
 */
constexpr uint8_t kDelays{11u};
constexpr uint8_t kDelaysOn{5u};
constexpr uint8_t kPourUnits{kLastCoordinate + kDelays};

/*
 * The units of each transition, in the order of Transition. A table in flash,
 * as avr-gcc makes one in RAM of a switch, in every sketch with a playlist.
 */
constexpr utl::array<uint16_t, 12> kUnits PROGMEM{{
    0u,             // kCut
    kVoxels,        // kDissolve
    kLedsPerSide,   // kWipeDown
    kLedsPerSide,   // kWipeUp
    kLedsPerSide,   // kWipeAlongX
    kLedsPerSide,   // kWipeAlongY
    kAslantPlanes,  // kWipeAslant
    kShells,        // kGrow
    kShells,        // kShrink
    kSectors,       // kSweep
    kBlocks,        // kBlocks
    kPourUnits      // kPour
}};
static_assert(kUnits.size() == (utl::to_underlying(Transition::kPour) + 1u),
              "the units of each transition");

uint8_t ShellOf(Voxel voxel) {
  uint8_t const squared{SquaredDistanceToCenter(voxel.x, voxel.y, voxel.z)};
  return static_cast<uint8_t>(SquareRoot(squared) - 1u);
}

// How far `coordinate` lies from the center, in half voxels: 1, 3, 5 or 7.
constexpr uint8_t HalfVoxelsAside(uint8_t coordinate) {
  return static_cast<uint8_t>((coordinate < (kLedsPerSide / 2u))
                                  ? -HalfVoxelsFromCenter(coordinate)
                                  : HalfVoxelsFromCenter(coordinate));
}

// The sector of the column of `voxel`, counterclockwise from x towards y.
uint8_t SectorOf(Voxel voxel) {
  uint8_t const along_x{HalfVoxelsAside(voxel.x)};
  uint8_t const along_y{HalfVoxelsAside(voxel.y)};
  bool const is_left{voxel.x < (kLedsPerSide / 2u)};
  bool const is_front{voxel.y < (kLedsPerSide / 2u)};
  // The quarters 0 and 2 begin at the x axis, 1 and 3 at the y axis.
  bool const begins_at_y{is_left != is_front};
  uint8_t const from_the_start{begins_at_y ? along_x : along_y};
  uint8_t const half_turn{is_front ? uint8_t{2u} : uint8_t{0u}};
  auto const quarter{
      static_cast<uint_fast8_t>(half_turn + (begins_at_y ? 1u : 0u))};
  // The share of the way round the quarter, which grows with the angle.
  auto const share{static_cast<uint_fast8_t>(
      (from_the_start * kSectorsPerQuarter) / (along_x + along_y))};
  return static_cast<uint8_t>((quarter * kSectorsPerQuarter) + share);
}

uint8_t BlockOf(Voxel voxel) {
  auto const layer{static_cast<uint_fast8_t>(
      (voxel.z / kBlockWidth) * (kBlocksPerSide * kBlocksPerSide))};
  auto const row{
      static_cast<uint_fast8_t>((voxel.y / kBlockWidth) * kBlocksPerSide)};
  auto const block{
      static_cast<uint_fast8_t>(layer + row + (voxel.x / kBlockWidth))};
  return static_cast<uint8_t>((block * kBlocksOn) % kBlocks);
}

uint8_t PouredAfter(Voxel voxel) {
  auto const column{
      static_cast<uint_fast8_t>((voxel.y * kLedsPerSide) + voxel.x)};
  auto const delay{static_cast<uint_fast8_t>((column * kDelaysOn) % kDelays)};
  return static_cast<uint8_t>((kLastCoordinate - voxel.z) + delay);
}

}  // namespace

uint16_t UnitsOf(Transition transition) {
  uint8_t const index{utl::to_underlying(transition)};
  if (index >= kUnits.size()) {
    return 0u;
  }
  return utl::flash_span<uint16_t>{kUnits}[index];
}

uint8_t UnitOf(Transition transition, Voxel voxel) {
  switch (transition) {
    case Transition::kCut:
    case Transition::kDissolve:
      break;
    case Transition::kWipeDown:
      return static_cast<uint8_t>(kLastCoordinate - voxel.z);
    case Transition::kWipeUp:
      return voxel.z;
    case Transition::kWipeAlongX:
      return voxel.x;
    case Transition::kWipeAlongY:
      return voxel.y;
    case Transition::kWipeAslant:
      return static_cast<uint8_t>(voxel.x + voxel.y + voxel.z);
    case Transition::kGrow:
      return ShellOf(voxel);
    case Transition::kShrink:
      return static_cast<uint8_t>((kShells - 1u) - ShellOf(voxel));
    case Transition::kSweep:
      return SectorOf(voxel);
    case Transition::kBlocks:
      return BlockOf(voxel);
    case Transition::kPour:
      return PouredAfter(voxel);
  }
  return 0u;
}

}  // namespace internal
}  // namespace ledcube

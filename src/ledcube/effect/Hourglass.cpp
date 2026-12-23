// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Hourglass.h"

#include <Utl.h>
#include <avr/pgmspace.h>
#include <stdint.h>
#include <utl/array.h>
#include <utl/flash_span.h>

#include "ledcube/Frame.h"

namespace ledcube {
namespace {

using Settings = internal::HourglassSettings;

constexpr uint8_t kGrains{120u};
// Once the sand has rested, it turns a quarter in each of two steps.
constexpr uint8_t kTurnFrom{kGrains + Settings::kRestSteps};
constexpr uint8_t kDone{kTurnFrom + 2u};
constexpr uint8_t kHalf{kLedsPerSide / 2u};
// The lower of the two coordinates about the central axis, 3.
constexpr uint8_t kInnerLow{kHalf - 1u};
// A voxel of the bottom half is sand where its ring about the central axis
// and its layer add up to at most 3: the pile's last shell.
constexpr uint8_t kLastShell{3u};
// The grains of the shells before each: shell k holds 4 (k + 1)^2.
constexpr utl::array<uint8_t, kLastShell + 2u> kGrainsBefore PROGMEM{
    {0u, 4u, 20u, 56u, kGrains}};

/*
 * How the sand is drawn: of the pile, the shells before `shell` whole, of
 * `shell` the next `left` grains in the order drawn; whether the stream
 * falls, and by how many quarters the hourglass has turned.
 */
struct Pile {
  uint8_t shell;
  uint8_t left;
  bool flowing;
  uint8_t quarters;
};

// The shell that fills once `fallen` grains have fallen, past the last once
// all have.
uint8_t FillingShell(uint8_t fallen) {
  utl::flash_span<uint8_t> const grains_before{kGrainsBefore};
  for (uint_fast8_t shell{0u}; shell <= kLastShell; shell++) {
    if (fallen < grains_before[shell + 1u]) {
      return static_cast<uint8_t>(shell);
    }
  }
  return kLastShell + 1u;
}

// The ring of a coordinate about the central axis: 0 for 3 and 4, 3 for 0
// and 7.
uint_fast8_t RingOf(uint8_t coordinate) {
  return (coordinate < kHalf)
             ? static_cast<uint_fast8_t>(kInnerLow - coordinate)
             : static_cast<uint_fast8_t>(coordinate - kHalf);
}

// Whether a grain of `shell` lies in the pile; one of the shell that fills
// takes one of those left, so the order of the calls decides which.
bool TakeIfInPile(Pile& pile, uint_fast8_t shell) {
  if (shell != pile.shell) {
    return shell < pile.shell;
  }
  if (pile.left == 0u) {
    return false;
  }
  pile.left = static_cast<uint8_t>(pile.left - 1u);
  return true;
}

// Lights `at` turned about the x axis by `quarters`, 0 to 2: by a quarter
// the bottom becomes the side at y 0, by a half the top.
void LightTurned(Frame& frame, Voxel at, uint_fast8_t quarters) {
  auto const y_back{static_cast<uint8_t>(kLastCoordinate - at.y)};
  auto const z_back{static_cast<uint8_t>(kLastCoordinate - at.z)};
  if (quarters == 1u) {
    frame.SetVoxel(at.x, at.z, y_back);
  } else if (quarters == 2u) {
    frame.SetVoxel(at.x, y_back, z_back);
  } else {
    frame.SetVoxel(at.x, at.y, at.z);
  }
}

// The grain at `at` of the bottom half, in the pile, or else in the top half
// at the layer mirrored, and the stream through the middle.
void DrawGrain(Frame& frame, Pile& pile, Voxel at) {
  uint_fast8_t const x_ring{RingOf(at.x)};
  uint_fast8_t const y_ring{RingOf(at.y)};
  uint_fast8_t const ring{(x_ring > y_ring) ? x_ring : y_ring};
  auto const shell{static_cast<uint_fast8_t>(ring + at.z)};
  if (shell > kLastShell) {
    return;
  }
  bool const piled{TakeIfInPile(pile, shell)};
  auto const z{piled ? at.z : static_cast<uint8_t>(kLastCoordinate - at.z)};
  LightTurned(frame, Voxel{at.x, at.y, z}, pile.quarters);
  if (pile.flowing && (ring == 0u)) {
    LightTurned(frame, at, pile.quarters);
  }
}

}  // namespace

Hourglass::Hourglass(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void Hourglass::Step() {
  if (!IsDone()) {
    steps_ = static_cast<uint8_t>(steps_ + 1u);
  }
}

void Hourglass::Draw(Frame& frame) const {
  frame.ClearVoxels();
  uint8_t const fallen{(steps_ < kGrains) ? steps_ : kGrains};
  uint8_t const shell{FillingShell(fallen)};
  uint8_t const quarters{(steps_ > kTurnFrom)
                             ? static_cast<uint8_t>(steps_ - kTurnFrom)
                             : uint8_t{0u}};
  // Once all have fallen the stream lies within the pile.
  uint8_t const before{utl::flash_span<uint8_t>{kGrainsBefore}[shell]};
  Pile pile{shell, static_cast<uint8_t>(fallen - before), fallen > 0u,
            quarters};
  for (uint_fast8_t z{0u}; z < kHalf; z++) {
    for (uint_fast8_t y{0u}; y < kLedsPerSide; y++) {
      for (uint_fast8_t x{0u}; x < kLedsPerSide; x++) {
        Voxel const at{static_cast<uint8_t>(x), static_cast<uint8_t>(y),
                       static_cast<uint8_t>(z)};
        DrawGrain(frame, pile, at);
      }
    }
  }
}

bool Hourglass::IsDone() const { return steps_ == kDone; }

}  // namespace ledcube

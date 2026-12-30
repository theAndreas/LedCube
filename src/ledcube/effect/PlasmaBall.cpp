// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/PlasmaBall.h"

#include <Utl.h>
#include <avr/pgmspace.h>
#include <stdint.h>
#include <utl/array.h>
#include <utl/attributes.h>
#include <utl/flash_span.h>
#include <utl/min_max.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/random.h"
#include "ledcube/effect/small_cube.h"
#include "ledcube/graphics/draw.h"
#include "ledcube/math/sine.h"

namespace ledcube {
namespace {

using Settings = internal::PlasmaBallSettings;
using internal::Bolt;

// The core, 2 voxels wide, from this voxel on along each axis.
constexpr uint8_t kCore{(kLedsPerSide / 2u) - 1u};

// The diameter of the hull in each layer.
constexpr utl::array<uint8_t, kLedsPerSide> kDiameters PROGMEM{
    {3u, 5u, 7u, 7u, 7u, 7u, 5u, 3u}};

// The voxel of the hull at `angle` in layer `z`.
Voxel OnTheHull(uint8_t angle, uint8_t z) {
  utl::flash_span<uint8_t> const diameters{kDiameters};
  uint8_t const diameter{diameters[z]};
  return Voxel{ToCoordinateOnACircle(Cosine(angle), diameter),
               ToCoordinateOnACircle(Sine(angle), diameter), z};
}

// The coordinate of the core nearest to `end`.
constexpr uint8_t NearestOfTheCore(uint8_t end) {
  return (end <= kCore) ? kCore : static_cast<uint8_t>(kCore + 1u);
}

Voxel StartOf(Voxel end) {
  return Voxel{NearestOfTheCore(end.x), NearestOfTheCore(end.y),
               NearestOfTheCore(end.z)};
}

/*
 * Halfway from the core to `end`, a voxel aside by chance: 1 to 5 halfway, so
 * within the cube.
 */
uint8_t BentTowards(uint8_t end) {
  constexpr uint8_t kPlaces{3u};
  auto const halfway{static_cast<uint8_t>((NearestOfTheCore(end) + end) / 2)};
  return static_cast<uint8_t>((halfway + internal::DrawnBelow(kPlaces)) - 1);
}

// Lets `bolt` meet the hull anywhere.
void Strike(Bolt& bolt) {
  constexpr uint32_t kAngles{256u};
  bolt.angle = internal::DrawnBelow(kAngles);
  bolt.z = internal::DrawnBelow(kLedsPerSide);
}

// Lets `bolt` wander along the hull.
void Wander(Bolt& bolt) {
  constexpr uint32_t kTurns{(2u * Settings::kFarthestTurn) + 1u};
  uint8_t const turn{internal::DrawnBelow(kTurns)};
  bolt.angle =
      static_cast<uint8_t>((bolt.angle + turn) - Settings::kFarthestTurn);
  if (internal::HappensOneIn(Settings::kClimbsOneIn)) {
    bool const climbs{internal::HappensOneIn(2u)};
    // From a layer above, so that the lowest stays where it sinks.
    auto const above{static_cast<uint8_t>(bolt.z + 1u)};
    bolt.z = climbs ? utl::Min(above, kLastCoordinate)
                    : static_cast<uint8_t>(utl::Max(bolt.z, uint8_t{1u}) - 1u);
  }
}

void Bend(Bolt& bolt) {
  Voxel const end{OnTheHull(bolt.angle, bolt.z)};
  uint8_t const x{BentTowards(end.x)};
  uint8_t const y{BentTowards(end.y)};
  uint8_t const z{BentTowards(end.z)};
  bolt.bend = Voxel{x, y, z};
}

void DrawBolt(Frame& frame, Bolt const& bolt) {
  Voxel const end{OnTheHull(bolt.angle, bolt.z)};
  // Cannot fail: the core, the bend and the hull lie within the cube.
  utl::Discard(DrawLine(frame, StartOf(end), bolt.bend));
  utl::Discard(DrawLine(frame, bolt.bend, end));
  Voxel const before{
      OnTheHull(static_cast<uint8_t>(bolt.angle - Settings::kGlow), bolt.z)};
  Voxel const after{
      OnTheHull(static_cast<uint8_t>(bolt.angle + Settings::kGlow), bolt.z)};
  frame.SetVoxel(before.x, before.y, before.z);
  frame.SetVoxel(after.x, after.y, after.z);
}

}  // namespace

PlasmaBall::PlasmaBall(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void PlasmaBall::Step() {
  for (Bolt& bolt : bolts_) {
    if (!has_struck_ || internal::HappensOneIn(Settings::kStrikesOneIn)) {
      Strike(bolt);
    } else {
      Wander(bolt);
    }
    Bend(bolt);
  }
  has_struck_ = true;
}

void PlasmaBall::Draw(Frame& frame) const {
  frame.ClearVoxels();
  internal::DrawSmallCube(frame, Voxel{kCore, kCore, kCore});
  if (!has_struck_) {
    return;
  }
  for (Bolt const& bolt : bolts_) {
    DrawBolt(frame, bolt);
  }
}

}  // namespace ledcube

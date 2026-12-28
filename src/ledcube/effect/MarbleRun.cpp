// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/MarbleRun.h"

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/text/glyph.h"
#include "ledcube/text/ring.h"

namespace ledcube {
namespace {

using Settings = internal::MarbleRunSettings;

static_assert(internal::kTrackPlaces == (2u * internal::kRingLength),
              "a track of two rounds, so that it ends beside its start");
static_assert((internal::kMarblePlaces % Settings::kMarbles) == 0u,
              "marbles as far apart as each other");
constexpr uint8_t kPlacesApart{internal::kMarblePlaces / Settings::kMarbles};

constexpr uint8_t kPlacesPerLayer{8u};
constexpr uint8_t kTopOfTheTrack{kLastCoordinate - 1u};
static_assert((internal::kTrackPlaces / kPlacesPerLayer) ==
                  (kTopOfTheTrack + 1u),
              "a track that ends on the bottom layer");

// The lift, within the corner at which the track starts and ends.
constexpr uint8_t kLiftX{1u};
constexpr uint8_t kLiftY{kLastCoordinate - 1u};

// The voxel of the track at `place`, below kTrackPlaces.
Voxel TrackAt(uint8_t place) {
  internal::ColumnAt const at{internal::ColumnOnRing(
      static_cast<uint8_t>(place % internal::kRingLength))};
  auto const layer{
      static_cast<uint8_t>(kTopOfTheTrack - (place / kPlacesPerLayer))};
  return Voxel{at.x, at.y, layer};
}

}  // namespace

namespace internal {

Voxel MarbleAt(uint8_t place) {
  if (place >= kTrackPlaces) {
    return Voxel{kLiftX, kLiftY, static_cast<uint8_t>(place - kTrackPlaces)};
  }
  Voxel const under{TrackAt(place)};
  return Voxel{under.x, under.y, static_cast<uint8_t>(under.z + 1u)};
}

}  // namespace internal

MarbleRun::MarbleRun(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void MarbleRun::Step() {
  place_ = static_cast<uint8_t>((place_ + 1u) % internal::kMarblePlaces);
}

void MarbleRun::Draw(Frame& frame) const {
  frame.ClearVoxels();
  for (uint_fast8_t place{0u}; place < internal::kTrackPlaces; place++) {
    Voxel const voxel{TrackAt(static_cast<uint8_t>(place))};
    frame.SetVoxel(voxel.x, voxel.y, voxel.z);
  }
  for (uint_fast8_t i{0u}; i < Settings::kMarbles; i++) {
    auto const place{static_cast<uint8_t>((place_ + (i * kPlacesApart)) %
                                          internal::kMarblePlaces)};
    Voxel const marble{internal::MarbleAt(place)};
    frame.SetVoxel(marble.x, marble.y, marble.z);
  }
}

}  // namespace ledcube

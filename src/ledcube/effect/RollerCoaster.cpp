// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/RollerCoaster.h"

#include <Utl.h>
#include <avr/pgmspace.h>
#include <stdint.h>
#include <utl/array.h>
#include <utl/flash_span.h>

#include "ledcube/Frame.h"
#include "ledcube/math/square_root.h"

namespace ledcube {
namespace {

using Settings = internal::RollerCoasterSettings;

/*
 * The chain up along the front, the way down along the right, the loop at the
 * back and the hump along the left. The loop goes up in the plane x 7 and comes
 * down in the plane x 6 beside it, so that it does not cross itself.
 */
constexpr utl::array<Voxel, internal::kCoasterPlaces> kTrack PROGMEM{
    {{0u, 0u, 0u}, {0u, 1u, 1u}, {0u, 2u, 2u}, {0u, 3u, 3u}, {0u, 4u, 4u},
     {0u, 5u, 5u}, {0u, 6u, 6u}, {0u, 7u, 7u}, {1u, 7u, 7u}, {2u, 7u, 6u},
     {2u, 7u, 5u}, {2u, 7u, 4u}, {3u, 7u, 3u}, {3u, 7u, 2u}, {4u, 7u, 1u},
     {5u, 7u, 0u}, {6u, 7u, 0u}, {7u, 7u, 0u}, {7u, 6u, 0u}, {7u, 5u, 0u},
     {7u, 4u, 0u}, {7u, 3u, 0u}, {7u, 2u, 1u}, {7u, 1u, 2u}, {7u, 1u, 3u},
     {7u, 2u, 4u}, {7u, 3u, 5u}, {6u, 4u, 5u}, {6u, 5u, 4u}, {6u, 6u, 3u},
     {6u, 6u, 2u}, {6u, 5u, 1u}, {6u, 4u, 0u}, {6u, 3u, 0u}, {6u, 2u, 0u},
     {6u, 1u, 0u}, {6u, 0u, 0u}, {5u, 0u, 1u}, {4u, 0u, 2u}, {3u, 0u, 2u},
     {2u, 0u, 1u}, {1u, 0u, 0u}}};

// The crest, the last place on the chain.
constexpr uint8_t kCrest{kLastCoordinate};

constexpr uint8_t kSleepers{internal::kCoasterPlaces /
                            Settings::kPlacesPerSleeper};
static_assert((internal::kCoasterPlaces % Settings::kPlacesPerSleeper) == 0u,
              "sleepers as far apart as each other all round");

constexpr uint8_t kPartsPerPlace{16u};
constexpr uint16_t kLap{internal::kCoasterPlaces * kPartsPerPlace};
static_assert(Settings::kCars <= internal::kCoasterPlaces,
              "a train no longer than the track");
static_assert(((Settings::kChainSpeed * Settings::kChainSpeed) +
               (kLastCoordinate * Settings::kGainPerLayer)) < (kLap * 2u),
              "a speed that stays far below a lap a step");

}  // namespace

namespace internal {

Voxel OnTheCoaster(uint8_t place) {
  return utl::flash_span<Voxel>{kTrack}[place];
}

uint8_t CoasterSpeedAt(uint8_t place) {
  if (place <= kCrest) {
    return Settings::kChainSpeed;
  }
  // The square of the speed grows as much with each layer down, as the height
  // lost turns into speed.
  constexpr uint16_t kSquaredAtTheCrest{Settings::kChainSpeed *
                                        Settings::kChainSpeed};
  auto const below{
      static_cast<uint8_t>(kLastCoordinate - OnTheCoaster(place).z)};
  auto const gained{static_cast<uint16_t>(below * Settings::kGainPerLayer)};
  return SquareRoot(static_cast<uint_fast16_t>(kSquaredAtTheCrest + gained));
}

}  // namespace internal

RollerCoaster::RollerCoaster(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void RollerCoaster::Step() {
  auto const place{static_cast<uint8_t>(head_ / kPartsPerPlace)};
  uint8_t const speed{internal::CoasterSpeedAt(place)};
  head_ += speed;
  if (head_ >= kLap) {
    head_ -= kLap;
  }
}

void RollerCoaster::Draw(Frame& frame) const {
  auto const light{[&frame](uint8_t place) {
    Voxel const voxel{internal::OnTheCoaster(place)};
    frame.SetVoxel(voxel.x, voxel.y, voxel.z);
  }};
  frame.ClearVoxels();
  for (uint_fast8_t sleeper{0u}; sleeper < kSleepers; sleeper++) {
    light(static_cast<uint8_t>(sleeper * Settings::kPlacesPerSleeper));
  }
  auto const head{static_cast<uint8_t>(head_ / kPartsPerPlace)};
  for (uint_fast8_t car{0u}; car < Settings::kCars; car++) {
    auto const from_the_foot{
        static_cast<uint8_t>(head + (internal::kCoasterPlaces - car))};
    light(static_cast<uint8_t>(from_the_foot % internal::kCoasterPlaces));
  }
}

}  // namespace ledcube

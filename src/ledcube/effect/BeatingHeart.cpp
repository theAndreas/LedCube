// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/BeatingHeart.h"

#include <Utl.h>
#include <avr/pgmspace.h>
#include <stdint.h>
#include <utl/array.h>
#include <utl/flash_span.h>

#include "ledcube/Frame.h"
#include "ledcube/graphics/rows.h"
#include "ledcube/math/distance.h"
#include "ledcube/math/sine.h"

namespace ledcube {
namespace {

using Settings = internal::BeatingHeartSettings;

constexpr uint16_t kTurn{2u * kHalfTurn};
static_assert((kTurn % internal::kStepsPerHeartbeat) == 0u,
              "beats that go on where the count of the steps wraps around");

// The steps from the first beat of a double beat to the second, and those a
// beat lasts.
constexpr uint8_t kSecondBeat{4u};
constexpr uint8_t kBeatSteps{2u};

/*
 * A layer of the heart, in half voxels from its middle: it is lit from `inner`
 * to `outer` on either side, and up to `deep` before and behind.
 */
struct Slice {
  uint8_t inner;
  uint8_t outer;
  uint8_t deep;
};
using Slices = utl::array<Slice, kLedsPerSide>;

// The layers from the bottom one on, between the beats and at a beat.
constexpr Slices kSmall PROGMEM{{{0u, 0u, 0u},
                                 {0u, 0u, 0u},
                                 {0u, 2u, 2u},
                                 {0u, 4u, 2u},
                                 {0u, 6u, 4u},
                                 {0u, 6u, 4u},
                                 {2u, 6u, 2u},
                                 {0u, 0u, 0u}}};
constexpr Slices kLarge PROGMEM{{{0u, 0u, 0u},
                                 {0u, 2u, 2u},
                                 {0u, 4u, 4u},
                                 {0u, 6u, 4u},
                                 {0u, 8u, 4u},
                                 {0u, 8u, 4u},
                                 {0u, 8u, 4u},
                                 {2u, 6u, 2u}}};

// Whether `place` lies less than `half_voxels` from the middle, to either side,
// in half voxels times the peak of Sine().
constexpr bool IsWithin(int16_t place, uint8_t half_voxels) {
  return (place < (half_voxels * internal::kWavePeak)) &&
         (place > -(half_voxels * internal::kWavePeak));
}

// Whether `slice` covers the place `across` its middle and `along` its depth,
// both in half voxels times the peak of Sine().
bool IsCovered(Slice slice, int16_t across, int16_t along) {
  bool const in_the_notch{IsWithin(across, slice.inner)};
  return IsWithin(across, slice.outer) && !in_the_notch &&
         IsWithin(along, slice.deep);
}

}  // namespace

namespace internal {

bool IsHeartLarge(uint8_t step) {
  auto const since{static_cast<uint8_t>(step % kStepsPerHeartbeat)};
  bool const in_a_beat{(since % kSecondBeat) < kBeatSteps};
  return in_a_beat && (since < (2u * kSecondBeat));
}

}  // namespace internal

BeatingHeart::BeatingHeart(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void BeatingHeart::Step() { step_++; }

void BeatingHeart::Draw(Frame& frame) const {
  auto const angle{static_cast<uint8_t>(step_ * Settings::kTurnPerStep)};
  int8_t const cosine{Cosine(angle)};
  int8_t const sine{Sine(angle)};
  utl::flash_span<Slice> const slices{internal::IsHeartLarge(step_) ? kLarge
                                                                    : kSmall};
  internal::WriteRows(frame, [cosine, sine, slices](Voxel start) {
    Slice const slice{slices[start.z]};
    int8_t const v{internal::HalfVoxelsFromCenter(start.y)};
    return internal::RowWhere([cosine, sine, slice, v](uint8_t x) {
      int8_t const u{internal::HalfVoxelsFromCenter(x)};
      // The voxel turned back to the heart that looks to the front.
      auto const across{static_cast<int16_t>((v * cosine) + (u * sine))};
      auto const along{static_cast<int16_t>((u * cosine) - (v * sine))};
      return IsCovered(slice, across, along);
    });
  });
}

}  // namespace ledcube

// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Fireflies.h"

#include <Utl.h>
#include <stdint.h>
#include <utl/all_any_of.h>
#include <utl/limits.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/random.h"
#include "ledcube/effect/way.h"
#include "ledcube/graphics/VoxelOrder.h"
#include "ledcube/graphics/point.h"

namespace ledcube {
namespace {

using internal::Firefly;
using internal::kFlashPhase;
using internal::kPhasePerStep;
using Settings = internal::FirefliesSettings;

static_assert((Settings::kStepsPerFlash * kPhasePerStep) <=
                  (utl::numeric_limits<uint8_t>::Max() - kPhasePerStep),
              "a phase that a byte holds, a step beyond the flash as well");
static_assert((Settings::kLeastPartsToFollow + Settings::kMorePartsToFollow) <=
                  utl::numeric_limits<uint8_t>::Max(),
              "parts that a byte holds");
static_assert((Settings::kCount * kFlashPhase) <=
                  utl::numeric_limits<int16_t>::Max(),
              "a product that an int of 16 bits holds");

// The phase from which on a firefly is dark.
constexpr uint8_t kDarkPhase{Settings::kLitSteps * kPhasePerStep};

}  // namespace

namespace internal {

uint8_t Followed(uint8_t phase, uint8_t flashes, uint8_t parts) {
  auto const followed{
      static_cast<uint_fast16_t>(phase + ((phase * flashes) / parts))};
  return (followed < kFlashPhase) ? static_cast<uint8_t>(followed)
                                  : kFlashPhase;
}

}  // namespace internal

Fireflies::Fireflies(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void Fireflies::Settle() {
  internal::VoxelOrder order{internal::OrderOfChance()};
  for (Firefly& firefly : fireflies_) {
    firefly.place = order.Next();
  }
  LoseTheBeat();
  settled_ = true;
}

void Fireflies::LoseTheBeat() {
  constexpr uint8_t kDarkPhases{kFlashPhase - kDarkPhase};
  for (Firefly& firefly : fireflies_) {
    firefly.phase =
        static_cast<uint8_t>(kDarkPhase + internal::DrawnBelow(kDarkPhases));
  }
  together_ = 0u;
}

bool Fireflies::IsTaken(Voxel place) const {
  return utl::any_of(fireflies_.begin(), fireflies_.end(),
                     [place](Firefly const& firefly) {
                       return internal::IsSame(firefly.place, place);
                     });
}

void Fireflies::Flash(Firefly& firefly) {
  uint8_t const way{internal::DrawnBelow(internal::kWays)};
  Voxel const next{internal::NextOn(way, firefly.place)};
  if (internal::IsInside(next) && !IsTaken(next)) {
    firefly.place = next;
  }
  firefly.phase = 0u;
}

void Fireflies::Step() {
  if (!settled_) {
    Settle();
  }
  // All have the same phase once they flash together.
  bool const is_over{(together_ == Settings::kFlashesTogether) &&
                     (fireflies_[0u].phase == kDarkPhase)};
  if (is_over) {
    LoseTheBeat();
  }
  uint8_t flashes{0u};
  for (Firefly& firefly : fireflies_) {
    firefly.phase = static_cast<uint8_t>(firefly.phase + kPhasePerStep);
    if (firefly.phase >= kFlashPhase) {
      firefly.phase = kFlashPhase;
      flashes++;
    }
  }
  if (flashes == 0u) {
    return;
  }
  /*
   * One number of chance for all, not one for each: fireflies that flashed
   * together stay so. With none, two groups can hold each other off for good,
   * as the phases are rounded.
   */
  auto const parts{
      static_cast<uint8_t>(Settings::kLeastPartsToFollow +
                           internal::DrawnBelow(Settings::kMorePartsToFollow))};
  uint8_t flashing{0u};
  for (Firefly& firefly : fireflies_) {
    firefly.phase = internal::Followed(firefly.phase, flashes, parts);
    if (firefly.phase == kFlashPhase) {
      Flash(firefly);
      flashing++;
    }
  }
  if (flashing == Settings::kCount) {
    together_++;
  }
}

void Fireflies::Draw(Frame& frame) const {
  frame.ClearVoxels();
  if (!settled_) {
    return;
  }
  for (Firefly const& firefly : fireflies_) {
    if (firefly.phase < kDarkPhase) {
      frame.SetVoxel(firefly.place.x, firefly.place.y, firefly.place.z);
    }
  }
}

}  // namespace ledcube

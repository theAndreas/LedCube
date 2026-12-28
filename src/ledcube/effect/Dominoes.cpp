// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Dominoes.h"

#include <Utl.h>
#include <avr/pgmspace.h>
#include <stdint.h>
#include <utl/array.h>
#include <utl/flash_span.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/progress.h"
#include "ledcube/text/glyph.h"
#include "ledcube/text/ring.h"

namespace ledcube {
namespace {

using Settings = internal::DominoesSettings;

constexpr uint8_t kPlacesApart{2u};
constexpr uint8_t kDominoes{internal::kRingLength / kPlacesApart};

// The voxels from the foot of a domino to its tip.
constexpr uint8_t kReach{4u};

// Where the tip of a domino is, from its foot along the ring and up, at each
// tilt.
struct Tip {
  uint8_t along;
  uint8_t up;
};
constexpr utl::array<Tip, internal::kTilts + 1u> kTips PROGMEM{
    {{0u, kReach}, {2u, 4u}, {3u, 3u}, {4u, 2u}, {kReach, 0u}}};

// The steps until all lie, as many as until they stand again.
constexpr uint8_t kFallSteps{((kDominoes - 1u) * Settings::kStepsBetween) +
                             internal::kTilts};
constexpr uint8_t kRiseStart{kFallSteps + Settings::kLyingSteps};
constexpr uint16_t kSteps{kRiseStart + kFallSteps + Settings::kStandingSteps};
static_assert(kSteps <= UINT8_MAX, "the steps counted in a byte");

// How far the fall has come at `step`: it goes on, rests, and goes back.
constexpr uint8_t FallenAt(uint8_t step) {
  return static_cast<uint8_t>(
      internal::StepsInto(step, internal::Movement{0u, kFallSteps}) -
      internal::StepsInto(step, internal::Movement{kRiseStart, kFallSteps}));
}

// The part `i` of kReach of `whole`, rounded to the nearest.
constexpr uint8_t PartOf(uint8_t whole, uint_fast8_t i) {
  return static_cast<uint8_t>(((whole * i) + (kReach / 2)) / kReach);
}

}  // namespace

namespace internal {

void DrawDomino(Frame& frame, Domino domino) {
  Tip const tip{utl::flash_span<Tip>{kTips}[domino.tilt]};
  for (uint_fast8_t i{0u}; i <= kReach; i++) {
    auto const place{static_cast<uint8_t>((domino.foot + PartOf(tip.along, i)) %
                                          kRingLength)};
    ColumnAt const at{ColumnOnRing(place)};
    frame.SetVoxel(at.x, at.y, PartOf(tip.up, i));
  }
}

}  // namespace internal

Dominoes::Dominoes(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void Dominoes::Step() {
  if (!IsDone()) {
    step_++;
  }
}

void Dominoes::Draw(Frame& frame) const {
  uint8_t const fallen{FallenAt(step_)};
  frame.ClearVoxels();
  for (uint_fast8_t domino{0u}; domino < kDominoes; domino++) {
    internal::Movement const fall{
        static_cast<uint8_t>(domino * Settings::kStepsBetween),
        internal::kTilts};
    internal::DrawDomino(
        frame, internal::Domino{static_cast<uint8_t>(domino * kPlacesApart),
                                internal::StepsInto(fallen, fall)});
  }
}

bool Dominoes::IsDone() const { return step_ == kSteps; }

}  // namespace ledcube

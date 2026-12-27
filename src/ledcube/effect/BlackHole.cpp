// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/BlackHole.h"

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/random.h"
#include "ledcube/math/sine.h"

namespace ledcube {
namespace {

using Settings = internal::BlackHoleSettings;

// How much further in a particle falls each step: 1, and 1 more for each so
// many it has fallen from the rim.
constexpr uint8_t kFallOf{48u};

uint8_t AngleOfChance() {
  return static_cast<uint8_t>(internal::EffectRandom()());
}

void DrawOnTheDisc(Frame& frame, internal::Particle particle, uint8_t lean) {
  auto const diameter{
      static_cast<uint8_t>(particle.distance / internal::kDistancePerVoxel)};
  auto const from_the_highest{static_cast<uint8_t>(particle.angle - lean)};
  frame.SetVoxel(ToCoordinateOnACircle(Cosine(particle.angle), diameter),
                 ToCoordinateOnACircle(Sine(particle.angle), diameter),
                 ToCoordinateOnACircle(Cosine(from_the_highest),
                                       static_cast<uint8_t>(diameter / 2u)));
}

// Lights the particle in both jets, on one of the four columns about the axis,
// with the voxel behind it, as it is fast.
void DrawInTheJets(Frame& frame, internal::Particle particle) {
  uint8_t const x{ToCoordinateOnACircle(Cosine(particle.angle), 1u)};
  uint8_t const y{ToCoordinateOnACircle(Sine(particle.angle), 1u)};
  auto const down{static_cast<uint8_t>(particle.distance - 1u)};
  for (uint_fast8_t behind{0u}; behind < 2u; behind++) {
    auto const z{static_cast<uint8_t>(down + behind)};
    frame.SetVoxel(x, y, z);
    frame.SetVoxel(x, y, static_cast<uint8_t>(kLastCoordinate - z));
  }
}

}  // namespace

namespace internal {

Particle Whirled(Particle particle) {
  if (particle.distance <= 1u) {
    return Particle{AngleOfChance(), kRim};
  }
  if (particle.distance <= kJetLayers) {
    return Particle{particle.angle,
                    static_cast<uint8_t>(particle.distance - 1u)};
  }
  auto const fallen{static_cast<uint8_t>(kRim - particle.distance)};
  auto const fall{static_cast<uint8_t>(1u + (fallen / kFallOf))};
  auto const angle{static_cast<uint8_t>(
      particle.angle + (Settings::kSwirl / particle.distance))};
  auto const distance{static_cast<uint8_t>(particle.distance - fall)};
  return Particle{angle, (distance < kHole) ? kJetLayers : distance};
}

}  // namespace internal

BlackHole::BlackHole(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void BlackHole::Step() {
  lean_ = static_cast<uint8_t>(lean_ + Settings::kLeanPerStep);
  for (internal::Particle& particle : particles_) {
    if (has_begun_) {
      particle = internal::Whirled(particle);
    } else {
      constexpr uint32_t kDistances{internal::kRim - internal::kHole + 1u};
      auto const distance{static_cast<uint8_t>(
          internal::kHole + internal::DrawnBelow(kDistances))};
      particle = internal::Particle{AngleOfChance(), distance};
    }
  }
  has_begun_ = true;
}

void BlackHole::Draw(Frame& frame) const {
  frame.ClearVoxels();
  if (!has_begun_) {
    return;
  }
  for (internal::Particle const& particle : particles_) {
    if (particle.distance <= internal::kJetLayers) {
      DrawInTheJets(frame, particle);
    } else {
      DrawOnTheDisc(frame, particle, lean_);
    }
  }
}

}  // namespace ledcube

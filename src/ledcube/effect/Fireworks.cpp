// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Fireworks.h"

#include <Utl.h>
#include <avr/pgmspace.h>
#include <stdint.h>
#include <utl/array.h>
#include <utl/flash_span.h>
#include <utl/limits.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/random.h"
#include "ledcube/math/sine.h"

namespace ledcube {
namespace {

using Settings = internal::FireworksSettings;

constexpr uint8_t kSparks{20u};

/*
 * How steeply each spark flies, in 256ths of a turn from the horizontal, those
 * above 128 downward: the arcsine of heights evenly apart, at which points lie
 * evenly on a sphere where each is turned by the golden angle from the last.
 */
constexpr utl::array<uint8_t, kSparks> kElevations PROGMEM{
    {205u, 215u, 221u, 227u, 232u, 237u, 241u, 246u, 250u, 254u,
     2u,   6u,   10u,  15u,  19u,  24u,  29u,  35u,  41u,  51u}};
constexpr uint8_t kGoldenAngle{98u};

constexpr int16_t kPartsPerVoxel{64};
constexpr int16_t kHalfVoxel{kPartsPerVoxel / 2};
constexpr int16_t kSide{kLedsPerSide * kPartsPerVoxel};

constexpr int16_t kLongestBurn{Settings::kShortestBurn + Settings::kBurns - 1u};
constexpr int16_t kHighestBurst{Settings::kLowestBurst + Settings::kBursts -
                                1u};
static_assert(kLongestBurn < Settings::kBurstSpeed,
              "a spark slows and does not return");
static_assert(((kHighestBurst * Settings::kStepsPerLayer) + kLongestBurn) <
                  Settings::kSteps,
              "the last spark is out before the end");

// The way `age` steps take a spark, in parts, at most 210 after 20.
constexpr int_fast16_t WayAfter(uint8_t age) {
  return static_cast<int_fast16_t>((Settings::kBurstSpeed * age) -
                                   ((age * (age + 1)) / 2));
}

// How far a spark has fallen after `age` steps, in parts, at most 70.
constexpr int_fast16_t FallAfter(uint8_t age) {
  return static_cast<int_fast16_t>((age * (age + 1)) / Settings::kFallOf);
}

/*
 * No spark leaves the cube at the bottom or the top, even one that flies
 * straight down or up, so DrawSpark() asks for x and y alone. Up, the way less
 * the fall is greatest where another step adds as much as it falls, at step 15.
 */
constexpr uint8_t kAgeAtTheTop{15u};
static_assert((WayAfter(kAgeAtTheTop) - FallAfter(kAgeAtTheTop)) >=
                  (WayAfter(kAgeAtTheTop - 1u) - FallAfter(kAgeAtTheTop - 1u)),
              "a spark is not higher a step before");
static_assert((WayAfter(kAgeAtTheTop) - FallAfter(kAgeAtTheTop)) >=
                  (WayAfter(kAgeAtTheTop + 1u) - FallAfter(kAgeAtTheTop + 1u)),
              "a spark is not higher a step later");
static_assert(((kHighestBurst * kPartsPerVoxel) + kHalfVoxel +
               WayAfter(kAgeAtTheTop) - FallAfter(kAgeAtTheTop)) < kSide,
              "the highest spark stays below the top");
static_assert(((Settings::kLowestBurst * kPartsPerVoxel) + kHalfVoxel -
               WayAfter(kLongestBurn) - FallAfter(kLongestBurn)) >= 0,
              "the lowest spark stays above the bottom");

static_assert(WayAfter(kLongestBurn) <=
                  (utl::numeric_limits<int16_t>::Max() / internal::kWavePeak),
              "a way times a wave fits an int of 16 bits (T-19)");

// The part of `way` that `wave`, a sine or a cosine, leaves of it.
constexpr int_fast16_t PartOf(int_fast16_t way, int8_t wave) {
  return static_cast<int_fast16_t>((way * wave) / internal::kWavePeak);
}

// The place `aside` parts from the middle of the voxel at `coordinate`.
constexpr int_fast16_t PlaceAt(uint8_t coordinate, int_fast16_t aside) {
  return static_cast<int_fast16_t>((coordinate * kPartsPerVoxel) + kHalfVoxel +
                                   aside);
}

constexpr bool IsWithinTheSides(int_fast16_t place) {
  return (place >= 0) && (place < kSide);
}

constexpr uint8_t VoxelAt(int_fast16_t place) {
  return static_cast<uint8_t>(place / kPartsPerVoxel);
}

// The steps the spark `index` burns, its neighbours in height a step apart.
constexpr uint8_t BurnOf(uint8_t index) {
  return static_cast<uint8_t>(Settings::kShortestBurn +
                              (index % Settings::kBurns));
}

// A spark: its number, and the steps since the burst.
struct Spark {
  uint8_t index;
  uint8_t age;
};

// Lights `spark` of `rocket` where it is within the cube.
void DrawSpark(Frame& frame, internal::Rocket rocket, Spark spark) {
  utl::flash_span<uint8_t> const elevations{kElevations};
  uint8_t const elevation{elevations[spark.index]};
  auto const angle{static_cast<uint8_t>(
      rocket.turn + (spark.index * uint16_t{kGoldenAngle}))};
  int_fast16_t const way{WayAfter(spark.age)};
  int_fast16_t const outward{PartOf(way, Cosine(elevation))};
  // Compound, as the difference is an int, wider than int_fast16_t in the
  // browser, and a cast to it is none on the AVR.
  int_fast16_t upward{PartOf(way, Sine(elevation))};
  upward -= FallAfter(spark.age);
  int_fast16_t const x{PlaceAt(rocket.burst.x, PartOf(outward, Cosine(angle)))};
  int_fast16_t const y{PlaceAt(rocket.burst.y, PartOf(outward, Sine(angle)))};
  int_fast16_t const z{PlaceAt(rocket.burst.z, upward)};
  if (IsWithinTheSides(x) && IsWithinTheSides(y)) {
    frame.SetVoxel(VoxelAt(x), VoxelAt(y), VoxelAt(z));
  }
}

void DrawBurst(Frame& frame, internal::Rocket rocket, uint8_t age) {
  for (uint_fast8_t index{0u}; index < kSparks; index++) {
    Spark const spark{static_cast<uint8_t>(index), age};
    if (age <= BurnOf(spark.index)) {
      DrawSpark(frame, rocket, spark);
    }
  }
}

// Lights the rocket at `layer`, and its tail below.
void DrawRise(Frame& frame, internal::Rocket rocket, uint8_t layer) {
  frame.SetVoxel(rocket.burst.x, rocket.burst.y, layer);
  if (layer > 0u) {
    frame.SetVoxel(rocket.burst.x, rocket.burst.y,
                   static_cast<uint8_t>(layer - 1u));
  }
}

uint8_t PlaceOfChance() {
  return static_cast<uint8_t>(
      Settings::kFirstPlace +
      internal::EffectRandom().Below(Settings::kPlaces));
}

}  // namespace

namespace internal {

Rocket Launched() {
  uint8_t const x{PlaceOfChance()};
  uint8_t const y{PlaceOfChance()};
  auto const z{static_cast<uint8_t>(Settings::kLowestBurst +
                                    EffectRandom().Below(Settings::kBursts))};
  auto const turn{static_cast<uint8_t>(EffectRandom()())};
  return Rocket{Voxel{x, y, z}, turn};
}

void DrawRocket(Frame& frame, Rocket rocket, uint8_t step) {
  auto const rise{
      static_cast<uint8_t>(rocket.burst.z * Settings::kStepsPerLayer)};
  if (step == 0u) {
    return;
  }
  if (step <= rise) {
    DrawRise(frame, rocket,
             static_cast<uint8_t>((step - 1u) / Settings::kStepsPerLayer));
  } else {
    DrawBurst(frame, rocket, static_cast<uint8_t>(step - rise));
  }
}

}  // namespace internal

Fireworks::Fireworks(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void Fireworks::Step() {
  if (IsDone()) {
    return;
  }
  // At the first step, not in the constructor, so that a Playlist that holds
  // it is made when compiling (M-5).
  if (steps_ == 0u) {
    rocket_ = internal::Launched();
  }
  steps_ = static_cast<uint8_t>(steps_ + 1u);
}

void Fireworks::Draw(Frame& frame) const {
  frame.ClearVoxels();
  internal::DrawRocket(frame, rocket_, steps_);
}

bool Fireworks::IsDone() const { return steps_ == Settings::kSteps; }

}  // namespace ledcube

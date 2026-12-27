// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Volcano.h"

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/random.h"
#include "ledcube/graphics/transform.h"
#include "ledcube/math/sine.h"

namespace ledcube {
namespace {

using Settings = internal::VolcanoSettings;

// The cone, its crater in the top layer; each layer is two voxels narrower than
// the one below.
constexpr uint8_t kConeLayers{3u};
constexpr uint8_t kCraterLayer{kConeLayers - 1u};
constexpr uint8_t DiameterAt(uint8_t z) {
  return static_cast<uint8_t>(kLastCoordinate - (2u * z));
}

constexpr uint16_t kTurn{2u * kHalfTurn};
// Its four ridges lie on the diagonals.
constexpr uint8_t kFirstRidge{kQuarterTurn / 2u};
constexpr uint8_t kRidges{4u};

constexpr uint8_t kErupting{Settings::kRumbleSteps};
constexpr uint8_t kCooling{Settings::kRumbleSteps + Settings::kEruptionSteps};

// The streams of lava, close enough to cover the slopes. One breaks out after
// the other, each so many streams further on.
constexpr uint8_t kStreams{32u};
constexpr uint8_t kStreamsApart{11u};
constexpr uint8_t kStepsBetweenStreams{2u};
constexpr uint8_t kLastStream{kErupting +
                              ((kStreams - 1u) * kStepsBetweenStreams)};
static_assert((kLastStream + (kCraterLayer * Settings::kStepsPerLayer)) <
                  kCooling,
              "the slopes are covered before they cool");
// The steps after which a layer has cooled as well, and those between the first
// and the last streams of a layer that go dark.
constexpr uint8_t kStepsPerCooledLayer{12u};
constexpr uint8_t kCoolingSpread{8u};
static_assert((kCooling + (kCraterLayer * kStepsPerCooledLayer) +
               kCoolingSpread) <= internal::kVolcanoSteps,
              "the slopes are dark at the end");

// The bombs, each the golden angle on from the one before.
constexpr uint8_t kGoldenAngle{98u};
constexpr uint8_t kBombs{Settings::kEruptionSteps /
                         Settings::kStepsBetweenBombs};
constexpr uint8_t kFlightSteps{20u};
static_assert((kCooling + kFlightSteps) <= internal::kVolcanoSteps,
              "the last bomb is down at the end");

// The height of a bomb `age` steps after it left the crater, in 16ths of a
// voxel: it rises by 17 at first, and by 2 less each step.
constexpr uint8_t kPartsPerVoxel{16u};
constexpr uint8_t kBombSpeed{19u};
constexpr int16_t HeightAt(uint8_t age) {
  return static_cast<int16_t>((kCraterLayer * kPartsPerVoxel) +
                              (kBombSpeed * age) - (age * (age + 1)));
}
static_assert(HeightAt(kBombSpeed / 2u) < (kLedsPerSide * kPartsPerVoxel),
              "a bomb stays below the top");
static_assert(HeightAt(kFlightSteps - 1u) >= 0, "and above the ground");

// How far apart bombs fly: the width of their ring grows by a voxel in 8 steps
// for the steepest, and by up to 4 for the others.
constexpr uint8_t kSpreads{4u};
constexpr uint8_t kSpreadParts{8u};

// A bomb: its direction, how flat it flies, and the steps since it left.
struct Bomb {
  uint8_t angle;
  uint8_t spread;
  uint8_t age;
};

void Light(Frame& frame, uint8_t angle, uint8_t z) {
  frame.SetVoxel(ToCoordinateOnACircle(Cosine(angle), DiameterAt(z)),
                 ToCoordinateOnACircle(Sine(angle), DiameterAt(z)), z);
}

void DrawMountain(Frame& frame) {
  constexpr uint8_t kBetweenPoints{16u};
  for (uint_fast16_t angle{0u}; angle < kTurn; angle += kBetweenPoints) {
    Light(frame, static_cast<uint8_t>(angle), kCraterLayer);
  }
  for (uint_fast8_t ridge{0u}; ridge < kRidges; ridge++) {
    auto const angle{
        static_cast<uint8_t>(kFirstRidge + (ridge * kQuarterTurn))};
    for (uint_fast8_t z{0u}; z < kCraterLayer; z++) {
      Light(frame, angle, static_cast<uint8_t>(z));
    }
  }
}

// When it is drawn, and how it erupts: the step, and the angle of the first
// bomb.
struct Moment {
  uint8_t step;
  uint8_t turn;
};

// A puff of smoke that rises out of the crater, layer by layer.
void DrawSmoke(Frame& frame, Moment moment) {
  constexpr uint8_t kStepsPerPuff{10u};
  constexpr uint8_t kStepsPerPuffLayer{2u};
  auto const puff{static_cast<uint8_t>(moment.step / kStepsPerPuff)};
  auto const angle{static_cast<uint8_t>(moment.turn + (puff * kGoldenAngle))};
  auto const z{static_cast<uint8_t>(
      kCraterLayer + ((moment.step % kStepsPerPuff) / kStepsPerPuffLayer))};
  frame.SetVoxel(ToCoordinateOnACircle(Cosine(angle), 1u),
                 ToCoordinateOnACircle(Sine(angle), 1u), z);
}

// Whether the mountain is jolted up by a layer at `step`: two steps in four,
// from the start of the quake to the eruption.
bool IsJolted(uint8_t step) {
  constexpr uint8_t kQuake{kErupting - 12u};
  constexpr uint8_t kStepsPerJolt{4u};
  bool const is_up{(step % kStepsPerJolt) >= (kStepsPerJolt / 2u)};
  return (step >= kQuake) && is_up;
}

// A place on the slopes: the number of its stream, and the layers below the
// crater.
struct Reach {
  uint8_t stream;
  uint8_t below;
};

// Whether lava covers `reach` at `step`: from when its stream has run down
// there until it has cooled.
bool IsCovered(Reach reach, uint8_t step) {
  auto const reached{
      static_cast<uint8_t>(kErupting + (reach.stream * kStepsBetweenStreams) +
                           (reach.below * Settings::kStepsPerLayer))};
  auto const cooled{static_cast<uint8_t>(kCooling +
                                         (reach.below * kStepsPerCooledLayer) +
                                         (reach.stream % kCoolingSpread))};
  return (step >= reached) && (step < cooled);
}

void DrawStream(Frame& frame, uint8_t stream, Moment moment) {
  constexpr uint8_t kBetweenStreams{kTurn / kStreams};
  auto const angle{
      static_cast<uint8_t>(stream * kStreamsApart * kBetweenStreams)};
  for (uint_fast8_t below{1u}; below <= kCraterLayer; below++) {
    if (IsCovered(Reach{stream, static_cast<uint8_t>(below)}, moment.step)) {
      Light(frame, angle, static_cast<uint8_t>(kCraterLayer - below));
    }
  }
}

// Lights `bomb` where it is within the cube, and not within the mountain.
void DrawBomb(Frame& frame, Bomb bomb) {
  auto const z{static_cast<uint8_t>(HeightAt(bomb.age) / kPartsPerVoxel)};
  auto const diameter{
      static_cast<uint8_t>((bomb.spread * bomb.age) / kSpreadParts)};
  bool const is_in_the_mountain{(z < kConeLayers) &&
                                (diameter < DiameterAt(z))};
  if ((diameter > kLastCoordinate) || is_in_the_mountain) {
    return;
  }
  frame.SetVoxel(ToCoordinateOnACircle(Cosine(bomb.angle), diameter),
                 ToCoordinateOnACircle(Sine(bomb.angle), diameter), z);
}

void DrawBombs(Frame& frame, Moment moment) {
  for (uint_fast8_t index{0u}; index < kBombs; index++) {
    auto const start{static_cast<uint8_t>(
        kErupting + (index * Settings::kStepsBetweenBombs))};
    // Before its start it wraps around to an age beyond the flight.
    auto const age{static_cast<uint8_t>(moment.step - start)};
    if (age < kFlightSteps) {
      auto const angle{
          static_cast<uint8_t>(moment.turn + (index * kGoldenAngle))};
      auto const spread{static_cast<uint8_t>(1u + (index % kSpreads))};
      DrawBomb(frame, Bomb{angle, spread, age});
    }
  }
}

}  // namespace

Volcano::Volcano(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void Volcano::Step() {
  if (IsDone()) {
    return;
  }
  if (step_ == 0u) {
    turn_ = static_cast<uint8_t>(internal::EffectRandom()());
  }
  step_++;
}

void Volcano::Draw(Frame& frame) const {
  frame.ClearVoxels();
  DrawMountain(frame);
  if (step_ < kErupting) {
    DrawSmoke(frame, Moment{step_, turn_});
    if (IsJolted(step_)) {
      ShiftUpward(frame);
    }
    return;
  }
  for (uint_fast8_t stream{0u}; stream < kStreams; stream++) {
    DrawStream(frame, static_cast<uint8_t>(stream), Moment{step_, turn_});
  }
  DrawBombs(frame, Moment{step_, turn_});
}

}  // namespace ledcube

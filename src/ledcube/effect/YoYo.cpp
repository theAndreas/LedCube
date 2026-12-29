// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/YoYo.h"

#include <Utl.h>
#include <stdint.h>
#include <utl/limits.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/progress.h"

namespace ledcube {
namespace {

using Settings = internal::YoYoSettings;

using internal::Movement;
using internal::StepsInto;

constexpr uint8_t kRun{Settings::kRunSteps};
constexpr uint8_t kClimbStart{kRun + Settings::kSleepSteps};
constexpr uint8_t kRestStart{kClimbStart + kRun};
constexpr uint8_t kSteps{kRestStart + Settings::kRestSteps};

// The hand is the highest layer, and the string hangs from its middle.
constexpr uint8_t kHand{kLastCoordinate};
constexpr uint8_t kFirstOfTheHand{3u};
constexpr uint8_t kLastOfTheHand{5u};
constexpr uint8_t kStringX{4u};
constexpr uint8_t kStringY{4u};

// The yo-yo: two discs, 3 voxels wide, on an axle along y. Its middle is this
// high in the hand and at the end of the string.
constexpr uint8_t kHighest{5u};
constexpr uint8_t kLowest{1u};
constexpr uint8_t kNearDisc{2u};
constexpr uint8_t kFarDisc{6u};

// The square of the time it runs, the parts of its whole way.
constexpr uint16_t kWhole{kRun * kRun};
constexpr uint8_t kWay{kHighest - kLowest};
static_assert(kWhole <= (utl::numeric_limits<uint16_t>::Max() / (kWay + 1u)),
              "a way whose parts fit 16 bits");

// The height of its middle at `step`.
uint8_t HeightAt(uint8_t step) {
  uint8_t const down{StepsInto(step, Movement{0u, kRun})};
  uint8_t const up{StepsInto(step, Movement{kClimbStart, kRun})};
  // The square of the time, as it falls, and the same backward as it climbs.
  uint16_t const run{static_cast<uint8_t>(down - up)};
  auto const square{static_cast<uint16_t>(run * run)};
  // Half a layer more, as the division rounds down.
  auto const parts{static_cast<uint16_t>((square * kWay) + (kWhole / 2u))};
  auto const fallen{static_cast<uint8_t>(parts / kWhole)};
  return static_cast<uint8_t>(kHighest - fallen);
}

// Draws the disc at `y` about the height `z`: a cross, upright or turned by an
// eighth, so that it is seen to spin.
void DrawDisc(Frame& frame, uint8_t y, uint8_t z, bool is_turned) {
  uint8_t const aside{is_turned ? uint8_t{1u} : uint8_t{0u}};
  auto const left{static_cast<uint8_t>(kStringX - 1u)};
  auto const right{static_cast<uint8_t>(kStringX + 1u)};
  frame.SetVoxel(kStringX, y, z);
  frame.SetVoxel(left, y, static_cast<uint8_t>(z - aside));
  frame.SetVoxel(right, y, static_cast<uint8_t>(z + aside));
  frame.SetVoxel(static_cast<uint8_t>(kStringX - aside), y,
                 static_cast<uint8_t>(z + 1u));
  frame.SetVoxel(static_cast<uint8_t>(kStringX + aside), y,
                 static_cast<uint8_t>(z - 1u));
}

}  // namespace

YoYo::YoYo(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void YoYo::Step() {
  step_++;
  if (step_ == kSteps) {
    step_ = 0u;
  }
}

void YoYo::Draw(Frame& frame) const {
  frame.ClearVoxels();
  uint8_t const middle{HeightAt(step_)};
  for (uint8_t place{kFirstOfTheHand}; place <= kLastOfTheHand; place++) {
    frame.SetVoxel(place, kStringY, kHand);
    frame.SetVoxel(kStringX, place, kHand);
  }
  for (uint8_t z{middle}; z < kHand; z++) {
    frame.SetVoxel(kStringX, kStringY, z);
  }
  for (uint8_t y{kNearDisc}; y <= kFarDisc; y++) {
    frame.SetVoxel(kStringX, y, middle);
  }
  bool const spins{step_ < kRestStart};
  bool const is_turned{spins &&
                       (((step_ / Settings::kStepsPerEighth) % 2u) != 0u)};
  DrawDisc(frame, kNearDisc, middle, is_turned);
  DrawDisc(frame, kFarDisc, middle, is_turned);
}

}  // namespace ledcube

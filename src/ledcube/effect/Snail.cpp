// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Snail.h"

#include <Utl.h>
#include <avr/pgmspace.h>
#include <stdint.h>
#include <utl/array.h>
#include <utl/attributes.h>
#include <utl/flash_span.h>
#include <utl/min_max.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/progress.h"
#include "ledcube/graphics/draw.h"

namespace ledcube {
namespace {

using Settings = internal::SnailSettings;

using internal::Movement;
using internal::StepsInto;

// The parts it draws in one after another: 2 voxels of each feeler, the head,
// and 3 voxels of the foot, which the shell is lowered onto the ground with.
constexpr uint8_t kFootParts{3u};
constexpr uint8_t kHeadPart{kFootParts + 1u};
constexpr uint8_t kParts{kHeadPart + 2u};

constexpr Movement kCreep{0u, Settings::kVoxels * Settings::kStepsPerVoxel};
constexpr Movement kDrawIn{kCreep.steps, kParts * Settings::kDrawInSteps};
constexpr Movement kStretch{
    kDrawIn.start + kDrawIn.steps + Settings::kHideSteps,
    kParts * Settings::kStretchSteps};
static_assert((kStretch.start + kStretch.steps + Settings::kWaitSteps) ==
                  Settings::kStepsPerRound,
              "a round as long as the counter of its steps");

// One voxel in four of the ground is dark, so that it is seen to pass.
constexpr uint8_t kGapOneIn{4u};
static_assert((Settings::kVoxels % kGapOneIn) == 0u,
              "a ground that is as before after a round");

// The snail is 4 voxels wide, its shell 5 long and high, from x 0 on.
constexpr uint8_t kSide{2u};
constexpr uint8_t kOtherSide{5u};
constexpr uint8_t kShellSize{5u};
constexpr uint8_t kShellEnd{kShellSize - 1u};
constexpr uint8_t kHeadStart{kLastCoordinate - 1u};
constexpr uint8_t kHeadTop{3u};

// The shell from the side, from its lowest layer up, bit 0 the voxel at x 0: a
// spiral.
constexpr utl::array<uint8_t, kShellSize> kSpiral PROGMEM{
    {0x0Eu, 0x1Du, 0x15u, 0x11u, 0x0Eu}};

void DrawGround(Frame& frame, uint8_t crept) {
  for (uint8_t x{0u}; x < kLedsPerSide; x++) {
    bool const is_lit{((x + crept) % kGapOneIn) != 0u};
    if (is_lit) {
      frame.SetVoxelsY(x, 0u, internal::kRowLit);
    }
  }
}

void DrawShell(Frame& frame, uint8_t lowest) {
  utl::flash_span<uint8_t> const spiral{kSpiral};
  for (uint8_t up{0u}; up < kShellSize; up++) {
    for (uint8_t y{kSide}; y <= kOtherSide; y++) {
      frame.SetVoxelsX(y, static_cast<uint8_t>(lowest + up), spiral[up]);
    }
  }
}

// Draws the foot below the shell and as far as it is out, and the head on it.
void DrawBody(Frame& frame, uint8_t out) {
  uint8_t const foot{utl::Min(out, kFootParts)};
  Voxel const toe{static_cast<uint8_t>(kShellEnd + foot), kOtherSide, 1u};
  // Cannot fail: the foot and the head lie within the cube.
  utl::Discard(DrawBox(frame, Voxel{0u, kSide, 1u}, toe, BoxStyle::kFilled));
  if (out >= kHeadPart) {
    utl::Discard(DrawBox(frame, Voxel{kHeadStart, kSide, 2u},
                         Voxel{kLastCoordinate, kOtherSide, kHeadTop},
                         BoxStyle::kFilled));
  }
}

// Draws the feeler at `y`, `length` voxels high.
void DrawFeeler(Frame& frame, uint8_t y, uint8_t length) {
  // Cannot fail: the feelers lie within the cube.
  utl::Discard(DrawBox(
      frame, Voxel{kLastCoordinate, y, kHeadTop},
      Voxel{kLastCoordinate, y, static_cast<uint8_t>(kHeadTop + length)},
      BoxStyle::kFilled));
}

}  // namespace

Snail::Snail(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void Snail::Step() { step_++; }

void Snail::Draw(Frame& frame) const {
  frame.ClearVoxels();
  auto const crept{static_cast<uint8_t>(StepsInto(step_, kCreep) /
                                        Settings::kStepsPerVoxel)};
  DrawGround(frame, crept);
  auto const drawn_in{
      static_cast<uint8_t>(StepsInto(step_, kDrawIn) / Settings::kDrawInSteps)};
  auto const stretched{static_cast<uint8_t>(StepsInto(step_, kStretch) /
                                            Settings::kStretchSteps)};
  auto const out{static_cast<uint8_t>((kParts - drawn_in) + stretched)};
  bool const is_hidden{out == 0u};
  DrawShell(frame, is_hidden ? uint8_t{1u} : uint8_t{2u});
  if (!is_hidden) {
    DrawBody(frame, out);
  }
  if (out > kHeadPart) {
    // Where it creeps, it feels its way with one feeler and the other by turns.
    auto const length{static_cast<uint8_t>(out - kHeadPart)};
    bool const feels{(length > 1u) && (step_ < kCreep.steps)};
    bool const is_left{(crept % 2u) != 0u};
    bool const left_is_short{feels && is_left};
    bool const right_is_short{feels && !is_left};
    DrawFeeler(frame, kSide, left_is_short ? uint8_t{1u} : length);
    DrawFeeler(frame, kOtherSide, right_is_short ? uint8_t{1u} : length);
  }
}

}  // namespace ledcube

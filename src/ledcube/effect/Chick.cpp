// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Chick.h"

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
#include "ledcube/graphics/transform.h"
#include "ledcube/math/sine.h"

namespace ledcube {
namespace {

using Settings = internal::ChickSettings;

using internal::Movement;
using internal::StepsInto;

// The first layer of the lid, which is off once it is as many layers higher.
constexpr uint8_t kLid{4u};
constexpr uint8_t kLifts{kLedsPerSide - kLid};

constexpr Movement kWobble{Settings::kStillSteps, Settings::kWobbleSteps};
constexpr Movement kCrack{kWobble.start + kWobble.steps, Settings::kCrackSteps};
constexpr Movement kLift{kCrack.start + kCrack.steps,
                         kLifts * Settings::kLiftSteps};
constexpr Movement kShell{kLift.start + kLift.steps,
                          kLid * Settings::kShellSteps};
constexpr Movement kHop{kShell.start + kShell.steps,
                        2u * Settings::kHops * Settings::kHopSteps};
static_assert((kHop.start + kHop.steps) == Settings::kStepsPerRound,
              "a round as long as the counter of its steps");
static_assert(((Settings::kWobbleSteps * Settings::kWobblePerStep) %
               (2u * kHalfTurn)) == 0u,
              "an egg that stands upright when it cracks");

// The radii of the egg, layer by layer, in half voxels: its lid leans over
// where it wobbles.
constexpr utl::array<uint8_t, kLedsPerSide> kRadii PROGMEM{
    {5u, 8u, 8u, 8u, 6u, 6u, 4u, 2u}};

/*
 * The chick, which looks toward x 7: its body and its head by two corners each,
 * and the voxels of its legs, its tail, its beak and its eyes. It is as wide
 * from y 2 to 5, but for its legs, its tail and its beak, which are in the
 * middle, and its wings, which are beside it.
 */
constexpr uint8_t kSide{2u};
constexpr uint8_t kOtherSide{5u};
constexpr uint8_t kMiddle{3u};
constexpr uint8_t kLeg{3u};
constexpr Voxel kBody{1u, kSide, 1u};
constexpr Voxel kBodyEnd{4u, kOtherSide, 3u};
constexpr uint8_t kTail{0u};
constexpr uint8_t kHead{4u};
constexpr uint8_t kHeadEnd{6u};
constexpr uint8_t kNeck{4u};
constexpr uint8_t kCrown{6u};
constexpr uint8_t kEye{5u};
constexpr uint8_t kWing{2u};

// Draws the layers of the egg from `first` up to the one before `end`, each
// `lifted` above its place, but for what lies above the cube.
struct Layers {
  uint8_t first;
  uint8_t end;
  uint8_t lifted;
};

void DrawEgg(Frame& frame, Layers layers) {
  utl::flash_span<uint8_t> const radii{kRadii};
  for (uint8_t layer{layers.first}; layer < layers.end; layer++) {
    auto const z{static_cast<uint8_t>(layer + layers.lifted)};
    if (z < kLedsPerSide) {
      // Cannot fail: the layer lies within the cube.
      utl::Discard(DrawCircle(frame, Plane{Axis::kZ, z}, radii[layer],
                              CircleStyle::kRing));
    }
  }
}

// Leans the lid over, which is all there is in `frame`.
void Lean(Frame& frame, uint8_t wobbled) {
  auto const angle{static_cast<uint8_t>(wobbled * Settings::kWobblePerStep)};
  int_fast16_t const lean{internal::Swung(1u, 1u, Sine(angle))};
  if (lean > 1) {
    ShiftBackward(frame);
  }
  if (lean < 1) {
    ShiftForward(frame);
  }
}

// The crack: how many columns along x it has reached, and the lowest layer of
// the lid above it.
struct Crack {
  uint8_t columns;
  uint8_t lid;
};

// Draws `crack`, a zigzag of dark voxels: at an even x below the edge of the
// lid, and at an odd one above it.
void DrawCrack(Frame& frame, Crack crack) {
  for (uint8_t x{0u}; x < crack.columns; x++) {
    bool const is_above{(x % 2u) != 0u};
    uint8_t const z{is_above ? crack.lid : uint8_t{kLid - 1u}};
    if (z < kLedsPerSide) {
      frame.SetVoxelsY(x, z, 0u);
    }
  }
}

// Draws the box from `from` to `to`, `up` layers higher.
void DrawPart(Frame& frame, Voxel from, Voxel to, uint8_t up) {
  // Cannot fail: the chick lies within the cube, and so it does where it hops.
  utl::Discard(DrawBox(
      frame, Voxel{from.x, from.y, static_cast<uint8_t>(from.z + up)},
      Voxel{to.x, to.y, static_cast<uint8_t>(to.z + up)}, BoxStyle::kFilled));
}

// Draws the chick `up` layers above the floor, its wings as much higher, and of
// its head the layers up to `crown`.
void DrawChick(Frame& frame, uint8_t crown, uint8_t up) {
  DrawPart(frame, Voxel{kLeg, kMiddle, 0u}, Voxel{kLeg, kMiddle + 1u, 0u}, up);
  DrawPart(frame, kBody, kBodyEnd, up);
  DrawPart(frame, Voxel{kTail, kMiddle, kBodyEnd.z},
           Voxel{kTail, kMiddle + 1u, kBodyEnd.z}, up);
  auto const wing{static_cast<uint8_t>(kBody.z + (2u * up))};
  for (uint8_t const y : {uint8_t{kSide - 1u}, uint8_t{kOtherSide + 1u}}) {
    DrawPart(frame, Voxel{kWing, y, wing}, Voxel{kWing + 1u, y, wing}, 0u);
  }
  DrawPart(frame, Voxel{kHead, kSide, kNeck},
           Voxel{kHeadEnd, kOtherSide, crown}, up);
  DrawPart(frame, Voxel{kLastCoordinate, kMiddle, kNeck},
           Voxel{kLastCoordinate, kMiddle + 1u, kNeck}, up);
  // The eyes are dark right through the head, so that they are seen.
  frame.SetVoxelsY(kEye, static_cast<uint8_t>(kEye + up), 0u);
}

}  // namespace

Chick::Chick(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void Chick::Step() { step_++; }

void Chick::Draw(Frame& frame) const {
  frame.ClearVoxels();
  auto const lifted{
      static_cast<uint8_t>(StepsInto(step_, kLift) / Settings::kLiftSteps)};
  DrawEgg(frame, Layers{kLid, kLedsPerSide, lifted});
  Lean(frame, StepsInto(step_, kWobble));
  auto const fallen{
      static_cast<uint8_t>(StepsInto(step_, kShell) / Settings::kShellSteps)};
  auto const left{static_cast<uint8_t>(kLid - fallen)};
  DrawEgg(frame, Layers{0u, left, 0u});
  auto const cracked{static_cast<uint8_t>(
      (StepsInto(step_, kCrack) * kLedsPerSide) / kCrack.steps)};
  DrawCrack(frame, Crack{cracked, static_cast<uint8_t>(kLid + lifted)});
  if (lifted > 0u) {
    auto const crown{static_cast<uint8_t>(kLid - 1u + lifted)};
    uint8_t const hopped{StepsInto(step_, kHop)};
    bool const is_up{((hopped / Settings::kHopSteps) % 2u) != 0u};
    DrawChick(frame, utl::Min(crown, kCrown),
              is_up ? uint8_t{1u} : uint8_t{0u});
  }
}

}  // namespace ledcube

// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/DoublePendulum.h"

#include <Utl.h>
#include <stdint.h>
#include <utl/attributes.h>
#include <utl/clamp.h>
#include <utl/limits.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/random.h"
#include "ledcube/graphics/draw.h"
#include "ledcube/math/sine.h"

namespace ledcube {
namespace {

using internal::Arm;
using internal::kGravity;
using internal::kWavePeak;
using internal::Pendulum;
using Settings = internal::DoublePendulumSettings;

constexpr uint16_t kWholeTurn{256u};
static_assert((kWholeTurn % Settings::kStepsPerTurn) == 0u,
              "a plane that turns on where the count of the steps wraps");

// The parts of a speed in one of an angle, and those of an angle in one of the
// 256ths of a turn that Sine() takes.
constexpr int16_t kSpeedParts{16};
constexpr uint16_t kAngleParts{256u};

/*
 * The square of a speed over this is the pull of an arm that turns, in the unit
 * of kGravity: a radian, 65536 / (2 * pi) of an angle's parts, 10430, times
 * kSpeedParts.
 */
constexpr int32_t kSpeedPerPull{166880};

// The parts of a step it is reckoned in, so that a fast arm goes no further in
// one than its pull is about the same.
constexpr uint8_t kPartsPerStep{4u};

// How far the energy is brought back in a step: the speeds change by one part
// in so many.
constexpr int16_t kPartToHold{64};

uint8_t DirectionOf(Arm const& arm) {
  return static_cast<uint8_t>(arm.angle / kAngleParts);
}

// The pull of two arms at these speeds, each the other's; of an arm with
// itself, its own.
int32_t PullOf(Arm const& a, Arm const& b) {
  // At most 32767 * 32767, within 32 bits.
  return (static_cast<int32_t>(a.speed) * b.speed) / kSpeedPerPull;
}

int32_t Scaled(int32_t value, int8_t wave) {
  return (value * wave) / kWavePeak;
}

// `arm` at `gain` more speed, a quarter of a step later.
Arm Turned(Arm const& arm, int32_t gain) {
  constexpr int32_t kMost{utl::numeric_limits<int16_t>::Max()};
  auto const speed{
      static_cast<int16_t>(utl::Clamp(arm.speed + gain, -kMost, kMost))};
  uint16_t angle{arm.angle};
  angle += static_cast<uint16_t>(speed / kSpeedParts);
  return Arm{angle, speed};
}

/*
 * The equations of the double pendulum of two arms alike: with a and b the
 * angles, d = a - b, and p and q the pulls of the two arms,
 *   a'' = (-3 g sin a - g sin(a - 2 b) - 2 sin d (q + p cos d)) / (3 - cos 2 d)
 *   b'' = 2 sin d (2 p + 2 g cos a + q cos d) / (3 - cos 2 d)
 * Numerators and denominators are 127 times as large, as Sine() gives them. The
 * numerators stay below 6 million, as a pull is below 6435.
 */
Pendulum SwungInPart(Pendulum const& pendulum) {
  uint8_t const upper{DirectionOf(pendulum.upper)};
  uint8_t const lower{DirectionOf(pendulum.lower)};
  auto const between{static_cast<uint8_t>(upper - lower)};
  auto const beyond{static_cast<uint8_t>(between - lower)};
  auto const twice{static_cast<uint8_t>(2u * between)};
  int32_t const upper_pull{PullOf(pendulum.upper, pendulum.upper)};
  int32_t const lower_pull{PullOf(pendulum.lower, pendulum.lower)};
  int32_t const across{2 * static_cast<int32_t>(Sine(between))};
  int32_t const weight{(3 * kGravity * Sine(upper)) +
                       (kGravity * Sine(beyond))};
  int32_t const on_upper{lower_pull + Scaled(upper_pull, Cosine(between))};
  int32_t const on_lower{(2 * upper_pull) +
                         Scaled(2 * kGravity, Cosine(upper)) +
                         Scaled(lower_pull, Cosine(between))};
  auto const inertia{static_cast<int32_t>((3 * kWavePeak) - Cosine(twice))};
  int32_t const upper_gain{(-weight - (across * on_upper)) / inertia};
  int32_t const lower_gain{(across * on_lower) / inertia};
  return Pendulum{Turned(pendulum.upper, upper_gain),
                  Turned(pendulum.lower, lower_gain)};
}

/*
 * `speed` brought a part up where the energy is too low, or down where it is
 * too high: without it, the rounding of the steps lets the pendulum come to
 * rest.
 */
int16_t Held(int16_t speed, bool is_too_low) {
  constexpr int32_t kMost{utl::numeric_limits<int16_t>::Max()};
  int32_t const part{speed / kPartToHold};
  int32_t const held{is_too_low ? (speed + part) : (speed - part)};
  return static_cast<int16_t>(utl::Clamp(held, -kMost, kMost));
}

// How far aside and how far up the end of an arm lies, as a wave of Sine() is
// to the whole cube.
struct Reach {
  int8_t aside;
  int8_t up;
};

// The end of `arm` from where it hangs: half as far as the cube reaches.
Reach ReachOf(Arm const& arm) {
  uint8_t const direction{DirectionOf(arm)};
  return Reach{static_cast<int8_t>(Sine(direction) / 2),
               static_cast<int8_t>(-Cosine(direction) / 2)};
}

Voxel PlaceOf(Reach reach, uint8_t plane) {
  auto const along_x{
      static_cast<int8_t>((reach.aside * Cosine(plane)) / kWavePeak)};
  auto const along_y{
      static_cast<int8_t>((reach.aside * Sine(plane)) / kWavePeak)};
  return Voxel{ToCoordinate(along_x), ToCoordinate(along_y),
               ToCoordinate(reach.up)};
}

Voxel JointOf(Pendulum const& pendulum, uint8_t plane) {
  return PlaceOf(ReachOf(pendulum.upper), plane);
}

Voxel TipOf(Pendulum const& pendulum, uint8_t plane) {
  Reach const joint{ReachOf(pendulum.upper)};
  Reach const arm{ReachOf(pendulum.lower)};
  return PlaceOf(Reach{static_cast<int8_t>(joint.aside + arm.aside),
                       static_cast<int8_t>(joint.up + arm.up)},
                 plane);
}

uint8_t PlaneAt(uint16_t step) {
  return static_cast<uint8_t>(step / Settings::kStepsPerTurn);
}

/*
 * Both arms in the upper half, the upper one by chance, at rest. The lower one
 * leans, so that they are never in balance: straight up, both would stand still
 * for good.
 */
Pendulum StartOfChance() {
  constexpr uint8_t kLeaning{kQuarterTurn + (kQuarterTurn / 2u)};
  auto const direction{
      static_cast<uint8_t>(kQuarterTurn + internal::DrawnBelow(kHalfTurn))};
  return Pendulum{Arm{static_cast<uint16_t>(direction * kAngleParts), 0},
                  Arm{static_cast<uint16_t>(kLeaning * kAngleParts), 0}};
}

}  // namespace

namespace internal {

Pendulum Swung(Pendulum const& pendulum) {
  Pendulum swung{pendulum};
  for (uint_fast8_t part{0u}; part < kPartsPerStep; part++) {
    swung = SwungInPart(swung);
  }
  bool const is_too_low{EnergyOf(swung) < kEnergyHeld};
  swung.upper.speed = Held(swung.upper.speed, is_too_low);
  swung.lower.speed = Held(swung.lower.speed, is_too_low);
  return swung;
}

int32_t EnergyOf(Pendulum const& pendulum) {
  Arm const& upper{pendulum.upper};
  Arm const& lower{pendulum.lower};
  auto const between{
      static_cast<uint8_t>(DirectionOf(upper) - DirectionOf(lower))};
  int32_t const of_motion{PullOf(upper, upper) + (PullOf(lower, lower) / 2) +
                          Scaled(PullOf(upper, lower), Cosine(between))};
  int32_t const depth{Scaled(2 * kGravity, Cosine(DirectionOf(upper))) +
                      Scaled(kGravity, Cosine(DirectionOf(lower)))};
  return of_motion - depth;
}

}  // namespace internal

DoublePendulum::DoublePendulum(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void DoublePendulum::Step() {
  if (!started_) {
    pendulum_ = StartOfChance();
    started_ = true;
  }
  pendulum_ = internal::Swung(pendulum_);
  step_++;
  trail_.Add(TipOf(pendulum_, PlaneAt(step_)));
}

void DoublePendulum::Draw(Frame& frame) const {
  frame.ClearVoxels();
  trail_.Draw(frame);
  uint8_t const plane{PlaneAt(step_)};
  Voxel const middle{PlaceOf(Reach{0, 0}, plane)};
  Voxel const joint{JointOf(pendulum_, plane)};
  // Cannot fail: a coordinate of ToCoordinate() lies within the cube.
  utl::Discard(DrawLine(frame, middle, joint));
  utl::Discard(DrawLine(frame, joint, TipOf(pendulum_, plane)));
}

}  // namespace ledcube

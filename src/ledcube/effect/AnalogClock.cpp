// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/AnalogClock.h"

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/graphics/draw.h"
#include "ledcube/math/sine.h"
#include "ledcube/text/TimeOfDay.h"

namespace ledcube {
namespace {

using Settings = internal::AnalogClockSettings;

constexpr uint8_t kHoursOnTheDial{12u};
// A turn, in 256ths, and the minutes the hour hand takes for it, 720: their
// ratio 16 / 45 in its least terms, so that 719 * 16 stays within 16 bits.
constexpr uint16_t kTurn{256u};
constexpr uint16_t kHourHandParts{16u};
constexpr uint16_t kHourHandMinutes{45u};
static_assert((kTurn * kHourHandMinutes) == (kHourHandParts * kHoursOnTheDial *
                                             internal::kMinutesPerHour),
              "the hour hand turns once in 12 hours");

/*
 * The dial on the front face; a hand starts on a circle of a voxel about its
 * middle, in the middle voxel on the hand's side, and the minute hand ends
 * on the edge.
 */
constexpr uint8_t kFront{0u};
constexpr uint8_t kHandStartDiameter{1u};
constexpr uint8_t kMinuteHandDiameter{kLastCoordinate};

// The shortest hour hand that points to each of the 12 hours apart: one on a
// circle of 3 or 4 voxels meets too few of them, and tells only 8 or 11.
constexpr uint8_t kHourHandApart{5u};
static_assert(Settings::kHourHandDiameter >= kHourHandApart,
              "an hour hand that points to each of the 12 hours apart");
// The hour hand's farthest voxel, where it points to 3, short of the edge
// that the minute hand reaches.
static_assert(ToCoordinateOnACircle(internal::kWavePeak,
                                    Settings::kHourHandDiameter) <
                  kLastCoordinate,
              "an hour hand shorter than the minute hand");

/*
 * The voxel of the front face at `angle`, in 256ths of a turn clockwise from
 * 12, on the circle of `diameter` voxels about its middle: y to the right, z
 * up, as the face is seen from the front.
 */
Voxel OnTheDial(uint8_t angle, uint8_t diameter) {
  uint8_t const y{ToCoordinateOnACircle(Sine(angle), diameter)};
  uint8_t const z{ToCoordinateOnACircle(Cosine(angle), diameter)};
  return Voxel{kFront, y, z};
}

void DrawHand(Frame& frame, uint8_t angle, uint8_t diameter) {
  // Cannot fail: both ends lie on the face.
  DrawLine(frame, OnTheDial(angle, kHandStartDiameter),
           OnTheDial(angle, diameter));
}

void DrawMarks(Frame& frame) {
  for (uint_fast8_t quarter{0u}; quarter < 4u; quarter++) {
    auto const angle{static_cast<uint8_t>(quarter * kQuarterTurn)};
    Voxel const mark{OnTheDial(angle, kMinuteHandDiameter)};
    frame.SetVoxel(mark.x, mark.y, mark.z);
  }
}

}  // namespace

namespace internal {

uint8_t HourAngleOf(TimeOfDay time) {
  auto const hour{static_cast<uint8_t>(time.hours % kHoursOnTheDial)};
  auto const minute_of_dial{static_cast<uint_fast16_t>(
      (hour * internal::kMinutesPerHour) + time.minutes)};
  return static_cast<uint8_t>((minute_of_dial * kHourHandParts) /
                              kHourHandMinutes);
}

uint8_t MinuteAngleOf(TimeOfDay time) {
  auto const minute{static_cast<uint_fast16_t>(time.minutes)};
  return static_cast<uint8_t>((minute * kTurn) / internal::kMinutesPerHour);
}

}  // namespace internal

AnalogClock::AnalogClock(TimeOfDay time) : time_{time} {}

void AnalogClock::Step() { done_ = true; }

void AnalogClock::Draw(Frame& frame) const {
  frame.ClearVoxels();
  DrawMarks(frame);
  if (internal::IsWithinTheDay(time_)) {
    DrawHand(frame, internal::HourAngleOf(time_), Settings::kHourHandDiameter);
    DrawHand(frame, internal::MinuteAngleOf(time_), kMinuteHandDiameter);
  }
}

bool AnalogClock::IsDone() const { return done_; }

}  // namespace ledcube

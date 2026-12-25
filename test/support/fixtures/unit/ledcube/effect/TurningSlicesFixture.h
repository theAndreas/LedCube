// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/effect/TurningSlicesTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_TURNINGSLICESFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_TURNINGSLICESFIXTURE_H_

#include <Utl.h>
#include <gtest/gtest.h>
#include <stdint.h>
#include <utl/array.h>
#include <utl/attributes.h>
#include <utl/bit.h>

#include <initializer_list>
#include <string>

#include "ledcube/Frame.h"
#include "ledcube/effect/TurningSlices.h"
#include "ledcube/effect/random.h"
#include "ledcube/graphics/transform.h"
#include "test/support/frames.h"

namespace ledcube {

// The steps of a quarter turn of a slice.
constexpr uint8_t kTurningSteps{7u};
// The steps the cube rests after a quarter turn.
constexpr uint8_t kTurningRests{internal::TurningSlicesSettings::kRestSteps};
// The planes of a slice.
constexpr uint8_t kTurningPlanes{
    internal::TurningSlicesSettings::kPlanesPerSlice};

// The axes a slice may turn about, in the order of the enumerators.
constexpr utl::array<Axis, 3u> kTurningAxes{{Axis::kX, Axis::kY, Axis::kZ}};

// A circle and the steps of a quarter turn at which it moves, step s as bit s.
struct TurningCircle {
  uint8_t circle;
  uint8_t steps;
};

class TurningCircleTest : public ::testing::TestWithParam<TurningCircle> {};

inline std::string TurningCircleName(
    ::testing::TestParamInfo<TurningCircle> const& info) {
  return "Circle" + std::to_string(info.param.circle);
}

// The name of a case of `slice`: its axis, first plane and direction.
inline std::string TurningSliceName(
    ::testing::TestParamInfo<internal::Slice> const& info) {
  internal::Slice const slice{info.param};
  constexpr utl::array<char const*, 3u> kNames{{"X", "Y", "Z"}};
  bool const clockwise{slice.direction == RotationDirection::kClockwise};
  std::string const axis{kNames[static_cast<uint8_t>(slice.first.axis)]};
  return axis + std::to_string(slice.first.index) +
         (clockwise ? "Clockwise" : "Counterclockwise");
}

/*
 * `frame` with the circles of each plane of `slice` that `circles` names,
 * circle c as bit c - 1, moved a voxel on.
 */
inline Frame ShiftedCircles(Frame frame, internal::Slice slice,
                            uint8_t circles) {
  for (uint8_t i{0u}; i < kTurningPlanes; i++) {
    Plane const plane{slice.first.axis,
                      static_cast<uint8_t>(slice.first.index + i)};
    for (uint8_t circle{1u}; circle <= 4u; circle++) {
      if (utl::Bit<uint8_t>::ReadBit(circles,
                                     static_cast<uint8_t>(circle - 1u))) {
        utl::Discard(ShiftCircle(frame, plane, slice.direction, circle));
      }
    }
  }
  return frame;
}

// A step of a quarter turn and the circles that move at it, circle c as bit
// c - 1.
struct TurningStep {
  uint8_t step;
  uint8_t circles;
};

// Each test of a step seeds the effects with 1.
class TurningStepTest : public ::testing::TestWithParam<TurningStep> {
 protected:
  void SetUp() override { SeedEffects(1u); }
};

inline std::string TurningStepName(
    ::testing::TestParamInfo<TurningStep> const& info) {
  return "Step" + std::to_string(info.param.step);
}

// `frame` with each plane of `slice` turned a quarter at once.
inline Frame RotatedSlice(Frame frame, internal::Slice slice) {
  for (uint8_t i{0u}; i < kTurningPlanes; i++) {
    Plane const plane{slice.first.axis,
                      static_cast<uint8_t>(slice.first.index + i)};
    utl::Discard(Rotate(frame, plane, slice.direction));
  }
  return frame;
}

// `frame` with `slice` turned a quarter by the steps of TurnSliceAt().
inline Frame TurnedInSteps(Frame frame, internal::Slice slice) {
  for (uint8_t step{0u}; step < kTurningSteps; step++) {
    internal::TurnSliceAt(frame, slice, step);
  }
  return frame;
}

// Each test of a slice turned in steps seeds the effects with 1.
class TurningSliceTest : public ::testing::TestWithParam<internal::Slice> {
 protected:
  void SetUp() override { SeedEffects(1u); }
};

/*
 * The bit of `slice` among the slices of 2 planes: 8 * axis + its first plane +
 * direction, 0 clockwise.
 */
inline uint8_t TurningBitOf(internal::Slice slice) {
  bool const counterclockwise{slice.direction ==
                              RotationDirection::kCounterclockwise};
  return static_cast<uint8_t>((8u * static_cast<uint8_t>(slice.first.axis)) +
                              slice.first.index + (counterclockwise ? 1u : 0u));
}

// The slices that, turned a quarter, make `after` of `before`, each as its bit.
inline uint32_t TurnedSlicesOf(Frame const& before, Frame const& after) {
  uint32_t turned{0u};
  for (Axis const axis : kTurningAxes) {
    for (uint8_t index{0u}; index < kLedsPerSide; index += kTurningPlanes) {
      for (RotationDirection const direction :
           {RotationDirection::kClockwise,
            RotationDirection::kCounterclockwise}) {
        internal::Slice const slice{Plane{axis, index}, direction};
        bool const same{CountDiffering(RotatedSlice(before, slice), after) ==
                        0u};
        turned =
            utl::Bit<uint32_t>::WriteBit(turned, TurningBitOf(slice), same);
      }
    }
  }
  return turned;
}

/*
 * Slices of chance: those of each axis, slice and direction drawn, each as
 * its bit; and the slices drawn whose first plane does not start a slice of 2
 * within the cube.
 */
struct TurningDraws {
  uint32_t drawn;
  uint16_t astray;
};

inline TurningDraws TurningDrawsOf(uint16_t slices) {
  TurningDraws draws{0u, 0u};
  for (uint16_t i{0u}; i < slices; i++) {
    internal::Slice const slice{internal::SliceOfChance()};
    bool const starts{(slice.first.index < kLedsPerSide) &&
                      ((slice.first.index % 2u) == 0u)};
    if (!starts) {
      draws.astray++;
    }
    draws.drawn = utl::Bit<uint32_t>::SetBit(draws.drawn, TurningBitOf(slice));
  }
  return draws;
}

// The voxels lit in frames of chance, and those lit in any.
struct TurningFrames {
  uint16_t lit;
  Frame ever;
};

inline TurningFrames TurningFramesOf(uint8_t frames) {
  TurningFrames chance{0u, Frame{}};
  for (uint8_t i{0u}; i < frames; i++) {
    Frame const frame{internal::FrameOfChance()};
    chance.lit = static_cast<uint16_t>(chance.lit + CountLit(frame));
    for (uint8_t z{0u}; z < kLedsPerSide; z++) {
      for (uint8_t y{0u}; y < kLedsPerSide; y++) {
        chance.ever.SetVoxelsX(
            y, z,
            utl::Bit<uint8_t>::Combine(chance.ever.GetVoxelsX(y, z),
                                       frame.GetVoxelsX(y, z)));
      }
    }
  }
  return chance;
}

// What `slices` draws after `steps` steps more.
inline Frame DrawnAfter(TurningSlices& slices, uint16_t steps) {
  for (uint16_t i{0u}; i < steps; i++) {
    slices.Step();
  }
  Frame frame;
  slices.Draw(frame);
  return frame;
}

/*
 * What `turns` turns showed after the first step: at how many the cube at the
 * end of the turn was not the one before it with a slice turned a quarter; at
 * how many it changed while it rested; at how many the lit voxels were not as
 * many as at the first step; and the slices turned, each as its bit.
 */
struct TurningRun {
  uint16_t not_turned;
  uint16_t not_resting;
  uint16_t not_kept;
  uint32_t turned;
};

inline TurningRun TurningRunOf(TurningSlices& slices, uint16_t turns) {
  TurningRun run{0u, 0u, 0u, 0u};
  Frame before{DrawnAfter(slices, 1u)};
  uint16_t const lit{CountLit(before)};
  for (uint16_t turn{0u}; turn < turns; turn++) {
    Frame const turned{DrawnAfter(slices, kTurningSteps)};
    Frame const rested{DrawnAfter(slices, kTurningRests)};
    uint32_t const slices_turned{TurnedSlicesOf(before, turned)};
    if (slices_turned == 0u) {
      run.not_turned++;
    }
    run.turned = utl::Bit<uint32_t>::Combine(run.turned, slices_turned);
    if (CountDiffering(turned, rested) != 0u) {
      run.not_resting++;
    }
    if (CountLit(rested) != lit) {
      run.not_kept++;
    }
    before = rested;
  }
  return run;
}

// Each test seeds the effects with 1.
class TurningSlicesTest : public ::testing::Test {
 protected:
  void SetUp() override { SeedEffects(1u); }
};

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_EFFECT_TURNINGSLICESFIXTURE_H_

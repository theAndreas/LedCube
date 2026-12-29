// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Octopus.h"

#include <Utl.h>
#include <stdint.h>
#include <utl/attributes.h>

#include "ledcube/Frame.h"
#include "ledcube/graphics/draw.h"
#include "ledcube/math/sine.h"

namespace ledcube {
namespace {

using Settings = internal::OctopusSettings;

// The head: a wide layer above and below the middle, and a narrow one at its
// top and its bottom, by their radii in half voxels.
constexpr uint8_t kHeadBottom{4u};
constexpr uint8_t kHeadLayers{kLedsPerSide - kHeadBottom};
constexpr uint8_t kNarrow{4u};
constexpr uint8_t kWide{6u};

// The eyes are dark, in this layer of the head and these first two rows of it.
constexpr uint8_t kEyeLayer{5u};
constexpr uint8_t kEyeRow{1u};
constexpr uint8_t kLeftEye{2u};
constexpr uint8_t kRightEye{5u};

/*
 * The arms go down from the head to the floor, wider apart from layer to layer:
 * the diameter of the circle they begin on, in voxels, and by how much each
 * reaches out beyond its circle and draws in.
 */
constexpr uint8_t kArms{8u};
constexpr uint8_t kArmLength{4u};
constexpr uint8_t kFirstDiameter{3u};
constexpr uint8_t kReach{1u};
static_assert((kFirstDiameter + (kArmLength - 1u) + kReach) <= kLastCoordinate,
              "arms within the cube");

/*
 * In 256ths of a turn: from an arm to the next, how much its wave is ahead, and
 * how much the wave is behind from a layer to the one below. The sideward swing
 * is a part of the wave, a quarter turn ahead.
 */
constexpr uint8_t kAnglePerArm{(2u * kHalfTurn) / kArms};
constexpr uint8_t kAheadPerArm{96u};
constexpr uint8_t kBehindPerLayer{32u};
constexpr int8_t kSwingParts{12};

void DrawHead(Frame& frame) {
  for (uint8_t up{0u}; up < kHeadLayers; up++) {
    bool const is_end{(up == 0u) || (up == (kHeadLayers - 1u))};
    // Cannot fail: the layer lies within the cube.
    utl::Discard(DrawCircle(
        frame, Plane{Axis::kZ, static_cast<uint8_t>(kHeadBottom + up)},
        is_end ? kNarrow : kWide, CircleStyle::kFilled));
  }
  for (uint8_t const x : {kLeftEye, kRightEye}) {
    frame.ClearVoxel(x, kEyeRow, kEyeLayer);
    frame.ClearVoxel(x, kEyeRow + 1u, kEyeLayer);
  }
}

void DrawArm(Frame& frame, uint8_t arm, uint8_t wave) {
  for (uint8_t down{0u}; down < kArmLength; down++) {
    auto const phase{static_cast<uint8_t>((wave + (arm * kAheadPerArm)) -
                                          (down * kBehindPerLayer))};
    auto const diameter{static_cast<uint8_t>(internal::Swung(
        static_cast<uint8_t>(kFirstDiameter + down), kReach, Sine(phase)))};
    auto const angle{static_cast<uint8_t>((arm * kAnglePerArm) +
                                          (Cosine(phase) / kSwingParts))};
    frame.SetVoxel(ToCoordinateOnACircle(Cosine(angle), diameter),
                   ToCoordinateOnACircle(Sine(angle), diameter),
                   static_cast<uint8_t>((kHeadBottom - 1u) - down));
  }
}

}  // namespace

Octopus::Octopus(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void Octopus::Step() {
  angle_ = static_cast<uint8_t>(angle_ + Settings::kAnglePerStep);
}

void Octopus::Draw(Frame& frame) const {
  frame.ClearVoxels();
  DrawHead(frame);
  for (uint8_t arm{0u}; arm < kArms; arm++) {
    DrawArm(frame, arm, angle_);
  }
}

}  // namespace ledcube

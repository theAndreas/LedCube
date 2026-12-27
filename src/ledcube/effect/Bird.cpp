// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Bird.h"

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/graphics/draw.h"
#include "ledcube/math/sine.h"

namespace ledcube {
namespace {

using Settings = internal::BirdSettings;

// The layer its wings and its body swing about, and how far each swings.
constexpr uint8_t kMiddleLayer{4u};
constexpr uint8_t kWingReach{3u};
constexpr uint8_t kBodyReach{1u};

/*
 * A point of the bird as it lies in its plane, in halves of a voxel: `aside`
 * outward from the axis it circles about, and `along` ahead of the line
 * outward.
 */
struct Part {
  int8_t aside;
  int8_t along;
};

constexpr Part kHead{2, 3};
constexpr Part kTail{2, -4};
constexpr Part kInnerTip{-3, -1};
constexpr Part kOuterTip{7, -1};
// Its wings are two voxels deep: a line from the front of the body and one from
// the back.
constexpr Part kShoulder{2, 1};
constexpr Part kHip{2, -1};
constexpr Part kInnerEnd{-3, -2};
constexpr Part kOuterEnd{7, -2};

/*
 * A coordinate of a part: `outward` and `sideward` the values of Sine() and
 * Cosine() that turn it. No part lies further than 7.3 halves of a voxel from
 * the axis, as 7 and 2 do, so that the sum is some 90 to 1945: within the cube,
 * and within an int of 16 bits (T-19).
 */
uint8_t Turned(Part part, int8_t outward, int8_t sideward) {
  auto const from_the_axis{(part.aside * outward) + (part.along * sideward)};
  auto const from_the_edge{internal::kMiddleInWaveParts + from_the_axis +
                           internal::kWavePeak};
  return static_cast<uint8_t>(from_the_edge / internal::kWaveRange);
}

// Where a part is: the angle of the bird on its circle, in 256ths of a turn,
// and the layer.
struct Place {
  uint8_t angle;
  uint8_t z;
};

Voxel VoxelOf(Part part, Place place) {
  int8_t const cosine{Cosine(place.angle)};
  int8_t const sine{Sine(place.angle)};
  auto const minus_sine{static_cast<int8_t>(-sine)};
  return Voxel{Turned(part, cosine, minus_sine), Turned(part, sine, cosine),
               place.z};
}

uint8_t LayerAt(uint8_t reach, int8_t wave) {
  return static_cast<uint8_t>(internal::Swung(kMiddleLayer, reach, wave));
}

}  // namespace

Bird::Bird(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void Bird::Step() { step_++; }

void Bird::Draw(Frame& frame) const {
  auto const angle{static_cast<uint8_t>(step_ * Settings::kAnglePerStep)};
  auto const beat{static_cast<uint8_t>(step_ * Settings::kBeatPerStep)};
  auto const against{static_cast<uint8_t>(beat + kHalfTurn)};
  uint8_t const tips{LayerAt(kWingReach, Sine(beat))};
  uint8_t const body{LayerAt(kBodyReach, Sine(against))};
  Voxel const shoulder{VoxelOf(kShoulder, {angle, body})};
  Voxel const hip{VoxelOf(kHip, {angle, body})};

  frame.ClearVoxels();
  // Cannot fail, as the lines after it: both ends lie within the cube.
  DrawLine(frame, VoxelOf(kHead, {angle, body}), VoxelOf(kTail, {angle, body}));
  DrawLine(frame, shoulder, VoxelOf(kInnerTip, {angle, tips}));
  DrawLine(frame, shoulder, VoxelOf(kOuterTip, {angle, tips}));
  DrawLine(frame, hip, VoxelOf(kInnerEnd, {angle, tips}));
  DrawLine(frame, hip, VoxelOf(kOuterEnd, {angle, tips}));
}

}  // namespace ledcube

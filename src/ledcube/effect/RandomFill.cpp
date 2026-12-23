// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/RandomFill.h"

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/random.h"
#include "ledcube/graphics/VoxelOrder.h"

namespace ledcube {
namespace {

using Settings = internal::RandomFillSettings;

constexpr uint16_t kVoxels{512u};
// The states of the LFSR an order starts at, 1 to 511.
constexpr uint32_t kStarts{kVoxels - 1u};

uint16_t StartOfChance() {
  return static_cast<uint16_t>(1u + internal::EffectRandom().Below(kStarts));
}

// Writes `lit` to the first `count` voxels of `order`.
void WriteFirst(Frame& frame, internal::VoxelOrder order, uint16_t count,
                bool lit) {
  for (uint_fast16_t i{0u}; i < count; i++) {
    Voxel const voxel{order.Next()};
    frame.WriteVoxel(voxel.x, voxel.y, voxel.z, lit);
  }
}

}  // namespace

RandomFill::RandomFill(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void RandomFill::Step() {
  // At the first step, not in the constructor, so that a Playlist that holds
  // it is made when compiling (M-5).
  if (fill_start_ == 0u) {
    fill_start_ = StartOfChance();
    darken_start_ = StartOfChance();
  }
  switch (phase_) {  // GCOVR_EXCL_BR_LINE: phase_ holds a named phase
    case Phase::kFilling:
      StepFilling();
      break;
    case Phase::kDarkening:
      StepDarkening();
      break;
    case Phase::kDone:
      break;  // Stays dark
  }
}

void RandomFill::Draw(Frame& frame) const {
  if (phase_ == Phase::kFilling) {
    frame.ClearVoxels();
    WriteFirst(frame, internal::VoxelOrder{fill_start_}, done_so_far_, true);
  } else if (phase_ == Phase::kDone) {
    frame.ClearVoxels();
  } else {
    frame.SetVoxels();
    WriteFirst(frame, internal::VoxelOrder{darken_start_}, done_so_far_, false);
  }
}

void RandomFill::StepFilling() {
  if (CountsAll()) {
    phase_ = Phase::kDarkening;
    done_so_far_ = 0u;
  }
}

void RandomFill::StepDarkening() {
  if (CountsAll()) {
    phase_ = Phase::kDone;
  }
}

// Counts 8 voxels more; returns whether that makes all of them.
bool RandomFill::CountsAll() {
  done_so_far_ += Settings::kPerStep;
  return done_so_far_ == kVoxels;
}

}  // namespace ledcube

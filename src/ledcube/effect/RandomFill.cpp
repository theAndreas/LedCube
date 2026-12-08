// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/RandomFill.h"

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/random.h"
#include "ledcube/graphics/VoxelOrder.h"

namespace ledcube {
namespace {

constexpr uint16_t kVoxels{512u};
constexpr uint16_t kPerStep{8u};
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
    frame.WriteVoxelFast(voxel.x, voxel.y, voxel.z, lit);
  }
}

}  // namespace

RandomFill::RandomFill()
    : fill_start_{StartOfChance()}, darken_start_{StartOfChance()} {}

void RandomFill::Step() {
  switch (phase_) {  // GCOVR_EXCL_BR_LINE: phase_ holds a named phase
    case Phase::kFilling:
      StepFilling();
      break;
    case Phase::kDarkening:
      StepDarkening();
      break;
    case Phase::kDone:
      break;  // stays dark
  }
}

void RandomFill::Draw(Frame& frame) const {
  if (phase_ == Phase::kFilling) {
    frame.ClearVoxels();
    WriteFirst(frame, internal::VoxelOrder{fill_start_}, done_so_far_, true);
  } else {
    frame.SetVoxels();
    WriteFirst(frame, internal::VoxelOrder{darken_start_}, done_so_far_, false);
  }
}

void RandomFill::StepFilling() {
  done_so_far_ += kPerStep;
  if (done_so_far_ == kVoxels) {
    phase_ = Phase::kDarkening;
    done_so_far_ = 0u;
  }
}

void RandomFill::StepDarkening() {
  done_so_far_ += kPerStep;
  if (done_so_far_ == kVoxels) {
    phase_ = Phase::kDone;
  }
}

}  // namespace ledcube

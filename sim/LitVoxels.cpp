// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "sim/LitVoxels.h"

#include <stddef.h>
#include <stdint.h>
#include <utl/bit.h>

#include "ledcube/Frame.h"
#include "ledcube/hardware/ShiftRegisterChain.h"
#include "sim/Hc595Chain.h"

namespace ledcube::sim {

namespace {

// Where the bytes of a latch lie: the byte of the layers first, the rows after
// it.
constexpr size_t kLayersByte{0u};
constexpr size_t kFirstRowByte{1u};

}  // namespace

void LitVoxels::Latch(Bytes const& outputs) {
  if (outputs.size() != kShiftRegisters) {
    return;
  }
  held_ = outputs;
  Light(outputs);
}

Frame LitVoxels::Look() {
  Light(held_);
  Frame const seen{lit_};
  lit_.ClearVoxels();
  return seen;
}

// Lights the layers `outputs` names with their rows.
void LitVoxels::Light(Bytes const& outputs) {
  uint8_t const layers{outputs[kLayersByte]};
  for (uint8_t z{0u}; z < kLedsPerSide; z++) {
    if (!utl::Bit<uint8_t>::ReadBit(layers, z)) {
      continue;
    }
    for (uint8_t y{0u}; y < kLedsPerSide; y++) {
      lit_.SetVoxelsXFast(y, z, outputs[kFirstRowByte + y]);
    }
  }
}

}  // namespace ledcube::sim

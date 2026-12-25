// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// The one layer the tests of the timers that show a picture by BAM look at.

#ifndef LEDCUBE_TEST_SUPPORT_LAYER_PLANES_H_
#define LEDCUBE_TEST_SUPPORT_LAYER_PLANES_H_

#include <gtest/gtest.h>
#include <stdint.h>

#include <vector>

#include "ledcube/hardware/ShiftRegisterChain.h"
#include "ledcube/picture/Pen.h"
#include "ledcube/picture/Picture.h"
#include "sim/Hc595Chain.h"

namespace ledcube {

// Shows layer kLayer of a picture through the chain, which it begins; a
// fixture of a timer derives from it and resets what its tests changed.
class LayerPlanes : public ::testing::Test {
 protected:
  using Chain = internal::ShiftRegisterChain<11, 13, 10>;

  // The layer the tests show, and its byte in the chain.
  static constexpr uint8_t kLayer{2u};
  static constexpr uint8_t kLayerByte{0x04u};

  void SetUp() override { Chain::Begin(); }

  // What the chain latches of layer kLayer with `row` at y 0 and the rest
  // dark.
  static sim::Bytes LayerWithRow0(uint8_t row) {
    sim::Bytes bytes(kShiftRegisters, 0u);
    bytes[0] = kLayerByte;
    bytes[1] = row;
    return bytes;
  }

  // A picture whose row at y 0 of layer kLayer holds `levels`, from x 0 on,
  // and the rest dark.
  static Picture RowAt(std::vector<uint8_t> const& levels) {
    Picture picture{};
    uint8_t x{0u};
    for (uint8_t const level : levels) {
      picture.SetVoxel(x, 0u, kLayer, Pen{level});
      x++;
    }
    return picture;
  }
};

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_LAYER_PLANES_H_

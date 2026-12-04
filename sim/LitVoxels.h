// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the cube lit, as an eye sees it: from the bytes the chain of 74HC595
// latched, layer by layer.

#ifndef LEDCUBE_SIM_LITVOXELS_H_
#define LEDCUBE_SIM_LITVOXELS_H_

#include "ledcube/Frame.h"
#include "ledcube/hardware/ShiftRegisterChain.h"
#include "sim/Hc595Chain.h"

namespace ledcube::sim {

// The cube shows one layer at a time, each for an eighth of a refresh, and the
// eye blends them into one image. A layer looks as its last latch lit it, and
// dark unless a latch lit it since the last look or the chain still holds it:
// so a cube that stops and darkens the chain looks dark from the look after
// the one that saw it stop, one whose refresh hangs shows the layer it holds,
// and a latch that darkens the chain between two layers, as the library's
// against ghosting, changes nothing.
class LitVoxels {
 public:
  // Takes a latch of the chain: the byte of the layers, bit z for the layer z,
  // then the rows y = 0 to 7, bit x for the voxel at x, as the library shifts
  // them out. A latch of another length than the chain's 9 bytes lights
  // nothing and leaves what the chain holds. This is not what the board
  // shows: there the chain latches the last 72 bits shifted in, while
  // Hc595Chain hands over the bytes since the latch before, the last one
  // filled from its low bit, so that 65 to 71 bits come as 9 bytes and light
  // a layer. The library shifts 72 bits for every latch.
  void Latch(Bytes const& outputs);

  // Returns what was lit since the last look and what the chain holds now,
  // and starts over.
  Frame Look();

 private:
  void Light(Bytes const& outputs);

  Frame lit_{};
  // What the chain holds: its last latch of the chain's length, dark before
  // the first. Parentheses for the count, which braces would take as a byte.
  Bytes held_{Bytes(kShiftRegisters, 0u)};
};

}  // namespace ledcube::sim

#endif  // LEDCUBE_SIM_LITVOXELS_H_

// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/KnightsTour.h"

#include <Utl.h>
#include <avr/pgmspace.h>
#include <stdint.h>
#include <utl/array.h>
#include <utl/flash_span.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/progress.h"

namespace ledcube {
namespace {

using Settings = internal::KnightsTourSettings;

using internal::Movement;
using internal::OnTheWay;
using internal::StepsInto;
using internal::Way;

constexpr Movement kLeap{Settings::kRestSteps, Settings::kLeapSteps};
constexpr uint8_t kSteps{kLeap.start + kLeap.steps};

// The fields in the order of the tour, x in the lower digit and y in the upper:
// a knight's move from each to the next, and from the last to the first.
constexpr uint8_t kFields{kLedsPerSide * kLedsPerSide};
constexpr uint8_t kLeaps{2u * kFields};
constexpr uint8_t kDigit{16u};
constexpr utl::array<uint8_t, kFields> kTour PROGMEM{
    {0x00u, 0x12u, 0x04u, 0x16u, 0x37u, 0x56u, 0x77u, 0x65u, 0x57u, 0x76u,
     0x64u, 0x72u, 0x60u, 0x41u, 0x20u, 0x01u, 0x13u, 0x05u, 0x17u, 0x25u,
     0x06u, 0x27u, 0x46u, 0x67u, 0x75u, 0x63u, 0x71u, 0x50u, 0x62u, 0x70u,
     0x51u, 0x30u, 0x11u, 0x03u, 0x24u, 0x36u, 0x44u, 0x32u, 0x40u, 0x61u,
     0x73u, 0x52u, 0x31u, 0x10u, 0x22u, 0x43u, 0x55u, 0x74u, 0x53u, 0x34u,
     0x15u, 0x07u, 0x26u, 0x45u, 0x66u, 0x47u, 0x35u, 0x14u, 0x02u, 0x23u,
     0x42u, 0x54u, 0x33u, 0x21u}};

// The knight is a column of this height, above the board by a layer, and a
// layer more where it leaps.
constexpr uint8_t kHeight{3u};

// The field `i` of the tour, 0 to 63.
Voxel FieldOf(uint8_t i) {
  uint8_t const field{utl::flash_span<uint8_t>{kTour}[i]};
  return Voxel{static_cast<uint8_t>(field % kDigit),
               static_cast<uint8_t>(field / kDigit), 0u};
}

// Whether field `i` of the tour is lit at `leap`: from the first tour's visit
// up to the second's.
constexpr bool IsLit(uint8_t i, uint8_t leap) {
  return (i <= leap) && ((i + kFields) > leap);
}

}  // namespace

KnightsTour::KnightsTour(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void KnightsTour::Step() {
  step_++;
  if (step_ == kSteps) {
    step_ = 0u;
    leap_ = static_cast<uint8_t>((leap_ + 1u) % kLeaps);
  }
}

void KnightsTour::Draw(Frame& frame) const {
  frame.ClearVoxels();
  for (uint8_t i{0u}; i < kFields; i++) {
    if (IsLit(i, leap_)) {
      Voxel const field{FieldOf(i)};
      frame.SetVoxel(field.x, field.y, 0u);
    }
  }
  Voxel const from{FieldOf(leap_ % kFields)};
  Voxel const to{FieldOf(static_cast<uint8_t>((leap_ + 1u) % kFields))};
  uint8_t const x{OnTheWay(Way{from.x, to.x}, step_, kLeap)};
  uint8_t const y{OnTheWay(Way{from.y, to.y}, step_, kLeap)};
  uint8_t const lowest{(StepsInto(step_, kLeap) > 0u) ? uint8_t{2u}
                                                      : uint8_t{1u}};
  for (uint8_t up{0u}; up < kHeight; up++) {
    frame.SetVoxel(x, y, static_cast<uint8_t>(lowest + up));
  }
}

}  // namespace ledcube

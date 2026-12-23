// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/PulsingSphere.h"

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/graphics/draw.h"

namespace ledcube {
namespace {

using Settings = internal::PulsingSphereSettings;

}  // namespace

PulsingSphere::PulsingSphere(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void PulsingSphere::Step() {
  if (!done_) {
    done_ = bounce_.Step();
  }
}

void PulsingSphere::Draw(Frame& frame) const {
  frame.ClearVoxels();
  auto const radius{
      static_cast<uint8_t>(Settings::kLeastRadius + bounce_.position())};
  // Cannot fail: the style is named.
  DrawSphere(frame, radius, SphereStyle::kShell);
}

}  // namespace ledcube

// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// The timer of a cube on the host that dims, as the firmware's OeTimer does.

#ifndef LEDCUBE_SIM_DIMMINGTIMER_H_
#define LEDCUBE_SIM_DIMMINGTIMER_H_

#include <Utl.h>
#include <stdint.h>
#include <utl/status.h>

#include "ledcube/Frame.h"
#include "ledcube/hardware/brightness.h"
#include "ledcube/hardware/layer_callbacks.h"

namespace ledcube::sim {

/*
 * A timer for a LedCube on the host that takes the 256 levels of OeTimer, so
 * that the firmware's messages set the brightness as on the board. It has no
 * clock of its own, as a Simulation calls Update(), and it shows each layer at
 * once at every level: the model of the chain sees no OE and no time within a
 * layer, so the brightness is not in what a look sees but in Brightness(), by
 * which a simulator draws it. A trait, as LedCube takes its timer (C-18).
 */
class DimmingTimer {
 public:
  static constexpr bool kDims{true};
  static constexpr uint8_t kMaxBrightness{kMaxFineBrightness};
  using Image = Frame;

  static void Begin(internal::LayerCallbacks /*callbacks*/) {}
  static utl::Status Start() { return utl::Status::Ok(); }
  static void Stop() {}

  // Kept for Brightness(), which LedCube::Update() reads: at 0 it shows no
  // layer.
  static void SetBrightness(uint8_t level) { Level() = level; }

  template <typename Chain>
  static void Show(uint8_t /*level*/) {
    Chain::Show();
  }

  static bool LayerWaiting() { return false; }
  static void SetLayerWaiting(bool /*waiting*/) {}

  // The level SetBrightness() set last, the full before, as OeTimer's.
  static uint8_t Brightness() { return Level(); }

 private:
  static uint8_t& Level() {
    static uint8_t level{kMaxBrightness};
    return level;
  }
};

}  // namespace ledcube::sim

#endif  // LEDCUBE_SIM_DIMMINGTIMER_H_

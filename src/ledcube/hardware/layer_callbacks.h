// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief What the interrupts of a LedCube's timer call.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_HARDWARE_LAYER_CALLBACKS_H_
#define LEDCUBE_SRC_LEDCUBE_HARDWARE_LAYER_CALLBACKS_H_

namespace ledcube {
namespace internal {

/*
 * What the interrupts of a LedCube's timer call. Apart from the timers, so that
 * a cube without one, whose sketch calls Update(), takes nothing of
 * AtmegaTimer, which has no timer on most AVRs.
 */
struct LayerCallbacks {
  // At the top of each count: LedCube::Update().
  void (*update)();
  // At the count of compare match B: LedCube::Light().
  void (*light)();
};

}  // namespace internal
}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_HARDWARE_LAYER_CALLBACKS_H_

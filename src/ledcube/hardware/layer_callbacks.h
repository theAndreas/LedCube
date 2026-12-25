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

/*! \brief The function the interrupt of a timer calls. */
using Callback = void (*)();

/*
 * What the interrupts of a LedCube's timer call. Apart from the timers, so that
 * a cube without one, whose sketch calls Update(), takes nothing of
 * AtmegaTimer, which has no timer on most AVRs, nor of the STM32's
 * HardwareTimer.
 */
struct LayerCallbacks {
  // At the top of each count: LedCube::Update().
  Callback update;
  // At the compare match, B on an AVR and 1 on an STM32: LedCube::Light().
  Callback light;
};

}  // namespace internal
}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_HARDWARE_LAYER_CALLBACKS_H_

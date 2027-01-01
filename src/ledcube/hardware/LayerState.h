// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief LayerState, what the timers of a LedCube tell of the layer and the
 *        brightness alike on every controller.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_HARDWARE_LAYERSTATE_H_
#define LEDCUBE_SRC_LEDCUBE_HARDWARE_LAYERSTATE_H_

#include <stdint.h>

#include "ledcube/hardware/layer_state.h"

namespace ledcube {
namespace internal {

/*!
 * \brief The base of the timers that dim, Timer, BamTimer, OeTimer and
 *        OeBamTimer: whether a layer waits for its interrupt, and the
 *        brightness.
 *
 * A class of static functions, as a LedCube reads them from the timer it is
 * given as a template argument (C-18).
 *
 * \tparam MaxBrightness The full brightness of the timer, its kMaxBrightness.
 */
template <uint8_t MaxBrightness>
class LayerState {
 public:
  /*!
   * \brief Returns whether a layer, or one of its planes, waits in the shift
   *        registers for the interrupt of the compare match to light it.
   */
  static bool LayerWaiting() { return LayerWaitingFlag(); }

  /*!
   * \brief Sets whether a layer waits for the interrupt of the compare match.
   *
   * \param[in] waiting True once a layer, or its first plane, is shifted in for
   *                    the interrupt, false once it has nothing left to light.
   */
  static void SetLayerWaiting(bool waiting) { LayerWaitingFlag() = waiting; }

  /*!
   * \brief Returns the brightness SetBrightness() set last, the full before.
   *
   * Read by LedCube::Update(), in the interrupt: a byte.
   */
  static uint8_t Brightness() {
    return static_cast<uint8_t>(MaxBrightness - LevelsBelowFull());
  }
};

}  // namespace internal
}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_HARDWARE_LAYERSTATE_H_

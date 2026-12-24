// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief What the timers of a LedCube have alike on every controller: the
 *        layers a second, and the state of the brightness.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_HARDWARE_LAYER_STATE_H_
#define LEDCUBE_SRC_LEDCUBE_HARDWARE_LAYER_STATE_H_

#include <stdint.h>

namespace ledcube {
namespace internal {

constexpr uint16_t kLayersPerSecond{800u};
// ToLitFraction() is in 65536ths.
constexpr uint32_t kFractionsPerLayer{65536uL};

/*
 * The levels the brightness lies below the full: 0 for the full, so that it
 * starts as the full in .bss, with no value to copy from flash. A static of a
 * function in the header, not a variable defined in a .cpp, which every sketch
 * would link, a byte of RAM, whether it dims or not; this one only a sketch
 * that dims takes. Initialized when compiling, so with no guard.
 */
inline uint8_t volatile& LevelsBelowFull() {
  static uint8_t volatile levels{0u};
  return levels;
}

/*
 * Whether a layer waits in the shift registers for the second interrupt of
 * its timer. Read and written by the two interrupts only, which do not
 * interrupt each other. A static as that of LevelsBelowFull().
 */
inline bool volatile& LayerWaitingFlag() {
  static bool volatile waiting{false};
  return waiting;
}

}  // namespace internal
}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_HARDWARE_LAYER_STATE_H_

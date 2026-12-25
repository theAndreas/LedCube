// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief The cycles that BamTimer makes its slices for on an STM32.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_PLATFORM_STM32_STM32BAMCYCLES_H_
#define LEDCUBE_SRC_LEDCUBE_PLATFORM_STM32_STM32BAMCYCLES_H_

#include <stdint.h>

// For LEDCUBE_USE_SPI.
#include "ledcube/config.h"  // IWYU pragma: keep

namespace ledcube {
namespace internal {

/*
 * The cycles of the CPU the interrupts of BAM take at most by the SPI, without
 * their entry and return. Not measured, as no board was at hand (roadmap.md
 * U-7): estimated for an STM32F411CE from its instructions and the 64 cycles
 * of a byte on the wire at 12 MHz, some 1900, 1800, 1500 and, as the core's
 * memcpy() copies a byte at a time, 2000, and half as much again or more on
 * top. On a chip much faster than its 96 MHz the wire takes more cycles than
 * these.
 */
struct Stm32BamCycles {
  /*
   * Bit-banged, the 144 calls of digitalWrite() that shift the zeros take some
   * 7600 cycles; the slice of plane 0 that has to hold them lasts at most 8000
   * of the 120000 of a layer, less what Update() takes before it.
   */
  static constexpr bool kFitALayer{LEDCUBE_USE_SPI == 1};
  // Of LedCube::Update(), up to the end of the shift of the first plane.
  static constexpr uint16_t kUpdate{3000u};
  // Of a LedCube::Light() that shows a plane and shifts the next.
  static constexpr uint16_t kPlane{3000u};
  // Of the LedCube::Light() that shows the last plane and shifts the zeros.
  static constexpr uint16_t kZeros{2400u};
  // Of the copy of a picture.
  static constexpr uint16_t kCopy{3000u};
  /*
   * Besides each interrupt's own cycles: its entry and return through the
   * core's HAL, some 200, and those by which the interrupts of millis() and of
   * Serial, of a higher priority, may hold it back.
   */
  static constexpr uint32_t kHeldBack{600u};
};

}  // namespace internal
}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_PLATFORM_STM32_STM32BAMCYCLES_H_

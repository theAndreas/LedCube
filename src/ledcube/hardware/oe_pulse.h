// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief PulseAtOe(), which lights a layer for a short time by OE, as the
 *        timers with OE do.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_HARDWARE_OE_PULSE_H_
#define LEDCUBE_SRC_LEDCUBE_HARDWARE_OE_PULSE_H_

#include <Arduino.h>

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * Lights what Chain holds shifted in for as long as `wait` takes, from a dark
 * layer, by OutputEnable at OE; dark again after it.
 *
 * The layer is latched with the outputs off, so that the columns are on, and
 * the zeros for the end of the pulse shifted in, before it starts. A latch of
 * the zeros ends it, not OE: at high, OE lets go of the gates of the layers,
 * which their resistors of 10 kOhm took some 10 us to empty, measured on the
 * cube by its current (roadmap.md D-10); with OE still low the 74HC595 pulls
 * them down. The columns go dark with them, whose drivers took 63 mA with OE
 * high alone. For the same reason a pulse starts only from a dark layer: one
 * lit before would stay lit while OE is high.
 *
 * It waits in an interrupt, against H-1 and H-5, some tens of microseconds at
 * most: a pulse as short as that of the darkest level is over before another
 * interrupt could end it, and one the interrupts of the core hold back would
 * flicker.
 */
template <typename Chain, typename OutputEnable, typename Wait>
void PulseAtOe(Wait const& wait) {
  OutputEnable::Write(HIGH);
  Chain::Show();
  OutputEnable::Write(LOW);
  wait();
  Chain::Darken();
}

}  // namespace internal
/*! \endcond */

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_HARDWARE_OE_PULSE_H_

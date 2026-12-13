// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Timer1 of an ATmega328P as the clock of LedCube::Update(), with a pin
 *        at OE of the layers' 74HC595 for a finer brightness.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_HARDWARE_ATMEGA328PTIMER1OE_H_
#define LEDCUBE_SRC_LEDCUBE_HARDWARE_ATMEGA328PTIMER1OE_H_

#include <Arduino.h>
#include <avr/io.h>
#include <stdint.h>
#include <util/atomic.h>
#include <util/delay_basic.h>

#include "ledcube/hardware/OutputPin.h"
#include "ledcube/hardware/brightness.h"
#include "ledcube/hardware/layer_clock.h"

namespace ledcube {

/*!
 * \brief Timer1 of an ATmega328P as the clock of LedCube::Update(), with a pin
 *        at OE of the layers' 74HC595 for a finer brightness.
 *
 * For a cube whose 74HC595 of the layers has its OE (pin 13) at a pin of the
 * board, with a pull-up, as the adapter of docs/oe-rework.md brings it out.
 * Used as Atmega328pTimer1, with both its interrupts:
 *
 * \code{.cpp}
 * using Timer = ledcube::Atmega328pTimer1Oe<9>;  // OE at D9
 * ledcube::LedCube<11, 13, 10, Timer> cube;
 *
 * ISR(TIMER1_COMPA_vect) { cube.Update(); }
 * ISR(TIMER1_COMPB_vect) { cube.Light(); }
 *
 * void setup() {
 *   cube.Begin();
 *   ledcube::Discard(cube.Start());  // cannot fail after Begin()
 *   Timer::Begin();
 *   ledcube::Discard(cube.SetBrightness(1));  // cannot fail: 1 is a level
 * }
 * \endcode
 *
 * It takes 256 levels rather than 16, every 17th as bright as one of
 * Atmega328pTimer1. Up to level 58 Update() lights a layer by a pulse at OE,
 * from 0.7 us at level 1 to 48 us, on the Uno, and waits for its end; above,
 * Light() lights it late, as with Atmega328pTimer1. From the pull-up the cube
 * is dark from power-on until Begin(), but for OE at D10 with LEDCUBE_USE_SPI:
 * the SPI makes that pin, SS, an output at low in LedCube::Begin(), and the
 * cube shows what its 74HC595 held until they are cleared, a few microseconds.
 * `digitalWrite(10, HIGH)` before LedCube::Begin() keeps it dark.
 *
 * Timer1 is then taken: the Servo library, and `analogWrite()` on pins 9 and
 * 10, which use it as well, no longer work.
 *
 * \tparam OutputEnablePin The pin at OE, any but those of the chain, and with
 *                         LEDCUBE_USE_SPI any but MISO.
 */
template <uint8_t OutputEnablePin>
class Atmega328pTimer1Oe {
 public:
  /*! \brief It dims, so that a LedCube can through it. */
  static constexpr bool kDims{true};
  /*! \brief The full brightness, the greatest level it takes. */
  static constexpr uint8_t kMaxBrightness{kMaxFineBrightness};

  /*!
   * \brief Turns the outputs of the layers on, at OE, and starts the timer, its
   *        interrupt of compare match A 800 times a second.
   *
   * Called once, in `setup()`, after LedCube::Begin() has cleared the chain,
   * which shows what it held at power-on otherwise.
   */
  static void Begin() {
    OutputEnable::Begin();
    OutputEnable::Write(LOW);
    internal::BeginLayerClock();
  }

  /*!
   * \brief Lights each layer from the next Update() on for the time of `level`.
   *
   * By a pulse at OE up to level 58, by the interrupt of compare match B above;
   * at the full level and at 0 by neither, as Update() shows the layer at once,
   * or shows none. The layer lit meanwhile keeps the level before, so that a
   * sketch can fade the cube level by level with no layer left dark; only at 0
   * a layer that still waits for LedCube::Light() stays dark.
   * LedCube::SetBrightness() calls it.
   *
   * \param[in] level The brightness, 0 to kMaxBrightness.
   */
  static void SetBrightness(uint8_t level) {
    // Computed first: an Update() in between still finds the level before, and
    // then all of the new one at once.
    uint16_t const lit_fraction{internal::ToFineLitFraction(level)};
    uint8_t const pulse_loops{ToPulseLoops(lit_fraction)};
    uint16_t const light_at{internal::ToLightAt(lit_fraction)};
    ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {
      internal::LevelsBelowFull() =
          static_cast<uint8_t>(kMaxBrightness - level);
      PulseLoops() = pulse_loops;
      LightAt() = light_at;
      if (level == 0u) {
        // Update() does not call Show() at 0, which turns it off otherwise.
        internal::StopLightingLayersLate();
      }
    }
  }

  /*!
   * \brief Shows the layer LedCube::Update() shifted out: by a pulse at a dark
   *        level, at once at the full one, else it leaves the layer waiting for
   *        LedCube::Light().
   *
   * \tparam Chain The chain of 74HC595 that holds the layer.
   * \param[in] level The brightness, as Brightness() returned it; not 0.
   * \pre Called from an interrupt, as Update() is: another one would lengthen
   *      the pulse.
   */
  template <typename Chain>
  static void Show(uint8_t level) {
    static_assert(!Chain::TakesPin(OutputEnablePin),
                  "Atmega328pTimer1Oe: OE takes a pin of its own, neither one "
                  "of the chain's nor MISO with LEDCUBE_USE_SPI");
    uint8_t const loops{PulseLoops()};
    if (loops != 0u) {
      internal::StopLightingLayersLate();
      Pulse<Chain>(loops);
    } else if (level == kMaxBrightness) {
      internal::StopLightingLayersLate();
      Chain::Show();
    } else {
      ShowLate<Chain>();
    }
  }

  /*! \copydoc Atmega328pTimer1::LayerWaiting() */
  static bool LayerWaiting() { return internal::LayerWaitingFlag(); }

  /*!
   * \brief Sets whether a layer waits for the interrupt of compare match B.
   *
   * \param[in] waiting True once a layer is shifted for it, false once lit.
   */
  static void SetLayerWaiting(bool waiting) {
    internal::LayerWaitingFlag() = waiting;
  }

  /*!
   * \brief Returns the brightness SetBrightness() set last, the full before.
   *
   * Read by LedCube::Update(), in the interrupt: a byte.
   */
  static uint8_t Brightness() {
    return static_cast<uint8_t>(kMaxBrightness - internal::LevelsBelowFull());
  }

 private:
  using OutputEnable = internal::OutputPin<OutputEnablePin>;

  // A loop of _delay_loop_1(), which counts them in a byte.
  static constexpr uint8_t kCyclesPerLoop{3u};
  static constexpr uint32_t kMaxLoops{0xFFu};
  static constexpr uint32_t kCyclesPerLayer{F_CPU / internal::kLayersPerSecond};
  static constexpr uint32_t kLeastClock{8000000uL};
  static_assert(F_CPU >= kLeastClock,
                "Atmega328pTimer1Oe: below 8 MHz, level 1 takes less than a "
                "loop of _delay_loop_1()");

  // The time of a pulse in loops of _delay_loop_1(); 0 where the level takes
  // none.
  static uint8_t volatile& PulseLoops() {
    static uint8_t volatile loops{0u};
    return loops;
  }

  // The count of Timer1 at which Light() lights a layer, above the levels of a
  // pulse.
  static uint16_t volatile& LightAt() {
    static uint16_t volatile light_at{0u};
    return light_at;
  }

  // A pulse as far as a byte of loops goes, 765 cycles; 0 beyond. Longer than
  // the least time Light() can light a layer, some 620 cycles when bit-banged,
  // so that no level falls between the two.
  static uint8_t ToPulseLoops(uint16_t lit_fraction) {
    uint_fast32_t const cycles{(lit_fraction * kCyclesPerLayer) /
                               internal::kFractionsPerLayer};
    uint_fast32_t const loops{cycles / kCyclesPerLoop};
    return (loops <= kMaxLoops) ? static_cast<uint8_t>(loops) : uint8_t{0u};
  }

  // Leaves the layer to Light(), by the interrupt of compare match B. At the
  // brightest levels its count is over once the layer is shifted: then at once.
  template <typename Chain>
  static void ShowLate() {
    uint16_t const light_at{LightAt()};
    internal::LightLayersLate(light_at);
    // A match from here on is flagged, and Light() follows on this interrupt.
    if (TCNT1 >= light_at) {
      Chain::Show();
    } else {
      SetLayerWaiting(true);
    }
  }

  /*
   * The layer is latched with the outputs off, so that the columns are on, and
   * the zeros for the end of the pulse shifted in, before it starts. A latch of
   * the zeros ends it, not OE: at high, OE lets go of the gates of the layers,
   * which the resistors of the adapter take some 10 us to empty, measured on
   * the cube by its current; with OE still low the 74HC595 pulls them down. The
   * columns go dark with them, whose drivers took 63 mA with OE high alone.
   *
   * It waits in an interrupt, against H-1 and H-5, 48 us at most: a pulse as
   * short as that of level 1 is over before another interrupt could end it,
   * and one the interrupts of the core hold back would flicker.
   */
  template <typename Chain>
  static void Pulse(uint8_t loops) {
    OutputEnable::Write(HIGH);
    Chain::Show();
    OutputEnable::Write(LOW);
    _delay_loop_1(loops);
    Chain::Darken();
  }
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_HARDWARE_ATMEGA328PTIMER1OE_H_

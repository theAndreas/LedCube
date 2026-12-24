// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief A timer of AtmegaTimer as the clock of LedCube::Update(), with a pin
 *        at OE of the layers' 74HC595 for a finer brightness.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_PLATFORM_AVR_OETIMER_H_
#define LEDCUBE_SRC_LEDCUBE_PLATFORM_AVR_OETIMER_H_

// Nothing on a board without an AVR; the tests on the host define no ARDUINO.
#if defined(__AVR__) || !defined(ARDUINO)

#include <Arduino.h>
#include <Utl.h>
#include <stdint.h>
#include <util/atomic.h>
#include <util/delay_basic.h>
#include <utl/status.h>

#include "ledcube/Frame.h"
#include "ledcube/hardware/OutputPin.h"
#include "ledcube/hardware/brightness.h"
#include "ledcube/hardware/layer_callbacks.h"
#include "ledcube/hardware/layer_state.h"
#include "ledcube/hardware/oe_pulse.h"
#include "ledcube/platform/avr/layer_clock.h"

namespace ledcube {

/*!
 * \brief A timer of AtmegaTimer, Timer1 on the Uno and the Nano, Timer1 or
 *        Timer3 to Timer5 on the Mega, as the clock of LedCube::Update(), with
 *        a pin at OE of the layers' 74HC595 for a finer brightness.
 *
 * For a cube whose 74HC595 of the layers has its OE (pin 13) at a pin of the
 * board, with a pull-up, as the 2x board drawn in KiCad brings it out.
 * Used as Timer:
 *
 * \code{.cpp}
 * ledcube::LedCube<11, 13, 10, ledcube::OeTimer<1, 9>> cube;  // OE at D9
 *
 * void setup() {
 *   cube.Begin();
 *   ledcube::Discard(cube.Start());  // cannot fail after Begin()
 *   ledcube::Discard(cube.SetBrightness(1));  // cannot fail: 1 is a level
 * }
 * \endcode
 *
 * Its levels are those of kMaxFineBrightness. Up to level 58 Update() lights a
 * layer by a pulse at OE, from 0.7 us at level 1 to 48 us, on the Uno, and
 * waits for its end; above, Light() lights it late, as with Timer.
 * From the pull-up the cube is dark from power-on until Begin(), but for OE at
 * SS, D10 on the Uno and D53 on the Mega, with LEDCUBE_USE_SPI: the SPI makes
 * that pin an output at low in LedCube::Begin(), and the cube shows what its
 * 74HC595 held until they are cleared, a few microseconds.
 * `digitalWrite(SS, HIGH)` before LedCube::Begin() keeps it dark.
 *
 * The timer is then the cube's, its interrupts AtmegaTimer's: `analogWrite()`
 * on its pins no longer works, 9 and 10 for Timer1 on the Uno, and on the Mega
 * 11 and 12 for Timer1, 5, 2 and 3 for Timer3, 6, 7 and 8 for Timer4, 46, 45
 * and 44 for Timer5, nor does the Servo library where it takes the timer:
 * Timer1 on the Uno, and on the Mega Timer5, then Timer1, Timer3 and Timer4,
 * twelve servos each.
 *
 * \tparam Number The number of the timer, 1, or 3 to 5 on the ATmega2560.
 * \tparam OutputEnablePin The pin at OE, any but those of the chain, and with
 *                         LEDCUBE_USE_SPI any but MISO.
 */
template <uint8_t Number, uint8_t OutputEnablePin>
class OeTimer {
 public:
  /*! \brief It dims, so that a LedCube can through it. */
  static constexpr bool kDims{true};
  /*! \brief The full brightness, the greatest level it takes. */
  static constexpr uint8_t kMaxBrightness{kMaxFineBrightness};
  /*! \copydoc Timer::Image */
  using Image = Frame;

  /*!
   * \brief Turns the outputs of the layers on, at OE, and sets the timer up,
   *        stopped, to call the callbacks of LedCube.
   *
   * LedCube::Begin() calls it, after it has cleared the chain, which shows
   * what it held at power-on otherwise. A timer that another cube began before
   * is the new cube's from then on.
   *
   * \param[in] callbacks What its interrupts call.
   */
  static void Begin(internal::LayerCallbacks callbacks) {
    OutputEnable::Begin();
    OutputEnable::Write(LOW);
    Clock::Begin(callbacks);
  }

  /*! \copydoc Timer::Start() */
  static utl::Status Start() { return Clock::Start(); }

  /*! \copydoc Timer::Stop() */
  static void Stop() { Clock::Stop(); }

  /*!
   * \brief Lights each layer from the next Update() on for the time of `level`.
   *
   * At the full level Update() shows the layer at once, at 0 none. The layer
   * lit meanwhile keeps the level before, so that a sketch can fade the cube
   * level by level with no layer left dark; only at 0 a layer that still waits
   * for LedCube::Light() stays dark. LedCube::SetBrightness() calls it.
   *
   * \param[in] level The brightness, 0 to kMaxBrightness.
   */
  static void SetBrightness(uint8_t level) {
    // Computed first: an Update() in between still finds the level before, and
    // then all of the new one at once.
    uint16_t const lit_fraction{internal::ToFineLitFraction(level)};
    uint8_t const pulse_loops{ToPulseLoops(lit_fraction)};
    uint16_t const light_at{Clock::ToLightAt(lit_fraction)};
    ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {
      internal::LevelsBelowFull() =
          static_cast<uint8_t>(kMaxBrightness - level);
      PulseLoops() = pulse_loops;
      LightAt() = light_at;
      if (level == 0u) {
        // Update() does not call Show() at 0, which turns it off otherwise.
        Clock::StopLightingLate();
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
                  "OeTimer: OE takes a pin of its own, neither one of the "
                  "chain's nor MISO with LEDCUBE_USE_SPI");
    uint8_t const loops{PulseLoops()};
    if (loops != 0u) {
      Clock::StopLightingLate();
      Pulse<Chain>(loops);
    } else if (level == kMaxBrightness) {
      Clock::StopLightingLate();
      Chain::Show();
    } else {
      ShowLate<Chain>();
    }
  }

  /*! \copydoc Timer::LayerWaiting() */
  static bool LayerWaiting() { return internal::LayerWaitingFlag(); }

  /*! \copydoc Timer::SetLayerWaiting() */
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
  using Clock = internal::LayerClock<Number>;
  using OutputEnable = internal::OutputPin<OutputEnablePin>;

  // A loop of _delay_loop_1(), which counts them in a byte.
  static constexpr uint8_t kCyclesPerLoop{3u};
  static constexpr uint32_t kMaxLoops{0xFFu};
  static constexpr uint32_t kCyclesPerLayer{F_CPU / internal::kLayersPerSecond};
  static constexpr uint32_t kLeastClock{8000000uL};
  static_assert(F_CPU >= kLeastClock,
                "OeTimer: below 8 MHz, level 1 takes less than a "
                "loop of _delay_loop_1()");

  // The time of a pulse in loops of _delay_loop_1(); 0 where the level takes
  // none.
  static uint8_t volatile& PulseLoops() {
    static uint8_t volatile loops{0u};
    return loops;
  }

  // The count of the timer at which Light() lights a layer, above the levels of
  // a pulse.
  static uint16_t volatile& LightAt() {
    static uint16_t volatile light_at{0u};
    return light_at;
  }

  /*
   * A pulse as far as a byte of loops goes, 765 cycles; 0 beyond. Longer than
   * the least time Light() can light a layer, some 620 cycles when bit-banged,
   * so that no level falls between the two.
   */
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
    Clock::LightLate(light_at);
    // A match from here on is flagged, and Light() follows on this interrupt.
    if (Clock::Count() >= light_at) {
      Chain::Show();
    } else {
      SetLayerWaiting(true);
    }
  }

  // A pulse of `loops` of _delay_loop_1().
  template <typename Chain>
  static void Pulse(uint8_t loops) {
    internal::PulseAtOe<Chain, OutputEnable>([loops] { _delay_loop_1(loops); });
  }
};

}  // namespace ledcube

#endif  // defined(__AVR__) || !defined(ARDUINO)

#endif  // LEDCUBE_SRC_LEDCUBE_PLATFORM_AVR_OETIMER_H_

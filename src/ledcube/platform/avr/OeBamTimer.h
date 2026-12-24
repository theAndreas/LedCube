// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief A timer of AtmegaTimer as the clock of LedCube::Update(), which shows
 *        a Picture at a level per voxel by bit angle modulation, with a pin at
 *        OE for every level of the brightness.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_PLATFORM_AVR_OEBAMTIMER_H_
#define LEDCUBE_SRC_LEDCUBE_PLATFORM_AVR_OEBAMTIMER_H_

// Nothing on a board without an AVR; the tests on the host define no ARDUINO.
#if defined(__AVR__) || !defined(ARDUINO)

#include <Arduino.h>
#include <Utl.h>
#include <stdint.h>
#include <util/atomic.h>
#include <util/delay_basic.h>
#include <utl/bit.h>
#include <utl/min_max.h>
#include <utl/status.h>

// For LEDCUBE_USE_SPI.
#include "ledcube/config.h"  // IWYU pragma: keep
#include "ledcube/hardware/OutputPin.h"
#include "ledcube/hardware/brightness.h"
#include "ledcube/hardware/layer_callbacks.h"
#include "ledcube/hardware/layer_state.h"
#include "ledcube/hardware/oe_pulse.h"
#include "ledcube/picture/Picture.h"
#include "ledcube/picture/level.h"
#include "ledcube/platform/avr/bam.h"
#include "ledcube/platform/avr/layer_clock.h"

namespace ledcube {

/*!
 * \brief A timer of AtmegaTimer, Timer1 on the Uno and the Nano, Timer1 or
 *        Timer3 to Timer5 on the Mega, as the clock of LedCube::Update(), which
 *        shows a Picture at a level per voxel by bit angle modulation (BAM),
 *        with a pin at OE for every level of the brightness.
 *
 * As BamTimer, for a cube whose 74HC595 of the layers has its OE at a pin of
 * the board, as the 2x board drawn in KiCad brings it out; used as BamTimer:
 *
 * \code{.cpp}
 * ledcube::LedCube<11, 13, 10, ledcube::OeBamTimer<1, 9>> cube;  // OE at D9
 *
 * void setup() {
 *   cube.Begin();
 *   ledcube::Discard(cube.Start());  // cannot fail after Begin()
 *   ledcube::Discard(cube.SetBrightness(1));  // cannot fail: 1 is a level
 * }
 * \endcode
 *
 * Its levels are those of kMaxFineBrightness, every one of them. A slice too
 * short to hold the interrupt that follows it is lit by a pulse at OE within
 * its own interrupt, from a dark layer and dark again after it, and those
 * slices come first in a layer; the longer ones follow as with BamTimer. At the
 * brightest levels every slice is long, and it shows a layer as BamTimer does.
 * A slice shorter than the shortest pulse, some 0.7 us, is lit for that pulse,
 * so that the darkest levels are a little too bright but keep their order. The
 * pin at OE is as with OeTimer. It needs a clock of 16 MHz, as the Uno's, or
 * more.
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
class OeBamTimer {
 public:
  /*! \brief It dims, so that a LedCube can through it. */
  static constexpr bool kDims{true};
  /*! \brief The full brightness, the greatest level it takes. */
  static constexpr uint8_t kMaxBrightness{kMaxFineBrightness};
  /*! \copydoc BamTimer::Image */
  using Image = Picture;

  /*!
   * \brief Cycles of a LedCube::Light() that lights a plane by a pulse and
   *        shifts the next, without the pulse itself.
   *
   * At most, of the CPU, without the entry and return of its interrupt:
   * measured in simavr, with a margin, bit-banged; estimated by the SPI.
   * examples/SelfCheck checks it on the board.
   */
  static constexpr uint16_t kPulseCycles{LEDCUBE_USE_SPI ? 700u : 2100u};

  /*!
   * \brief Turns the outputs of the layers on, at OE, and sets the timer up,
   *        stopped, to call the callbacks of LedCube, at the brightness set
   *        last, the full before.
   *
   * LedCube::Begin() calls it, after it has cleared the chain. A timer that
   * another cube began before is the new cube's from then on.
   *
   * \param[in] callbacks What its interrupts call.
   */
  static void Begin(internal::LayerCallbacks callbacks) {
    OutputEnable::Begin();
    OutputEnable::Write(LOW);
    Clock::Begin(callbacks);
    SetBrightness(Brightness());
  }

  /*! \copydoc Timer::Start() */
  static utl::Status Start() { return Clock::Start(); }

  /*! \copydoc Timer::Stop() */
  static void Stop() { Clock::Stop(); }

  /*!
   * \brief Returns true: it takes every level, as a slice too short for its
   *        interrupt is a pulse.
   */
  static constexpr bool TakesLevel(uint8_t /*level*/) { return true; }

  /*!
   * \brief Lights each layer for the time of `level`, from the next Update()
   *        on.
   *
   * Of the layer lit meanwhile, the plane shown last stays lit up to the next
   * Update(), and none after it is shown. LedCube::SetBrightness() calls it.
   *
   * \param[in] level The brightness, 0 to kMaxBrightness.
   */
  static void SetBrightness(uint8_t level) {
    uint16_t const slice_unit{ToSliceUnit(level)};
    uint8_t const first_long{ToFirstLongPlane(slice_unit)};
    // Planes first_long to 3 take 16 less 2 to the first_long of the units.
    uint16_t const long_units{
        static_cast<uint16_t>(utl::Bit<uint16_t>::ToMask(kBitPlanes) -
                              utl::Bit<uint16_t>::ToMask(first_long))};
    uint16_t const long_counts{static_cast<uint16_t>(slice_unit * long_units)};
    ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {
      // Off until the next Update() starts the slices of the new level.
      Clock::StopLightingLate();
      internal::LevelsBelowFull() =
          static_cast<uint8_t>(kMaxBrightness - level);
      SliceUnit() = slice_unit;
      FirstLongPlane() = first_long;
      LightAt() = static_cast<uint16_t>(internal::kTop - long_counts);
    }
  }

  /*!
   * \brief Shifts the first plane of the layer `layer` of `picture` in, and has
   *        the interrupt of compare match B show it.
   *
   * The first is plane 0 where a slice is a pulse, else plane 3. LedCube::
   * Update() calls it, at a level not 0.
   *
   * \tparam Chain The chain of 74HC595 that shows the layers.
   * \param[in] picture The picture shown.
   * \param[in] layer The layer.
   */
  template <typename Chain>
  static void ShowPlanes(Picture const& picture, uint8_t layer) {
    static_assert(!Chain::TakesPin(OutputEnablePin),
                  "OeBamTimer: OE takes a pin of its own, neither "
                  "one of the chain's nor MISO with LEDCUBE_USE_SPI");
    bool const pulses{FirstLongPlane() != 0u};
    uint8_t const plane{pulses ? uint8_t{0u} : internal::kTopPlane};
    uint16_t const show_at{pulses ? kFirstPulseAt : LightAt()};
    Clock::LightLate(show_at);
    Chain::ShiftLayer(picture.GetBitPlane(plane), layer);
    WaitingPlane() = plane;
    SetLayerWaiting(true);
  }

  /*!
   * \brief Shows the plane that waits in the shift registers, by a pulse or
   *        from now to the next interrupt, and shifts in the next plane of the
   *        layer `layer` of `picture`, or the zeros after the last.
   *
   * LedCube::Light() calls it, from the interrupt of compare match B.
   *
   * \tparam Chain The chain of 74HC595 that shows the layers.
   * \param[in] picture The picture shown.
   * \param[in] layer The layer shown.
   * \return Whether the time after it holds the copy of a picture: after the
   *         last pulse, or in the slice of plane 3 where no plane is a pulse.
   * \pre LayerWaiting().
   */
  template <typename Chain>
  static bool LightPlane(Picture const& picture, uint8_t layer) {
    Planes const planes{WaitingPlane(), FirstLongPlane()};
    if (planes.waiting < planes.first_long) {
      return PulsePlane<Chain>(picture, layer, planes);
    }
    return LightLongPlane<Chain>(picture, layer, planes);
  }

  /*! \copydoc BamTimer::LayerWaiting() */
  static bool LayerWaiting() { return internal::LayerWaitingFlag(); }

  /*!
   * \brief Sets whether a plane waits for the interrupt of compare match B.
   *
   * \param[in] waiting True once the first plane is shifted in, false after the
   *                    last pulse where every slice is one, else once the zeros
   *                    after the first plane lit from one interrupt to the next
   *                    are.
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
  using Clock = internal::LayerClock<Number>;
  using OutputEnable = internal::OutputPin<OutputEnablePin>;

  // A loop of _delay_loop_2(), which counts them in 16 bits.
  static constexpr uint8_t kCyclesPerLoop{4u};
  // The count of the first pulse: Update() has shifted plane 0 in by then.
  static constexpr uint16_t kFirstPulseAt{internal::kBamEarliestCount};

  /*
   * The tests check at 16 MHz that every level holds its interrupts. A faster
   * clock makes each slice more counts and each interrupt's cycles fewer, so
   * that they hold there too; at 8 MHz the pulses and the copy run into the
   * next layer.
   */
  static constexpr uint32_t kLeastClock{16000000uL};
  static_assert(F_CPU >= kLeastClock,
                "OeBamTimer: below 16 MHz, its pulses do not fit a "
                "layer");

  // The planes of a layer: the one that waits for its interrupt, and the first
  // lit from one interrupt to the next, those below it pulses.
  struct Planes {
    uint8_t waiting;
    uint8_t first_long;
  };

  // A way to light a layer: the slice of plane 0 in counts, which are cycles,
  // and the first plane lit from one interrupt to the next.
  struct Split {
    uint16_t slice_unit;
    uint8_t first_long;
  };

  /*
   * The least slice, in cycles, of plane `planes.waiting` that holds the
   * interrupt after it. The last of the planes lit from one interrupt to the
   * next, `planes.first_long`, holds the shift of the zeros; the others the
   * shift of the next plane, and plane 3 the copy of a picture besides, where
   * no plane is a pulse: else the copy comes after the last pulse.
   */
  static uint16_t LeastSlice(Planes planes) {
    uint8_t const plane{planes.waiting};
    uint8_t const first_long{planes.first_long};
    uint16_t own{0u};
    if (plane == first_long) {
      own = internal::kBamZerosCycles;
    } else if ((plane == internal::kTopPlane) && (first_long == 0u)) {
      own = static_cast<uint16_t>(internal::kBamPlaneCycles +
                                  internal::kBamCopyCycles);
    } else {
      own = internal::kBamPlaneCycles;
    }
    return static_cast<uint16_t>(own + internal::kHeldBackCycles);
  }

  // Whether the planes of `split` lit from one interrupt to the next each hold
  // the interrupt after them.
  static bool HoldTheirInterrupts(Split split) {
    for (uint_fast8_t plane{split.first_long}; plane < kBitPlanes; plane++) {
      uint8_t const shift{static_cast<uint8_t>(plane)};
      uint32_t const cycles{
          utl::Bit<uint32_t>::ShiftUp(split.slice_unit, shift)};
      if (cycles < LeastSlice(Planes{shift, split.first_long})) {
        return false;
      }
    }
    return true;
  }

  // The first plane lit from one interrupt to the next at a slice of plane 0
  // of `slice_unit` counts; kBitPlanes where every slice is a pulse.
  static uint8_t ToFirstLongPlane(uint16_t slice_unit) {
    uint8_t first_long{0u};
    while ((first_long < kBitPlanes) &&
           !HoldTheirInterrupts(Split{slice_unit, first_long})) {
      first_long++;
    }
    return first_long;
  }

  // The slice of plane 0 at `level`, in cycles: a fifteenth of the time lit.
  static uint16_t ToSliceUnit(uint8_t level) {
    uint_fast32_t const lit_cycles{
        (internal::ToFineLitFraction(level) * internal::kBamLitWindow) /
        internal::kFractionsPerLayer};
    return static_cast<uint16_t>(lit_cycles / internal::kSliceUnits);
  }

  /*
   * Lights the plane that waits by a pulse of its slice, at least a loop, then
   * shifts in the next: the next pulse's plane, at once after this interrupt,
   * or, after the last pulse, plane 3 at LightAt(); none where every slice is a
   * pulse. Returns whether it was the last pulse, after which the copy comes.
   */
  template <typename Chain>
  static bool PulsePlane(Picture const& picture, uint8_t layer, Planes planes) {
    uint8_t const plane{planes.waiting};
    uint8_t const first_long{planes.first_long};
    uint16_t const cycles{utl::Bit<uint16_t>::ShiftUp(SliceUnit(), plane)};
    uint16_t const loops{
        utl::Max(static_cast<uint16_t>(cycles / kCyclesPerLoop), uint16_t{1u})};
    internal::PulseAtOe<Chain, OutputEnable>([loops] { _delay_loop_2(loops); });
    uint8_t const next{static_cast<uint8_t>(plane + 1u)};
    bool const last{next == first_long};
    if (last && (first_long == kBitPlanes)) {
      // The zeros the pulse ended with stay shifted in for the next Update().
      SetLayerWaiting(false);
    } else if (last) {
      Chain::ShiftLayer(picture.GetBitPlane(internal::kTopPlane), layer);
      Clock::LightLate(LightAt());
      WaitingPlane() = internal::kTopPlane;
    } else {
      Chain::ShiftLayer(picture.GetBitPlane(next), layer);
      // The wait as it is, a loop at least.
      uint32_t const waited{static_cast<uint32_t>(loops) * kCyclesPerLoop};
      uint32_t const interrupt{kPulseCycles + internal::kHeldBackCycles +
                               waited};
      Clock::LightLate(
          static_cast<uint16_t>(Clock::LastLightPoint() + interrupt));
      WaitingPlane() = next;
    }
    return last;
  }

  /*
   * Shows the plane that waits until the next interrupt, as BamTimer does, and
   * shifts in the next lower plane, or the zeros after the first plane lit so.
   * Returns whether its slice holds the copy.
   */
  template <typename Chain>
  static bool LightLongPlane(Picture const& picture, uint8_t layer,
                             Planes planes) {
    uint8_t const plane{planes.waiting};
    uint8_t const first_long{planes.first_long};
    if (plane == first_long) {
      // Its slice ends at the next Update(), which latches the zeros.
      Chain::Show();
      SetLayerWaiting(false);
    } else {
      WaitingPlane() = internal::ShowLongSlice<Clock, Chain>(
          picture, layer, internal::LongSlice{plane, SliceUnit()});
    }
    return (plane == internal::kTopPlane) && (first_long == 0u);
  }

  /*
   * The slice of plane 0 in cycles, which are counts: the time of its pulse,
   * or where it is lit from one interrupt to the next, its counts; plane n
   * lights 2 to the n times as long.
   */
  static uint16_t volatile& SliceUnit() {
    static uint16_t volatile slice_unit{0u};
    return slice_unit;
  }

  // The first plane lit from one interrupt to the next; kBitPlanes where none.
  static uint8_t volatile& FirstLongPlane() {
    static uint8_t volatile first_long{0u};
    return first_long;
  }

  // The count at which plane 3 is shown, where it is not a pulse.
  static uint16_t volatile& LightAt() {
    static uint16_t volatile light_at{0u};
    return light_at;
  }

  // The plane that waits in the shift registers to be shown.
  static uint8_t volatile& WaitingPlane() {
    static uint8_t volatile plane{0u};
    return plane;
  }
};

}  // namespace ledcube

#endif  // defined(__AVR__) || !defined(ARDUINO)

#endif  // LEDCUBE_SRC_LEDCUBE_PLATFORM_AVR_OEBAMTIMER_H_

// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief A timer of the board as the clock of LedCube::Update(), which shows a
 *        Picture at a level per voxel by bit angle modulation.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_HARDWARE_BAMTIMER_H_
#define LEDCUBE_SRC_LEDCUBE_HARDWARE_BAMTIMER_H_

// Nothing on a board of another controller; the tests on the host define no
// ARDUINO.
#if defined(__AVR__) || defined(ARDUINO_ARCH_STM32) || !defined(ARDUINO)

#include <Utl.h>
#include <stdint.h>
#include <utl/min_max.h>
#include <utl/status.h>

#include "ledcube/hardware/bam.h"
#include "ledcube/hardware/board_layer_clock.h"
#include "ledcube/hardware/brightness.h"
#include "ledcube/hardware/layer_callbacks.h"
#include "ledcube/hardware/layer_state.h"
#include "ledcube/math/divide_up.h"
#include "ledcube/picture/Picture.h"
#ifdef ARDUINO_ARCH_STM32
#include "ledcube/platform/stm32/Stm32BamCycles.h"
#else
#include "ledcube/platform/avr/AvrBamCycles.h"
#endif

namespace ledcube {

namespace internal {

// The cycles the board's controller takes; in the tests on the host the AVR's.
#ifdef ARDUINO_ARCH_STM32
using BoardBamCycles = Stm32BamCycles;
#else
using BoardBamCycles = AvrBamCycles;
#endif

}  // namespace internal

/*!
 * \brief A timer of the board, Timer1 on the Uno and the Nano, Timer1 or Timer3
 *        to Timer5 on the Mega, TIM1 to TIM5 on an STM32, as the clock of
 *        LedCube::Update(), which shows a Picture at a level per voxel by bit
 *        angle modulation (BAM).
 *
 * Given to a LedCube as its timer, the cube holds two pictures in place of two
 * frames, 512 bytes, and lights each voxel at its level. Draw() lends the next
 * picture, and a drawing of one bit as before, which it lays at the full level.
 * Its interrupt at the top of the count calls Update(), and that of its compare
 * match Light(), at every level:
 *
 * \code{.cpp}
 * ledcube::LedCube<11, 13, 10, ledcube::BamTimer<1>> cube;
 *
 * void setup() {
 *   cube.Begin();
 *   ledcube::Discard(cube.Start());  // cannot fail after Begin()
 * }
 * \endcode
 *
 * A layer's lit time is split into four slices, one per bit plane, of 8, 4, 2
 * and 1 fifteenths, each lighting the voxels whose code has its bit set. Each
 * slice holds the interrupt that shows its plane and shifts in the next, so
 * the brightness on top, SetBrightness(), dims down to the least level whose
 * slices still hold theirs, and not further; see TakesLevel(). The lit time
 * starts once Update() has shifted in the first plane, so the full brightness
 * is a little darker than that of Timer.
 *
 * On an STM32 it needs LEDCUBE_USE_SPI, and does not compile without:
 * the core's `digitalWrite()` takes longer to shift a plane than the shortest
 * slice lasts. It is made for the Black Pill, an STM32F411CE at 96 MHz. Below
 * 40 MHz the shortest slice does not hold its interrupt even at the full level:
 * the cube starts at it all the same, its darkest levels merge, and
 * SetBrightness() takes no level but 0. On a chip much faster than 96 MHz the
 * least levels it takes may merge so as well.
 *
 * The timer is then the cube's, its interrupts AtmegaTimer's or, on an STM32,
 * those of the core's HardwareTimer, whose pins, `tone()` and Servo are as with
 * Timer. On an AVR `analogWrite()` on its pins no longer works, 9 and 10 for
 * Timer1 on the Uno, and on the Mega 11 and 12 for Timer1, 5, 2 and 3 for
 * Timer3, 6, 7 and 8 for Timer4, 46, 45 and 44 for Timer5, nor does the Servo
 * library where it takes the timer: Timer1 on the Uno, and on the Mega Timer5,
 * then Timer1, Timer3 and Timer4, twelve servos each.
 *
 * \tparam Number The number of the timer: 1, or 3 to 5 on the ATmega2560, or 1
 *                to 5 on an STM32, where the chip has it.
 * \tparam Clock The clock of the controller, which a sketch leaves out.
 * \tparam Cycles The cycles the controller takes, which a sketch leaves out.
 */
template <uint8_t Number, typename Clock = internal::BoardLayerClock<Number>,
          typename Cycles = internal::BoardBamCycles>
class BamTimer {
  static_assert(Cycles::kFitALayer,
                "BamTimer: on an STM32 it needs LEDCUBE_USE_SPI, as "
                "digitalWrite() is too slow for its slices");

 public:
  /*! \brief It dims, so that a LedCube can through it. */
  static constexpr bool kDims{true};
  /*! \brief The full brightness, the greatest level it takes. */
  static constexpr uint8_t kMaxBrightness{ledcube::kMaxBrightness};
  /*! \brief What the cube shows through it: a picture at a level per voxel. */
  using Image = Picture;

  /*!
   * \brief Sets the timer up, stopped, to call the callbacks of LedCube, at the
   *        brightness set last, the full before.
   *
   * LedCube::Begin() calls it. A timer that another cube began before is the
   * new cube's from then on.
   *
   * \param[in] callbacks What its interrupts call.
   */
  static void Begin(internal::LayerCallbacks callbacks) {
    Clock::Begin(callbacks);
    SetBrightness(Brightness());
  }

  /*! \copydoc Timer::Start() */
  static utl::Status Start() { return Clock::Start(); }

  /*! \copydoc Timer::Stop() */
  static void Stop() { Clock::Stop(); }

  /*!
   * \brief Returns whether it can light the planes at `level`.
   *
   * Each slice holds the interrupt that shows its plane and shifts in the
   * next, and the shortest, that of plane 0, the shift of the zeros that darken
   * the layer after it. Below the level where it does, a slice would run into
   * the next one's interrupt and the levels of a voxel would merge. 0 it takes,
   * which darkens the cube.
   *
   * \param[in] level The brightness, at most kMaxBrightness.
   * \pre Begin() was called: on an STM32 the counts of a layer are known then.
   */
  static bool TakesLevel(uint8_t level) {
    return (level == 0u) ||
           (ToSliceUnit(level) >= Clock::ToCounts(kLeastSliceCycles));
  }

  /*!
   * \brief Lights each layer for the time of `level`, from the next Update()
   *        on.
   *
   * Of the layer lit meanwhile, the plane shown last stays lit up to the next
   * Update(), and none after it is shown. LedCube::SetBrightness() calls it.
   *
   * \param[in] level The brightness.
   * \pre Begin() was called, and TakesLevel(`level`).
   */
  static void SetBrightness(uint8_t level) {
    uint16_t const slice_unit{ToSliceUnit(level)};
    uint32_t const lit_counts{static_cast<uint32_t>(slice_unit) *
                              internal::kSliceUnits};
    uint16_t const light_at{
        static_cast<uint16_t>((Clock::CountsPerLayer() - 1u) - lit_counts)};
    Clock::WithoutInterrupts([level, slice_unit, light_at] {
      // Off until the next Update() starts the slices of the new level.
      Clock::StopLightingLate();
      internal::LevelsBelowFull() =
          static_cast<uint8_t>(kMaxBrightness - level);
      SliceUnit() = slice_unit;
      LightAt() = light_at;
    });
  }

  /*!
   * \brief Shifts plane 3 of the layer `layer` of `picture` in, and has the
   *        interrupt of the compare match show it once its slices start.
   *
   * LedCube::Update() calls it, at a level not 0.
   *
   * \tparam Chain The chain of 74HC595 that shows the layers.
   * \param[in] picture The picture shown.
   * \param[in] layer The layer.
   */
  template <typename Chain>
  static void ShowPlanes(Picture const& picture, uint8_t layer) {
    Clock::LightLate(LightAt());
    Chain::ShiftLayer(picture.GetBitPlane(internal::kTopPlane), layer);
    WaitingPlane() = internal::kTopPlane;
    SetLayerWaiting(true);
  }

  /*!
   * \brief Shows the plane that waits in the shift registers, starts its slice,
   *        and shifts in the next plane of the layer `layer` of `picture`, or
   *        the zeros after plane 0.
   *
   * LedCube::Light() calls it, from the interrupt of the compare match.
   *
   * \tparam Chain The chain of 74HC595 that shows the layers.
   * \param[in] picture The picture shown.
   * \param[in] layer The layer shown.
   * \return Whether the slice it started holds the copy of a picture: that of
   *         plane 3, the longest.
   * \pre LayerWaiting().
   */
  template <typename Chain>
  static bool LightPlane(Picture const& picture, uint8_t layer) {
    uint8_t const plane{WaitingPlane()};
    if (plane == 0u) {
      // Its slice ends at the next Update(), which latches the zeros.
      Chain::Show();
      SetLayerWaiting(false);
    } else {
      WaitingPlane() = internal::ShowLongSlice<Clock, Chain>(
          picture, layer, internal::LongSlice{plane, SliceUnit()});
    }
    return plane == internal::kTopPlane;
  }

  /*!
   * \brief Returns whether a plane waits in the shift registers for the
   *        interrupt of the compare match to show it.
   */
  static bool LayerWaiting() { return internal::LayerWaitingFlag(); }

  /*!
   * \brief Sets whether a plane waits for the interrupt of the compare match.
   *
   * \param[in] waiting True once plane 3 is shifted in, false once the zeros
   *                    after plane 0 are.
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

  /*!
   * \name The cycles the slices are made for
   *
   * At most, of the CPU, without the entry and return of their interrupt.
   * On an AVR measured in simavr, with a margin, bit-banged, and estimated by
   * the SPI; examples/SelfCheck checks them on the board. On an STM32 estimated
   * from the instructions, with a margin of half as much again or more.
   */
  /*! \{ */
  /*! \brief Of LedCube::Update(), up to the end of plane 3's shift. */
  static constexpr uint16_t kUpdateCycles{Cycles::kUpdate};
  /*! \brief Of a LedCube::Light() that shows a plane and shifts the next. */
  static constexpr uint16_t kPlaneCycles{Cycles::kPlane};
  /*!
   * \brief Of the LedCube::Light() that shows plane 0 and shifts the zeros
   *        after it.
   */
  static constexpr uint16_t kZerosCycles{Cycles::kZeros};
  /*!
   * \brief Of the copy of a picture, which the LedCube::Light() of plane 3 adds
   *        once a new picture is shown.
   */
  static constexpr uint16_t kCopyCycles{Cycles::kCopy};
  /*! \} */

 private:
  /*
   * The least slice of plane 0, in cycles, at which each slice holds its
   * interrupt, the greatest of three. Plane 0's holds the shift of the zeros.
   */
  static constexpr uint32_t kZerosSliceCycles{kZerosCycles + Cycles::kHeldBack};
  // Plane 1's, twice as long, the shift of the next plane, which plane 2 then
  // holds as well.
  static constexpr uint32_t kPlaneSliceCycles{
      internal::DivideUp(kPlaneCycles + Cycles::kHeldBack, 2u)};
  // Plane 3's, eight times as long, the copy besides.
  static constexpr uint32_t kCopySliceCycles{
      internal::DivideUp(kPlaneCycles + kCopyCycles + Cycles::kHeldBack, 8u)};
  static constexpr uint32_t kLeastSliceCycles{utl::Max(
      utl::Max(kZerosSliceCycles, kPlaneSliceCycles), kCopySliceCycles)};

  // The slice of plane 0 at `level`, in counts: a fifteenth of the time lit.
  static uint16_t ToSliceUnit(uint8_t level) {
    return internal::ToSliceUnit<Clock, Cycles>(internal::ToLitFraction(level));
  }

  // The count at which plane 3 is shown.
  static uint16_t volatile& LightAt() {
    static uint16_t volatile light_at{0u};
    return light_at;
  }

  // The slice of plane 0, in counts; plane n lights 2 to the n times as long.
  static uint16_t volatile& SliceUnit() {
    static uint16_t volatile slice_unit{0u};
    return slice_unit;
  }

  // The plane that waits in the shift registers to be shown.
  static uint8_t volatile& WaitingPlane() {
    static uint8_t volatile plane{0u};
    return plane;
  }
};

}  // namespace ledcube

#endif  // An AVR, an STM32 or the host

#endif  // LEDCUBE_SRC_LEDCUBE_HARDWARE_BAMTIMER_H_

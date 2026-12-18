// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Timer1 of an ATmega328P as the clock of LedCube::Update(), which shows
 *        a Picture at a level per voxel by bit angle modulation.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_HARDWARE_ATMEGA328PTIMER1BAM_H_
#define LEDCUBE_SRC_LEDCUBE_HARDWARE_ATMEGA328PTIMER1BAM_H_

#include <Utl.h>
#include <avr/io.h>
#include <stdint.h>
#include <util/atomic.h>
#include <utl/min_max.h>

#include "ledcube/hardware/bam.h"
#include "ledcube/hardware/brightness.h"
#include "ledcube/hardware/layer_clock.h"
#include "ledcube/math/divide_up.h"
#include "ledcube/picture/Picture.h"

namespace ledcube {

/*!
 * \brief Timer1 of an ATmega328P as the clock of LedCube::Update(), which shows
 *        a Picture at a level per voxel by bit angle modulation (BAM).
 *
 * Given to a LedCube as its timer, the cube holds two pictures in place of two
 * frames, 512 bytes, and lights each voxel at its level. Draw() lends the next
 * picture, and a drawing of one bit as before, which it lays at the full level.
 * The sketch calls Update() from the interrupt of compare match A and Light()
 * from that of compare match B, at every level:
 *
 * \code{.cpp}
 * using Timer = ledcube::Atmega328pTimer1Bam;
 * ledcube::LedCube<11, 13, 10, Timer> cube;
 *
 * ISR(TIMER1_COMPA_vect) { cube.Update(); }
 * ISR(TIMER1_COMPB_vect) { cube.Light(); }
 *
 * void setup() {
 *   cube.Begin();
 *   ledcube::Discard(cube.Start());  // cannot fail after Begin()
 *   Timer::Begin();
 * }
 * \endcode
 *
 * A layer's lit time is split into four slices, one per bit plane, of 8, 4, 2
 * and 1 fifteenths, each lighting the voxels whose code has its bit set. Each
 * slice holds the interrupt that shows its plane and shifts in the next, so
 * the brightness on top, SetBrightness(), dims down to the least level whose
 * slices still hold theirs, and not further; see TakesLevel(). The lit time
 * starts once Update() has shifted in the first plane, so the full brightness
 * is a little darker than that of Atmega328pTimer1.
 *
 * Timer1 is then taken: the Servo library, and `analogWrite()` on pins 9 and
 * 10, which use it as well, no longer work.
 */
class Atmega328pTimer1Bam {
 public:
  /*! \brief It dims, so that a LedCube can through it. */
  static constexpr bool kDims{true};
  /*! \brief The full brightness, the greatest level it takes. */
  static constexpr uint8_t kMaxBrightness{ledcube::kMaxBrightness};
  /*! \brief What the cube shows through it: a picture at a level per voxel. */
  using Image = Picture;

  /*!
   * \brief Starts the timer, its interrupt of compare match A 800 times a
   *        second, at the brightness set last, the full before.
   *
   * Called once, in `setup()`, before the interrupts the sketch enables: a
   * register of 16 bits is written in two steps.
   */
  static void Begin() {
    internal::BeginLayerClock();
    SetBrightness(Brightness());
  }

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
   */
  static bool TakesLevel(uint8_t level) {
    return (level == 0u) || (ToSliceUnit(level) >= kLeastSliceUnit);
  }

  /*!
   * \brief Lights each layer for the time of `level`, from the next Update()
   *        on.
   *
   * Of the layer lit meanwhile, the plane shown last stays lit up to the next
   * Update(), and none after it is shown. LedCube::SetBrightness() calls it.
   *
   * \param[in] level The brightness.
   * \pre TakesLevel(`level`).
   */
  static void SetBrightness(uint8_t level) {
    uint16_t const slice_unit{ToSliceUnit(level)};
    uint16_t const lit_counts{
        static_cast<uint16_t>(slice_unit * internal::kSliceUnits)};
    ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {
      // Off until the next Update() starts the slices of the new level.
      internal::StopLightingLayersLate();
      internal::LevelsBelowFull() =
          static_cast<uint8_t>(kMaxBrightness - level);
      SliceUnit() = slice_unit;
      LightAt() = static_cast<uint16_t>(internal::kTop - lit_counts);
    }
  }

  /*!
   * \brief Shifts plane 3 of the layer `layer` of `picture` in, and has the
   *        interrupt of compare match B show it once its slices start.
   *
   * LedCube::Update() calls it, at a level not 0.
   *
   * \tparam Chain The chain of 74HC595 that shows the layers.
   * \param[in] picture The picture shown.
   * \param[in] layer The layer.
   */
  template <typename Chain>
  static void ShowPlanes(Picture const& picture, uint8_t layer) {
    internal::LightLayersLate(LightAt());
    Chain::ShiftLayer(picture.GetBitPlane(internal::kTopPlane), layer);
    WaitingPlane() = internal::kTopPlane;
    SetLayerWaiting(true);
  }

  /*!
   * \brief Shows the plane that waits in the shift registers, starts its slice,
   *        and shifts in the next plane of the layer `layer` of `picture`, or
   *        the zeros after plane 0.
   *
   * LedCube::Light() calls it, from the interrupt of compare match B.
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
      WaitingPlane() = internal::ShowLongSlice<Chain>(
          picture, layer, internal::LongSlice{plane, SliceUnit()});
    }
    return plane == internal::kTopPlane;
  }

  /*!
   * \brief Returns whether a plane waits in the shift registers for the
   *        interrupt of compare match B to show it.
   */
  static bool LayerWaiting() { return internal::LayerWaitingFlag(); }

  /*!
   * \brief Sets whether a plane waits for the interrupt of compare match B.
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
   * Measured in simavr, with a margin, bit-banged; estimated by the SPI.
   * examples/SelfCheck checks them on the board.
   */
  /*! \{ */
  /*! \brief Of LedCube::Update(), up to the end of plane 3's shift. */
  static constexpr uint16_t kUpdateCycles{internal::kBamUpdateCycles};
  /*! \brief Of a LedCube::Light() that shows a plane and shifts the next. */
  static constexpr uint16_t kPlaneCycles{internal::kBamPlaneCycles};
  /*!
   * \brief Of the LedCube::Light() that shows plane 0 and shifts the zeros
   *        after it.
   */
  static constexpr uint16_t kZerosCycles{internal::kBamZerosCycles};
  /*!
   * \brief Of the copy of a picture, which the LedCube::Light() of plane 3 adds
   *        once a new picture is shown.
   */
  static constexpr uint16_t kCopyCycles{internal::kBamCopyCycles};
  /*! \} */

 private:
  /*
   * The least slice of plane 0, in counts, at which each slice holds its
   * interrupt, the greatest of three. Plane 0's holds the shift of the zeros.
   */
  static constexpr uint32_t kZerosSliceUnit{
      internal::ToCounts(kZerosCycles + internal::kHeldBackCycles)};
  // Plane 1's, twice as long, the shift of the next plane, which plane 2 then
  // holds as well.
  static constexpr uint32_t kPlaneSliceUnit{internal::DivideUp(
      internal::ToCounts(kPlaneCycles + internal::kHeldBackCycles), 2u)};
  // Plane 3's, eight times as long, the copy besides.
  static constexpr uint32_t kCopySliceUnit{
      internal::DivideUp(internal::ToCounts(kPlaneCycles + kCopyCycles +
                                            internal::kHeldBackCycles),
                         8u)};
  static constexpr uint32_t kLeastSliceUnit{
      utl::Max(utl::Max(kZerosSliceUnit, kPlaneSliceUnit), kCopySliceUnit)};

  // The slice of plane 0 at `level`, in counts: a fifteenth of the time lit.
  static uint16_t ToSliceUnit(uint8_t level) {
    uint_fast32_t const lit_counts{
        (internal::ToLitFraction(level) * internal::kBamLitWindow) /
        internal::kFractionsPerLayer};
    return static_cast<uint16_t>(lit_counts / internal::kSliceUnits);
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

#endif  // LEDCUBE_SRC_LEDCUBE_HARDWARE_ATMEGA328PTIMER1BAM_H_

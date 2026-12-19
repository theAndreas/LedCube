// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief AnalogClock, a time of day shown by two hands on the front face.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_ANALOGCLOCK_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_ANALOGCLOCK_H_

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/text/TimeOfDay.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The configuration of AnalogClock: a value is changed here, and the class's
 * block and the README with it. A static_assert checks the bound of each value
 * that has one, beside it, or in the source file where the bound needs the
 * constants of that file.
 */
struct AnalogClockSettings {
  // How long the clock shows the time it is made with: its one step.
  static constexpr uint16_t kMillisecondsShown{10000u};
  // The diameter of the circle the hour hand ends on, in voxels; the minute
  // hand ends on the cube's edge, a diameter of 7.
  static constexpr uint8_t kHourHandDiameter{5u};
  static_assert(kHourHandDiameter < kLastCoordinate,
                "an hour hand shorter than the minute hand");
};

/*
 * The angle of the hour hand at `time`, in 256ths of a turn clockwise from
 * 12: a turn each 12 hours, moved on by the minutes. `time` within the day.
 */
uint8_t HourAngleOf(TimeOfDay time);

/*
 * The angle of the minute hand at `time`, in 256ths of a turn clockwise from
 * 12: a turn each hour. `time` within the day.
 */
uint8_t MinuteAngleOf(TimeOfDay time);

}  // namespace internal
/*! \endcond */

/*!
 * \brief A time of day as an analog clock on the front face, its hour and its
 *        minute hand, for 10 s, and then done.
 *
 * The dial stands upright on the front face, x = 0, read from the front as a
 * clock on a wall: 12 at the top, 3 at the right. A voxel at the edge marks
 * each of 12, 3, 6 and 9. Both hands start at the middle of the face, the
 * minute hand reaches the edge, the hour hand two voxels and a half from the
 * middle, long enough to point to each of the 12 hours apart; where it points
 * to a mark, it reaches the voxel beside it. As the face has no middle voxel,
 * a hand passes half a voxel beside it, as the plane of SpinningPlane does.
 *
 * The clock does not count the time on: it shows the time it is made with,
 * as CirclingTime does. Where the time comes from is the sketch's; it starts
 * the clock anew with the time of then once it is done:
 *
 * \code{.cpp}
 * ledcube::Player<ledcube::AnalogClock> player;
 *
 * void loop() {
 *   if (player.IsDone()) {  // at the start, and each 10 s
 *     // hours and minutes, as the sketch's clock keeps them
 *     player.Start<ledcube::AnalogClock>(ledcube::TimeOfDay{hours, minutes});
 *   }
 *   ledcube::Discard(player.Update(cube, millis()));
 * }
 * \endcode
 *
 * An animation for a Player. 3 bytes of RAM; in flash Sine() with its table
 * of 65 bytes and DrawLine(), unless the sketch has them.
 */
class AnalogClock {
 public:
  /*!
   * \brief Makes the clock, which shows `time` from the start.
   *
   * A time beyond the day, an hour from 24 or a minute from 60, as a clock
   * that is not set may give, shows the marks alone, without hands.
   *
   * \param[in] time The time to show, in 12 or 24 hours.
   */
  explicit AnalogClock(TimeOfDay time);

  /*! \brief Ends the 10 s the time is shown. */
  void Step();

  /*!
   * \brief Draws the clock on `frame`, which it darkens first.
   *
   * \param[in,out] frame The frame to draw on.
   */
  void Draw(Frame& frame) const;

  /*! \brief Returns whether the time has been shown for 10 s. */
  bool IsDone() const;

  /*! \brief Returns the time of its one step, 10 s. */
  static constexpr uint16_t GetMillisecondsPerStep() {
    return internal::AnalogClockSettings::kMillisecondsShown;
  }

 private:
  TimeOfDay time_;
  bool done_{false};
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_ANALOGCLOCK_H_

// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief TimeOfDay, a time of day as a clock gives it.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_TEXT_TIMEOFDAY_H_
#define LEDCUBE_SRC_LEDCUBE_TEXT_TIMEOFDAY_H_

#include <stdint.h>

namespace ledcube {

/*!
 * \brief A time of day, the hours and the minutes, as a clock gives it.
 *
 * A type of its own, so that a time cannot be taken for another number
 * beside it, as the milliseconds of a step that CirclingTime is given too.
 */
struct TimeOfDay {
  uint8_t hours;   /*!< The hours, 0 to 23. */
  uint8_t minutes; /*!< The minutes, 0 to 59. */
};

/*! \cond */
namespace internal {

constexpr uint8_t kHoursPerDay{24u};
constexpr uint8_t kMinutesPerHour{60u};

/*
 * Whether `time` lies within the day, its hours below 24 and its minutes
 * below 60; one beyond, as a clock that is not set may give, is shown as no
 * time.
 */
constexpr bool IsWithinTheDay(TimeOfDay time) {
  return (time.hours < kHoursPerDay) && (time.minutes < kMinutesPerHour);
}

}  // namespace internal
/*! \endcond */

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_TEXT_TIMEOFDAY_H_

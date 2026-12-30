// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief StepsInto(), how far a movement that starts later has come, and
 *        OnTheWay(), where it is then.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_EFFECT_PROGRESS_H_
#define LEDCUBE_SRC_LEDCUBE_EFFECT_PROGRESS_H_

#include <stdint.h>

namespace ledcube {
namespace internal {

// A movement within an effect: the step it starts after, and the steps it
// takes.
struct Movement {
  uint8_t start;
  uint8_t steps;
};

// The steps of the effect gone by at `step` since `movement` started: 0 before.
constexpr uint8_t StepsSinceStartOf(Movement movement, uint8_t step) {
  return (step <= movement.start) ? uint8_t{0u}
                                  : static_cast<uint8_t>(step - movement.start);
}

// The steps of `movement` gone by at `step` of the effect: 0 before it starts,
// and all of them from its end on.
constexpr uint8_t StepsInto(uint8_t step, Movement movement) {
  return (StepsSinceStartOf(movement, step) >= movement.steps)
             ? movement.steps
             : StepsSinceStartOf(movement, step);
}

// Coordinates along an axis: where a movement begins and where it ends.
struct Way {
  uint8_t from;
  uint8_t to;
};

/*
 * The coordinate at `step` of what goes `way` in `movement`, straight on and
 * rounded. Pre: `movement` takes a step or more, and its steps times each of
 * the coordinates fit into 15 bits.
 */
constexpr uint8_t OnTheWay(Way way, uint8_t step, Movement movement) {
  return static_cast<uint8_t>(
      ((way.from * (movement.steps - StepsInto(step, movement))) +
       (way.to * StepsInto(step, movement)) + (movement.steps / 2)) /
      movement.steps);
}

}  // namespace internal
}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_EFFECT_PROGRESS_H_

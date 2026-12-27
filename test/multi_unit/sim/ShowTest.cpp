// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "sim/Show.h"

#include <Utl.h>
#include <gtest/gtest.h>
#include <stdint.h>
#include <utl/status.h>

#include <set>
#include <string>

#include "sim/render.h"
#include "test/support/fixtures/multi_unit/sim/ShowFixture.h"

namespace ledcube::sim {
namespace {

/*!
 * Test that the front, one refresh after 12.36 s, when the greeting has
 * followed the wave, shows the greeting's first letter.
 */
TEST_F(ShowTest, PlaysTheGreetingOnTheFrontAfterTheWave) {
  CubeSimulation simulation;
  Show show;
  simulation.cube().Begin();
  ASSERT_EQ(simulation.cube().Start(), utl::Status::Ok());
  // Runs the show for `milliseconds`, as a sketch's loop().
  auto const play{[&simulation, &show](uint32_t milliseconds) {
    simulation.Run(milliseconds, [&simulation, &show](uint32_t now) {
      show.Update(simulation.cube(), now);
    });
  }};
  // The wave's dissolve of 1 s, its 10 s, the wipe of 0.8 s into the
  // greeting, and its first steps.
  play(12360);
  simulation.Look();  // Forgets what the refreshes before showed

  play(10);
  std::string const front{RenderFront(simulation.Look())};

  // The H of "Hello, cube", and the e coming in at the right.
  EXPECT_EQ(front,
            "front\n"
            "..#..#..\n"
            "..#..#..\n"
            "..#..#..\n"
            "..####.#\n"
            "..#..#.#\n"
            "..#..#.#\n"
            "..#..#..\n"
            "........\n");
}

/*!
 * Test that the show plays each of its animations once, and names none beyond
 * the last.
 */
TEST_F(ShowTest, PlaysEachAnimationOnce) {
  std::set<uint8_t> const shown{NumbersOfTheShow()};

  EXPECT_EQ(Show::kEntries.size(), kAnimations);
  EXPECT_EQ(shown.size(), kAnimations);
  EXPECT_EQ(*shown.rbegin(), kAnimations - 1u);
}

}  // namespace
}  // namespace ledcube::sim

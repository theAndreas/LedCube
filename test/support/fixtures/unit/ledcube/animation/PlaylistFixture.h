// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/animation/PlaylistTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_ANIMATION_PLAYLISTFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_ANIMATION_PLAYLISTFIXTURE_H_

#include <avr/pgmspace.h>
#include <gtest/gtest.h>
#include <stdint.h>
#include <utl/array.h>
#include <utl/status.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Playlist.h"
#include "ledcube/animation/Transition.h"
#include "ledcube/picture/Picture.h"
#include "test/support/fakes/CubeFake.h"

namespace ledcube {

// A step each 10 ms, for each of the animations below.
constexpr uint16_t kStepTime{10u};

// Draws `Voxels` as the row at y 0 and z 0; never done.
template <uint8_t Voxels>
struct Half {
  void Step() {}
  void Draw(Frame& frame) const { frame.SetVoxelsX(0, 0, Voxels); }
  [[nodiscard]] static bool IsDone() { return false; }
  [[nodiscard]] static uint16_t GetMillisecondsPerStep() { return kStepTime; }
};

using Low = Half<0x0Fu>;
using High = Half<0xF0u>;

// Draws how many steps it made, as the row at y 1 and z 0; never done.
class Counter {
 public:
  void Step() { ++steps_; }
  void Draw(Frame& frame) const { frame.SetVoxelsX(1, 0, steps_); }
  [[nodiscard]] static bool IsDone() { return false; }
  [[nodiscard]] static uint16_t GetMillisecondsPerStep() { return kStepTime; }

 private:
  uint8_t steps_{0u};
};

// Draws how many steps it made, as the row at y 2 and z 0; done after 2.
class Short {
 public:
  void Step() { ++steps_; }
  void Draw(Frame& frame) const { frame.SetVoxelsX(2, 0, steps_); }
  [[nodiscard]] bool IsDone() const { return steps_ == 2u; }
  [[nodiscard]] static uint16_t GetMillisecondsPerStep() { return kStepTime; }

 private:
  uint8_t steps_{0u};
};

using TestPlaylist = Playlist<Low, High, Counter, Short>;

// The level Glimmer draws its voxel at.
constexpr uint8_t kGlimmer{3u};

// Draws the voxel at the origin at kGlimmer on a picture, and the row at y 0
// and z 0 on a frame; never done.
class Glimmer {
 public:
  void Step() {}
  void Draw(Frame& frame) const { frame.SetVoxelsX(0, 0, row_); }
  void Draw(Picture& picture) const { picture.SetVoxel(0, 0, 0, pen_); }
  [[nodiscard]] static bool IsDone() { return false; }
  [[nodiscard]] static uint16_t GetMillisecondsPerStep() { return kStepTime; }

 private:
  uint8_t row_{0xFFu};
  Pen pen_{kGlimmer};
};

using LevelsPlaylist = Playlist<Glimmer, Low>;

// Glimmer for a second, then Low for a second.
constexpr utl::array<PlaylistEntry, 2> kGlimmerThenLow PROGMEM{
    {{0u, 1u, 0u}, {1u, 1u, 0u}}};

// Low for 2 s, High for 1 s, the Counter for 3 s.
constexpr utl::array<PlaylistEntry, 3> kShow PROGMEM{
    {{0u, 2u, 0u}, {1u, 1u, 0u}, {2u, 3u, 0u}}};

// Low for the longest time an entry has, then High.
constexpr utl::array<PlaylistEntry, 2> kLongest PROGMEM{
    {{0u, 65535u, 0u}, {1u, 1u, 0u}}};

// Short twice, each to its end, then High.
constexpr utl::array<PlaylistEntry, 2> kShortTwice PROGMEM{
    {{3u, 0u, 2u}, {1u, 1u, 0u}}};

// Short anew at each end, for 1 s, then High.
constexpr utl::array<PlaylistEntry, 2> kShortForASecond PROGMEM{
    {{3u, 1u, 0u}, {1u, 1u, 0u}}};

// Low for 1 s, then an animation the Playlist has not, then High.
constexpr utl::array<PlaylistEntry, 3> kNotGivenSecond PROGMEM{
    {{0u, 1u, 0u}, {9u, 1u, 0u}, {1u, 1u, 0u}}};

// Low for 1 s, then High for 1 s after a wipe along x of 0.8 s, a plane a
// 0.1 s.
constexpr utl::array<PlaylistEntry, 2> kWipeIntoHigh PROGMEM{
    {{0u, 1u, 0u}, {1u, 1u, 0u, Transition::kWipeAlongX, 8u}}};

// The Counter for 1 s after a dissolve of 1 s.
constexpr utl::array<PlaylistEntry, 1> kDissolveIntoCounter PROGMEM{
    {{2u, 1u, 0u, Transition::kDissolve, 10u}}};

// Updates `playlist` at `now` with the frame drawn before shown.
inline utl::Status UpdateShown(TestPlaylist& playlist, CubeFake& cube,
                               uint32_t now) {
  cube.waiting = false;
  return playlist.Update(cube, now);
}

// The shuffled order. Each entry marks the row at y 0 and z 0 with its own
// bit, entry i with bit i, for a second.
using MarkedPlaylist =
    Playlist<Half<0x01u>, Half<0x02u>, Half<0x04u>, Half<0x08u>>;

constexpr utl::array<PlaylistEntry, 4> kFour PROGMEM{
    {{0u, 1u, 0u}, {1u, 1u, 0u}, {2u, 1u, 0u}, {3u, 1u, 0u}}};

// More entries than 32 bits mark, the four in turn.
constexpr utl::array<PlaylistEntry, 33> kThirtyThree PROGMEM{
    {{0u, 1u, 0u}, {1u, 1u, 0u}, {2u, 1u, 0u}, {3u, 1u, 0u}, {0u, 1u, 0u},
     {1u, 1u, 0u}, {2u, 1u, 0u}, {3u, 1u, 0u}, {0u, 1u, 0u}, {1u, 1u, 0u},
     {2u, 1u, 0u}, {3u, 1u, 0u}, {0u, 1u, 0u}, {1u, 1u, 0u}, {2u, 1u, 0u},
     {3u, 1u, 0u}, {0u, 1u, 0u}, {1u, 1u, 0u}, {2u, 1u, 0u}, {3u, 1u, 0u},
     {0u, 1u, 0u}, {1u, 1u, 0u}, {2u, 1u, 0u}, {3u, 1u, 0u}, {0u, 1u, 0u},
     {1u, 1u, 0u}, {2u, 1u, 0u}, {3u, 1u, 0u}, {0u, 1u, 0u}, {1u, 1u, 0u},
     {2u, 1u, 0u}, {3u, 1u, 0u}, {0u, 1u, 0u}}};

// As many entries as a shuffle takes, the last alone of animation 1.
constexpr utl::array<PlaylistEntry, 64> kSixtyFour PROGMEM{
    {{0u, 1u, 0u}, {0u, 1u, 0u}, {0u, 1u, 0u}, {0u, 1u, 0u}, {0u, 1u, 0u},
     {0u, 1u, 0u}, {0u, 1u, 0u}, {0u, 1u, 0u}, {0u, 1u, 0u}, {0u, 1u, 0u},
     {0u, 1u, 0u}, {0u, 1u, 0u}, {0u, 1u, 0u}, {0u, 1u, 0u}, {0u, 1u, 0u},
     {0u, 1u, 0u}, {0u, 1u, 0u}, {0u, 1u, 0u}, {0u, 1u, 0u}, {0u, 1u, 0u},
     {0u, 1u, 0u}, {0u, 1u, 0u}, {0u, 1u, 0u}, {0u, 1u, 0u}, {0u, 1u, 0u},
     {0u, 1u, 0u}, {0u, 1u, 0u}, {0u, 1u, 0u}, {0u, 1u, 0u}, {0u, 1u, 0u},
     {0u, 1u, 0u}, {0u, 1u, 0u}, {0u, 1u, 0u}, {0u, 1u, 0u}, {0u, 1u, 0u},
     {0u, 1u, 0u}, {0u, 1u, 0u}, {0u, 1u, 0u}, {0u, 1u, 0u}, {0u, 1u, 0u},
     {0u, 1u, 0u}, {0u, 1u, 0u}, {0u, 1u, 0u}, {0u, 1u, 0u}, {0u, 1u, 0u},
     {0u, 1u, 0u}, {0u, 1u, 0u}, {0u, 1u, 0u}, {0u, 1u, 0u}, {0u, 1u, 0u},
     {0u, 1u, 0u}, {0u, 1u, 0u}, {0u, 1u, 0u}, {0u, 1u, 0u}, {0u, 1u, 0u},
     {0u, 1u, 0u}, {0u, 1u, 0u}, {0u, 1u, 0u}, {0u, 1u, 0u}, {0u, 1u, 0u},
     {0u, 1u, 0u}, {0u, 1u, 0u}, {0u, 1u, 0u}, {1u, 1u, 0u}}};

// One entry more than a shuffle takes, the four in turn.
constexpr utl::array<PlaylistEntry, 65> kSixtyFive PROGMEM{
    {{0u, 1u, 0u}, {1u, 1u, 0u}, {2u, 1u, 0u}, {3u, 1u, 0u}, {0u, 1u, 0u},
     {1u, 1u, 0u}, {2u, 1u, 0u}, {3u, 1u, 0u}, {0u, 1u, 0u}, {1u, 1u, 0u},
     {2u, 1u, 0u}, {3u, 1u, 0u}, {0u, 1u, 0u}, {1u, 1u, 0u}, {2u, 1u, 0u},
     {3u, 1u, 0u}, {0u, 1u, 0u}, {1u, 1u, 0u}, {2u, 1u, 0u}, {3u, 1u, 0u},
     {0u, 1u, 0u}, {1u, 1u, 0u}, {2u, 1u, 0u}, {3u, 1u, 0u}, {0u, 1u, 0u},
     {1u, 1u, 0u}, {2u, 1u, 0u}, {3u, 1u, 0u}, {0u, 1u, 0u}, {1u, 1u, 0u},
     {2u, 1u, 0u}, {3u, 1u, 0u}, {0u, 1u, 0u}, {1u, 1u, 0u}, {2u, 1u, 0u},
     {3u, 1u, 0u}, {0u, 1u, 0u}, {1u, 1u, 0u}, {2u, 1u, 0u}, {3u, 1u, 0u},
     {0u, 1u, 0u}, {1u, 1u, 0u}, {2u, 1u, 0u}, {3u, 1u, 0u}, {0u, 1u, 0u},
     {1u, 1u, 0u}, {2u, 1u, 0u}, {3u, 1u, 0u}, {0u, 1u, 0u}, {1u, 1u, 0u},
     {2u, 1u, 0u}, {3u, 1u, 0u}, {0u, 1u, 0u}, {1u, 1u, 0u}, {2u, 1u, 0u},
     {3u, 1u, 0u}, {0u, 1u, 0u}, {1u, 1u, 0u}, {2u, 1u, 0u}, {3u, 1u, 0u},
     {0u, 1u, 0u}, {1u, 1u, 0u}, {2u, 1u, 0u}, {3u, 1u, 0u}, {0u, 1u, 0u}}};

// Entry 3 names an animation the playlist has not.
constexpr utl::array<PlaylistEntry, 4> kFourWithOneNotGiven PROGMEM{
    {{0u, 1u, 0u}, {1u, 1u, 0u}, {2u, 1u, 0u}, {9u, 1u, 0u}}};

/*
 * A seed of 0 takes the state of Marsaglia's paper, whose numbers are
 * 723471715, 2497366906, 2064144800, 2008045182, 3532304609 and 374114282,
 * each taken modulo the entries not yet played this round.
 */
constexpr uint32_t kSeed{0u};

// The mark of the entry that plays after an Update() at `now`.
inline uint8_t MarkAt(MarkedPlaylist& playlist, CubeFake& cube, uint32_t now) {
  cube.waiting = false;
  utl::Status const updated{playlist.Update(cube, now)};
  EXPECT_EQ(updated, utl::Status::Ok());
  return cube.frame.GetVoxelsX(0, 0);
}

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_ANIMATION_PLAYLISTFIXTURE_H_

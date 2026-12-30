// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/ShadowLetters.h"

#include <Utl.h>
#include <avr/pgmspace.h>
#include <stdint.h>
#include <utl/array.h>
#include <utl/bit.h>
#include <utl/flash_span.h>

#include "ledcube/Frame.h"
#include "ledcube/graphics/rows.h"
#include "ledcube/math/distance.h"
#include "ledcube/math/sine.h"

namespace ledcube {
namespace {

using Settings = internal::ShadowLettersSettings;

constexpr uint8_t kLetters{3u};
constexpr uint8_t kRowsOfAllLetters{kLetters * kLedsPerSide};
constexpr uint16_t kStepsPerLetter{Settings::kStaySteps + Settings::kTurnSteps};
static_assert(kStepsPerLetter <= UINT8_MAX, "a letter counted in a byte");

/*
 * The letters C, U and B, each from its lowest row up, the voxel at the left as
 * bit 0. Each voxel of a letter has to be lit by some voxel of the solid, so
 * each letter has a row and a column that are lit where the others need it.
 */
constexpr utl::array<uint8_t, kRowsOfAllLetters> kRows PROGMEM{
    {0xFEu, 0xFFu, 0x03u, 0x03u, 0x03u, 0x03u, 0xFFu, 0xFEu,
     0x7Eu, 0xFFu, 0xC3u, 0xC3u, 0xC3u, 0xC3u, 0xC3u, 0xC3u,
     0x7Fu, 0xFFu, 0xC3u, 0x7Fu, 0x7Fu, 0xC3u, 0xFFu, 0x7Fu}};

// A voxel of a letter: how far it is from the left, and from below.
struct LetterVoxel {
  uint8_t across;
  uint8_t up;
};

bool IsLitIn(uint8_t letter, LetterVoxel voxel) {
  utl::flash_span<uint8_t> const rows{kRows};
  auto const nth{static_cast<uint8_t>(letter % kLetters)};
  uint8_t const row{
      rows[static_cast<uint8_t>((nth * kLedsPerSide) + voxel.up)]};
  return utl::Bit<uint8_t>::ReadBit(row, voxel.across);
}

/*
 * Whether the solid that faces the front with `letter` fills `voxel`: where the
 * three letters, each drawn through the whole cube along an axis of its own,
 * overlap. The axes follow one another as the letters do, so that a third of a
 * turn about the diagonal brings the next letter to the front, upright.
 */
bool IsFilled(uint8_t letter, Voxel voxel) {
  return IsLitIn(letter, LetterVoxel{voxel.y, voxel.z}) &&
         IsLitIn(static_cast<uint8_t>(letter + 1u),
                 LetterVoxel{voxel.z, voxel.x}) &&
         IsLitIn(static_cast<uint8_t>(letter + 2u),
                 LetterVoxel{voxel.x, voxel.y});
}

// Distances are in 128ths of half a voxel.
constexpr uint8_t kWhole{128u};

/*
 * A turn about the diagonal: how much of each coordinate comes from itself,
 * from the axis after it and from the one after that, in the order x, y, z, x.
 * The three make up kWhole.
 */
struct Turn {
  int16_t same;
  int16_t next;
  int16_t after_next;
};

/*
 * The turn by `angle`: (1 - cos) / 3 less and plus sin / root of 3, a sine of
 * 127 for 1. The products are at most 254 * 43 and 127 * 149, within an int of
 * 16 bits (T-19).
 */
Turn TurnBy(uint8_t angle) {
  constexpr uint8_t kThirdParts{43u};
  constexpr uint8_t kRootParts{149u};
  constexpr int16_t kRootWhole{256};
  auto const third{static_cast<int16_t>(
      ((internal::kWavePeak - Cosine(angle)) * kThirdParts) / kWhole)};
  auto const root{
      static_cast<int16_t>((Sine(angle) * kRootParts) / kRootWhole)};
  auto const next{static_cast<int16_t>(third - root)};
  auto const after_next{static_cast<int16_t>(third + root)};
  auto const same{static_cast<int16_t>(kWhole - next - after_next)};
  return Turn{same, next, after_next};
}

// A place by its distances from the middle of the cube.
struct Place {
  int16_t x;
  int16_t y;
  int16_t z;
};

// Where `voxel` was before `turn`.
Place Before(Voxel voxel, Turn const& turn) {
  int8_t const x{internal::HalfVoxelsFromCenter(voxel.x)};
  int8_t const y{internal::HalfVoxelsFromCenter(voxel.y)};
  int8_t const z{internal::HalfVoxelsFromCenter(voxel.z)};
  return Place{static_cast<int16_t>((x * turn.same) + (y * turn.next) +
                                    (z * turn.after_next)),
               static_cast<int16_t>((y * turn.same) + (z * turn.next) +
                                    (x * turn.after_next)),
               static_cast<int16_t>((z * turn.same) + (x * turn.next) +
                                    (y * turn.after_next))};
}

// The coordinate of the voxel at `distance` from the middle; beyond the cube it
// is above 7.
uint8_t ToCoordinateAt(int16_t distance) {
  constexpr int16_t kPerVoxel{2 * kWhole};
  auto const from_the_edge{
      static_cast<int16_t>(distance + (kLedsPerSide * kWhole))};
  return (from_the_edge < 0) ? kLedsPerSide
                             : static_cast<uint8_t>(from_the_edge / kPerVoxel);
}

// The angle after `turned` steps of a turn, a third of 256 in all of them.
uint8_t AngleAfter(uint8_t turned) {
  constexpr uint16_t kFullTurn{256u};
  constexpr uint16_t kStepsOfAFullTurn{kLetters * Settings::kTurnSteps};
  return static_cast<uint8_t>((turned * kFullTurn) / kStepsOfAFullTurn);
}
static_assert(Settings::kTurnSteps <= (UINT8_MAX / kLetters),
              "a turn within 16 bits");

}  // namespace

ShadowLetters::ShadowLetters(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void ShadowLetters::Step() {
  step_++;
  if (step_ == kStepsPerLetter) {
    step_ = 0u;
    letter_ = static_cast<uint8_t>((letter_ + 1u) % kLetters);
  }
}

void ShadowLetters::Draw(Frame& frame) const {
  uint8_t const turned{
      (step_ <= Settings::kStaySteps)
          ? uint8_t{0u}
          : static_cast<uint8_t>(step_ - Settings::kStaySteps)};
  Turn const turn{TurnBy(AngleAfter(turned))};
  internal::WriteRows(frame, [this, &turn](Voxel start) {
    return internal::RowWhere([this, &turn, start](uint8_t x) {
      Place const place{Before(Voxel{x, start.y, start.z}, turn)};
      Voxel const voxel{ToCoordinateAt(place.x), ToCoordinateAt(place.y),
                        ToCoordinateAt(place.z)};
      return internal::IsInside(voxel) && IsFilled(letter_, voxel);
    });
  });
}

}  // namespace ledcube

// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/CellDivision.h"

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/progress.h"
#include "ledcube/graphics/rows.h"
#include "ledcube/math/distance.h"

namespace ledcube {
namespace {

using Settings = internal::CellDivisionSettings;
using internal::Movement;
using internal::OnTheWay;
using internal::Way;

constexpr Movement kGrow{0u, Settings::kGrowSteps};
constexpr Movement kIntoTwo{Settings::kGrowSteps + Settings::kWholeSteps,
                            Settings::kDivideSteps};
constexpr Movement kIntoFour{
    kIntoTwo.start + kIntoTwo.steps + Settings::kRestSteps,
    Settings::kDivideSteps};
constexpr Movement kIntoEight{
    kIntoFour.start + kIntoFour.steps + Settings::kRestSteps,
    Settings::kDivideSteps};
constexpr Movement kDriftApart{
    kIntoEight.start + kIntoEight.steps + Settings::kEightSteps,
    Settings::kDriftSteps};
constexpr uint8_t kStepsPerRound{kDriftApart.start + kDriftApart.steps +
                                 Settings::kDarkSteps};

// How far the cells are from the middle of the cube along an axis along which
// they have parted, and once they are out of the cube, in half voxels.
constexpr uint8_t kParted{5u};
constexpr uint8_t kGone{12u};

// The squares of the radii of one cell and of two, four and eight, in half
// voxels: the less, the more there are.
constexpr uint8_t kOne{36u};
constexpr uint8_t kTwo{16u};
constexpr uint8_t kFour{10u};
constexpr uint8_t kEight{8u};

// The square of the radius of a nucleus, and how much less than that of a cell
// the square of a distance is at most within its membrane.
constexpr uint8_t kNucleus{4u};
constexpr uint8_t kMembrane{16u};

// The cells, all alike and the same on both sides of the middle: how far they
// are from it along each axis, and the square of their radius.
struct Cells {
  Voxel apart;
  uint8_t squared_radius;
};

// The square of the radius of the cells at `step`.
uint8_t SquaredRadiusAt(uint8_t step) {
  if (step <= kIntoTwo.start) {
    return OnTheWay(Way{0u, kOne}, step, kGrow);
  }
  if (step <= kIntoFour.start) {
    return OnTheWay(Way{kOne, kTwo}, step, kIntoTwo);
  }
  if (step <= kIntoEight.start) {
    return OnTheWay(Way{kTwo, kFour}, step, kIntoFour);
  }
  return OnTheWay(Way{kFour, kEight}, step, kIntoEight);
}

Cells CellsAt(uint8_t step) {
  if (step > kDriftApart.start) {
    uint8_t const apart{OnTheWay(Way{kParted, kGone}, step, kDriftApart)};
    return Cells{Voxel{apart, apart, apart}, kEight};
  }
  constexpr Way kPart{0u, kParted};
  return Cells{
      Voxel{OnTheWay(kPart, step, kIntoTwo), OnTheWay(kPart, step, kIntoFour),
            OnTheWay(kPart, step, kIntoEight)},
      SquaredRadiusAt(step)};
}

// Along one axis: the coordinate of a voxel, and how far the cells are from the
// middle.
struct Aside {
  uint8_t coordinate;
  uint8_t apart;
};

// The square of the way along an axis from a voxel to the nearest cell: at most
// 11 * 11.
uint8_t SquaredWay(Aside aside) {
  int8_t const way{internal::HalfVoxelsFromCenter(aside.coordinate)};
  auto const from_the_middle{static_cast<int8_t>((way < 0) ? -way : way)};
  return internal::Squared(static_cast<int8_t>(from_the_middle - aside.apart));
}

bool IsLit(Voxel voxel, Cells const& cells) {
  auto const squared{
      static_cast<uint16_t>(SquaredWay(Aside{voxel.x, cells.apart.x}) +
                            SquaredWay(Aside{voxel.y, cells.apart.y}) +
                            SquaredWay(Aside{voxel.z, cells.apart.z}))};
  bool const is_nucleus{squared <= kNucleus};
  bool const is_membrane{(squared + kMembrane) >= cells.squared_radius};
  return (squared <= cells.squared_radius) && (is_nucleus || is_membrane);
}

}  // namespace

CellDivision::CellDivision(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void CellDivision::Step() {
  step_++;
  if (step_ == kStepsPerRound) {
    step_ = 0u;
  }
}

void CellDivision::Draw(Frame& frame) const {
  Cells const cells{CellsAt(step_)};
  internal::WriteRows(frame, [&cells](Voxel start) {
    return internal::RowWhere([&cells, start](uint8_t x) {
      return IsLit(Voxel{x, start.y, start.z}, cells);
    });
  });
}

}  // namespace ledcube

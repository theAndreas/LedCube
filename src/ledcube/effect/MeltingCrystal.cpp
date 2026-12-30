// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/MeltingCrystal.h"

#include <Utl.h>
#include <stdint.h>
#include <utl/bit.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/motion.h"
#include "ledcube/effect/random.h"
#include "ledcube/effect/way.h"
#include "ledcube/graphics/point.h"

namespace ledcube {
namespace {

using Settings = internal::MeltingCrystalSettings;
using internal::Atom;
using internal::kAtoms;
using internal::kAtomsPerRow;
using internal::kAxes;
using internal::Point;

constexpr uint8_t kZ{2u};

// The steps after which the first atom melts, boils, condenses and freezes, and
// the round ends; the others follow it one a step.
constexpr uint16_t kMelts{Settings::kStillSteps + Settings::kWarmSteps};
constexpr uint16_t kBoils{kMelts + kAtoms + Settings::kLiquidSteps};
constexpr uint16_t kCondenses{kBoils + kAtoms + Settings::kGasSteps};
constexpr uint16_t kFreezes{kCondenses + kAtoms + Settings::kLiquidSteps};
constexpr uint16_t kStepsPerRound{kFreezes + kAtoms + Settings::kFrozenSteps};
static_assert(Settings::kFrozenSteps >= kLastCoordinate,
              "the last atom is in its place before the next round");
static_assert(((kBoils - Settings::kStillSteps) * Settings::kTremblePerStep) <=
                  UINT8_MAX,
              "a chance in 256ths");

enum class State : uint8_t { kSolid, kLiquid, kGas };

// The state of the atom of number `index` at `step`: the crystal melts from the
// top, where the last one is, and freezes from the floor.
State StateOf(uint8_t index, uint16_t step) {
  bool const is_molten{step >= (kMelts + (kAtoms - 1u - index))};
  bool const is_frozen{step >= (kFreezes + index)};
  if (!is_molten || is_frozen) {
    return State::kSolid;
  }
  bool const is_gas{(step >= (kBoils + index)) &&
                    (step < (kCondenses + index))};
  return is_gas ? State::kGas : State::kLiquid;
}

// The place of the atom of number `index` in the crystal.
Point HomeOf(uint8_t index) {
  constexpr uint8_t kPitch{2u};
  constexpr uint8_t kAtomsPerLayer{kAtomsPerRow * kAtomsPerRow};
  auto const column{static_cast<uint8_t>(index % kAtomsPerRow)};
  auto const row{static_cast<uint8_t>((index / kAtomsPerRow) % kAtomsPerRow)};
  auto const layer{static_cast<uint8_t>(index / kAtomsPerLayer)};
  return Point{{static_cast<uint8_t>(column * kPitch),
                static_cast<uint8_t>(row * kPitch),
                static_cast<uint8_t>(layer * kPitch)}};
}

Voxel VoxelAt(Point const& point) {
  return Voxel{point[0u], point[1u], point[kZ]};
}

// The chance in 256ths that an atom of the crystal is out of its place at
// `step`.
uint8_t TrembleAt(uint16_t step) {
  bool const is_warm{(step > Settings::kStillSteps) && (step < kBoils)};
  return is_warm ? static_cast<uint8_t>((step - Settings::kStillSteps) *
                                        Settings::kTremblePerStep)
                 : uint8_t{0u};
}

// Moves `place` a voxel nearer to `home` along each axis; where it is there, it
// may tremble, a voxel up along an axis of chance.
void Settle(Point& place, Point const& home, uint8_t tremble) {
  constexpr uint32_t kChances{256u};
  bool const is_home{internal::IsSame(VoxelAt(place), VoxelAt(home))};
  if (is_home && (internal::DrawnBelow(kChances) < tremble)) {
    place[internal::DrawnBelow(kAxes)]++;
    return;
  }
  for (uint_fast8_t axis{0u}; axis < kAxes; axis++) {
    place[axis] = internal::Nearer(place[axis], home[axis]);
  }
}

// Lets an atom of the liquid fall onto it, or drift a voxel within it, where it
// does not run into a wall.
void Drift(Point& place) {
  if (place[kZ] >= Settings::kLiquidLayers) {
    place[kZ]--;
    return;
  }
  uint8_t const way{internal::DrawnBelow(internal::kWays)};
  Voxel const next{internal::NextOn(way, VoxelAt(place))};
  if (internal::IsInside(next) && (next.z < Settings::kLiquidLayers)) {
    place = internal::PointOf(next);
  }
}

// The steps in which an atom of the gas flies by a voxel along an axis, 2 or 3,
// by the sum of the numbers of the two, so that no two neighbours fly alike.
constexpr uint8_t StepsPerVoxel(uint8_t sum) {
  return static_cast<uint8_t>(2u + (sum % 2u));
}

// Moves `atom` a voxel on along `axis`, back from a wall.
void FlyAlong(Atom& atom, uint8_t axis) {
  uint8_t const at{atom.place[axis]};
  bool const was_up{utl::Bit<uint8_t>::ReadBit(atom.heading, axis)};
  bool const is_up{was_up ? (at < kLastCoordinate) : (at == 0u)};
  atom.heading = utl::Bit<uint8_t>::WriteBit(atom.heading, axis, is_up);
  atom.place[axis] = static_cast<uint8_t>(is_up ? (at + 1) : (at - 1));
}

void MoveOn(Atom& atom, uint8_t index, uint16_t step) {
  State const state{StateOf(index, step)};
  if (state == State::kSolid) {
    Settle(atom.place, HomeOf(index), TrembleAt(step));
    return;
  }
  if (state == State::kLiquid) {
    Drift(atom.place);
    return;
  }
  for (uint8_t axis{0u}; axis < kAxes; axis++) {
    uint8_t const steps{StepsPerVoxel(static_cast<uint8_t>(index + axis))};
    if (((step + index) % steps) == 0u) {
      FlyAlong(atom, axis);
    }
  }
}

}  // namespace

MeltingCrystal::MeltingCrystal(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void MeltingCrystal::Step() {
  constexpr uint8_t kHeadings{8u};
  bool const is_first{step_ == 0u};
  step_ = static_cast<uint16_t>((step_ % kStepsPerRound) + 1u);
  for (uint8_t i{0u}; i < kAtoms; i++) {
    if (is_first) {
      atoms_[i] = Atom{HomeOf(i), static_cast<uint8_t>(i % kHeadings)};
    } else {
      MoveOn(atoms_[i], i, step_);
    }
  }
}

void MeltingCrystal::Draw(Frame& frame) const {
  frame.ClearVoxels();
  if (step_ == 0u) {
    return;
  }
  for (Atom const& atom : atoms_) {
    internal::Light(frame, atom.place, true);
  }
}

}  // namespace ledcube

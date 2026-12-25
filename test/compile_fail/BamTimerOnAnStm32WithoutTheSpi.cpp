// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// A level per voxel on an STM32 with the pins written one by one: the shift of
// a plane takes longer than the shortest slice, so the levels would merge.
//
// Expected: on an STM32 it needs LEDCUBE_USE_SPI

#include "ledcube/LedCube.h"
#include "ledcube/hardware/BamTimer.h"
#include "ledcube/platform/stm32/Stm32BamCycles.h"
#include "ledcube/platform/stm32/Stm32LayerClock.h"

void Case() {
  using Timer = ledcube::BamTimer<1, ledcube::internal::Stm32LayerClock<1>,
                                  ledcube::internal::Stm32BamCycles>;
  ledcube::LedCube<11, 13, 10, Timer> cube;
  cube.Begin();
}

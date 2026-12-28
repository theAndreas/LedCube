// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Snakes.h"

#include <stdint.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/Snake.h"
#include "ledcube/effect/corner.h"
#include "ledcube/effect/random.h"
#include "ledcube/effect/way.h"

namespace ledcube {
namespace {

using Settings = internal::SnakesSettings;

void DrawSnakes(Frame& frame, internal::SnakePack const& snakes) {
  for (internal::CrawlingSnake const& snake : snakes) {
    internal::DrawSnake(frame, snake.body);
  }
}

}  // namespace

namespace internal {

SnakePack SnakesInTheirCorners() {
  SnakePack snakes{};
  for (uint_fast8_t index{0u}; index < kSnakes; index++) {
    // The corners 0, 3 and 6, of which no two lie on one edge.
    auto const number{static_cast<uint8_t>(index * 3u)};
    Voxel const corner{CornerVoxel(number)};
    for (Voxel& voxel : snakes[index].body) {
      voxel = corner;
    }
  }
  return snakes;
}

void Crawl(SnakePack& snakes, uint8_t index) {
  Frame taken;
  DrawSnakes(taken, snakes);
  auto const is_free{[&taken](Voxel voxel) {
    return IsInside(voxel) && (taken.GetVoxel(voxel.x, voxel.y, voxel.z) == 0u);
  }};
  CrawlingSnake& snake{snakes[index]};
  Voxel const head{snake.body[0u]};
  bool const turns{DrawnBelow(Settings::kTurnsOneIn) == 0u};
  if (turns || !is_free(NextOn(snake.way, head))) {
    uint8_t const way{FirstFreeWay(DrawnBelow(kWays), head, is_free)};
    if (way == kWays) {
      snake.body = MovedTo(head, snake.body);
      return;
    }
    snake.way = way;
  }
  snake.body = MovedTo(NextOn(snake.way, head), snake.body);
}

}  // namespace internal

Snakes::Snakes(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void Snakes::Step() {
  for (uint_fast8_t index{0u}; index < internal::kSnakes; index++) {
    internal::Crawl(snakes_, static_cast<uint8_t>(index));
  }
}

void Snakes::Draw(Frame& frame) const {
  frame.ClearVoxels();
  DrawSnakes(frame, snakes_);
}

}  // namespace ledcube

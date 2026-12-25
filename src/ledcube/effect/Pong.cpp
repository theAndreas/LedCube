// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ledcube/effect/Pong.h"

#include <Utl.h>
#include <stdint.h>
#include <utl/attributes.h>

#include "ledcube/Frame.h"
#include "ledcube/effect/motion.h"
#include "ledcube/effect/random.h"
#include "ledcube/graphics/draw.h"

namespace ledcube {
namespace {

using Settings = internal::PongSettings;
using internal::kQuartersPerVoxel;

// The ball's farthest place along x and z, at the face of 7.
constexpr uint8_t kMostQuarters{kLastCoordinate * kQuartersPerVoxel};
// It flies along y between the voxels beside the paddles, 1 and 6, counted
// from the one beside the left paddle.
constexpr uint8_t kBesideLeftVoxel{1u};
constexpr uint8_t kAcross{(kLastCoordinate - 2u) * kQuartersPerVoxel};
// It is served from the middle along each axis.
constexpr uint8_t kMiddle{kMostQuarters / 2u};
constexpr uint8_t kMiddleAcross{kAcross / 2u};
static_assert(Settings::kSpeedAcross <= kMiddleAcross,
              "a ball that flies within the way between the paddles");
static_assert(Settings::kFollowsWithin <= kAcross,
              "a paddle that follows a ball within the way between them");

constexpr uint8_t kPaddleReach{Settings::kPaddleSide - 1u};
// The corner of a paddle at the face's edge of 7, and the voxels from its
// corner to its middle.
constexpr uint8_t kLastCorner{kLedsPerSide - Settings::kPaddleSide};
constexpr uint8_t kToMiddle{kPaddleReach / 2u};

constexpr uint8_t kFlashSteps{2u * Settings::kFlashes *
                              Settings::kStepsPerFlashHalf};
constexpr uint32_t kFaces{2u};

/*
 * The voxel of `motion`, a place half between two rounded the way it moves,
 * so that the ball shows as many steps at each voxel, beside a paddle as
 * between them.
 */
uint8_t ShownAt(internal::Motion motion) {
  uint8_t const voxel{internal::ToVoxel(motion.quarters)};
  bool const half{(motion.quarters % kQuartersPerVoxel) ==
                  (kQuartersPerVoxel / 2u)};
  bool const back{half && (motion.speed < 0)};
  return back ? static_cast<uint8_t>(voxel - 1u) : voxel;
}

// The corner of a paddle along one axis that centres it on `ball`, as far as
// the face lets it.
uint8_t CentredOn(uint8_t ball) {
  if (ball <= kToMiddle) {
    return 0u;
  }
  auto const corner{static_cast<uint_fast8_t>(ball - kToMiddle)};
  return (corner < kLastCorner) ? static_cast<uint8_t>(corner) : kLastCorner;
}

// A voxel toward where a corner should be, `difference` on: 1 on, 1 back, or
// none.
int_fast8_t Toward(int_fast16_t difference) {
  if (difference > 0) {
    return 1;
  }
  if (difference < 0) {
    return -1;
  }
  return 0;
}

// The corner along one axis a voxel nearer to `centred`, where it centres the
// paddle on the ball.
uint8_t Nearer(uint8_t corner, int_fast16_t centred) {
  auto const difference{static_cast<int_fast16_t>(centred - corner)};
  return static_cast<uint8_t>(corner + Toward(difference));
}

void DrawPaddle(Frame& frame, internal::Paddle paddle, uint8_t y) {
  Voxel const corner{paddle.x, y, paddle.z};
  Voxel const opposite{static_cast<uint8_t>(paddle.x + kPaddleReach), y,
                       static_cast<uint8_t>(paddle.z + kPaddleReach)};
  // Cannot fail: both corners lie within the face, and the style is named.
  utl::Discard(DrawBox(frame, corner, opposite, BoxStyle::kFilled));
}

}  // namespace

namespace internal {

bool Covers(Paddle paddle, FacePlace place) {
  bool const along_x{(place.x >= paddle.x) &&
                     (place.x <= (paddle.x + kPaddleReach))};
  bool const along_z{(place.z >= paddle.z) &&
                     (place.z <= (paddle.z + kPaddleReach))};
  return along_x && along_z;
}

Paddle Follow(Paddle paddle, FacePlace ball) {
  return Paddle{Nearer(paddle.x, CentredOn(ball.x)),
                Nearer(paddle.z, CentredOn(ball.z))};
}

int8_t SidewaysOfChance() {
  constexpr uint32_t kSpeeds{(2u * PongSettings::kMostSideways) + 1u};
  auto const drawn{static_cast<int_fast16_t>(EffectRandom().Below(kSpeeds))};
  return static_cast<int8_t>(drawn - PongSettings::kMostSideways);
}

}  // namespace internal

Pong::Pong(uint16_t milliseconds_per_step)
    : milliseconds_per_step_{milliseconds_per_step} {}

void Pong::Step() {
  if (!started_) {
    Begin();
    return;
  }
  if (IsDone()) {
    return;  // Stays as it ended
  }
  if (flash_ > 0u) {
    Flash();
    return;
  }
  MovePaddles();
  internal::MoveAndBounce(x_, kMostQuarters);
  internal::MoveAndBounce(z_, kMostQuarters);
  FlyAcross();
}

void Pong::Draw(Frame& frame) const {
  frame.ClearVoxels();
  if (!started_) {
    return;
  }
  DrawPaddle(frame, left_, 0u);
  DrawPaddle(frame, right_, kLastCoordinate);
  if (flash_ > 0u) {
    auto const elapsed{static_cast<uint_fast8_t>(kFlashSteps - flash_)};
    bool const lit{((elapsed / Settings::kStepsPerFlashHalf) % 2u) == 0u};
    if (lit) {
      uint8_t const face{flash_right_ ? kLastCoordinate : uint8_t{0u}};
      // Cannot fail: the face lies within the cube.
      utl::Discard(frame.SetPlane(Plane{Axis::kY, face}));
    }
    return;
  }
  if (!IsDone()) {
    frame.SetVoxel(ShownAt(x_),
                   static_cast<uint8_t>(kBesideLeftVoxel + ShownAt(y_)),
                   ShownAt(z_));
  }
}

bool Pong::IsDone() const {
  return (misses_ == Settings::kMisses) && (flash_ == 0u);
}

// The paddles centred on the middle, and the first ball served.
void Pong::Begin() {
  internal::Paddle const centred{CentredOn(kLedsPerSide / 2u),
                                 CentredOn(kLedsPerSide / 2u)};
  left_ = centred;
  right_ = centred;
  Serve();
  started_ = true;
}

// A step of the flashes of a miss; after the last, the next ball, if any.
void Pong::Flash() {
  flash_--;
  if ((flash_ == 0u) && (misses_ < Settings::kMisses)) {
    Serve();
  }
}

// The paddle the ball flies toward follows it once it is near.
void Pong::MovePaddles() {
  bool const near_left{(y_.speed < 0) &&
                       (y_.quarters <= Settings::kFollowsWithin)};
  bool const near_right{(y_.speed > 0) &&
                        (y_.quarters >= (kAcross - Settings::kFollowsWithin))};
  if (near_left) {
    left_ = internal::Follow(left_, BallOnFace());
  }
  if (near_right) {
    right_ = internal::Follow(right_, BallOnFace());
  }
}

// From the middle, toward a face of chance, at sideways speeds of chance.
void Pong::Serve() {
  bool const to_the_right{internal::EffectRandom().Below(kFaces) == 0u};
  auto const across{static_cast<int8_t>(Settings::kSpeedAcross)};
  x_ = internal::Motion{kMiddle, internal::SidewaysOfChance()};
  y_ = internal::Motion{kMiddleAcross,
                        to_the_right ? across : static_cast<int8_t>(-across)};
  z_ = internal::Motion{kMiddle, internal::SidewaysOfChance()};
}

/*
 * The ball flies on toward a paddle; where it would pass the voxel beside
 * it, the paddle sends it back if it covers the ball, at sideways speeds of
 * chance anew, or misses it, and its face flashes.
 */
void Pong::FlyAcross() {
  auto const next{static_cast<int_fast16_t>(y_.quarters + y_.speed)};
  bool const at_left{next < 0};
  bool const at_right{next > kAcross};
  if (!at_left && !at_right) {
    y_.quarters = static_cast<uint8_t>(next);
    return;
  }
  internal::Paddle const paddle{at_right ? right_ : left_};
  if (internal::Covers(paddle, BallOnFace())) {
    internal::MoveAndBounce(y_, kAcross);
    x_.speed = internal::SidewaysOfChance();
    z_.speed = internal::SidewaysOfChance();
    return;
  }
  misses_++;
  flash_ = kFlashSteps;
  flash_right_ = at_right;
}

// The voxel of the ball along x and z.
internal::FacePlace Pong::BallOnFace() const {
  return internal::FacePlace{ShownAt(x_), ShownAt(z_)};
}

}  // namespace ledcube

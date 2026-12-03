// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Player, which plays one animation at a time on the cube.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_PLAYER_H_
#define LEDCUBE_SRC_LEDCUBE_PLAYER_H_

#include <Utl.h>
#include <stdint.h>
#include <utl/reference_wrapper.h>
#include <utl/variant.h>

#include "ledcube/Animation.h"
#include "ledcube/Error.h"
#include "ledcube/Frame.h"
#include "ledcube/attributes.h"

namespace ledcube {

/*! \cond */
namespace internal {

// Ticks the animation a variant holds; false where it holds none.
struct TickAnimation {
  uint32_t elapsed;

  bool operator()(utl::monostate& /*none*/) const { return false; }
  template <typename Animation>
  bool operator()(Animation& animation) const {
    animation.Tick(elapsed);
    return true;
  }
};

// Draws the animation a variant holds on `frame`; nothing where it holds
// none.
struct DrawAnimation {
  utl::reference_wrapper<Frame> frame;

  void operator()(utl::monostate const& /*none*/) const {}
  template <typename Animation>
  void operator()(Animation const& animation) const {
    animation.Draw(frame.get());
  }
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief Plays one of `Animations` at a time on the cube: ticks it with the
 *        time and draws it on the next frame.
 *
 * It holds the animation it plays in place, so that on the AVR it takes the
 * RAM of the largest of `Animations` and 6 bytes more, for which it plays
 * and the time it started at; not the sum of them all, and no heap. An
 * animation is a type of its own, as Animation.h says, so that a call of it is
 * no virtual one.
 *
 * \code{.cpp}
 * ledcube::Player<Rain, Wave> player;
 *
 * void setup() {
 *   // ... cube.Begin(), cube.Start() and Timer1, as the README shows
 *   player.Start<Rain>();
 * }
 *
 * void loop() {
 *   // kWrongState while the frame drawn before waits to be shown: it is
 *   // drawn again at the next call, with the time then.
 *   ledcube::Discard(player.Update(cube, millis()));
 * }
 * \endcode
 *
 * \tparam Animations The animations it can play, each a type of its own, which
 *                    it refuses when compiling unless each has Tick() and
 *                    Draw() as Animation.h says.
 */
template <typename... Animations>
class Player {
 public:
  /*!
   * \brief Starts the animation of type `Animation`, made of `args`, in place
   *        of the one it plays.
   *
   * Its time starts at the next Update(), at 0.
   *
   * \tparam Animation One of `Animations`; any other stops the build.
   * \param[in] args What its constructor takes.
   */
  template <typename Animation, typename... Args>
  void Start(Args&&... args) {
    animation_.template emplace<Animation>(static_cast<Args&&>(args)...);
    timed_ = false;
  }

  /*! \brief Stops the animation it plays: from then on, Update() draws none. */
  void Stop() { animation_.template emplace<utl::monostate>(); }

  /*!
   * \brief Ticks the animation it plays with the time since it started, and
   *        draws it on the cube's next frame, which it marks ready.
   *
   * Called often, from `loop()`, with a millisecond clock, as `millis()`: a
   * frame is drawn as often as the cube shows one, at most each 10 ms. While
   * the frame drawn before waits to be shown, it ticks the animation but
   * draws nothing. Does nothing before Start() or after Stop().
   *
   * \tparam Cube A LedCube.
   * \param[in,out] cube The cube to draw on.
   * \param[in] now The time, in milliseconds; across its overflow, the time
   *                since the start is counted right, up to 49 days.
   * \return Error::kNone, also when it plays nothing, or Error::kWrongState
   *         while the frame drawn before waits to be shown, or the cube does
   *         not run.
   */
  template <typename Cube>
  LEDCUBE_NODISCARD Error Update(Cube& cube, uint32_t now) {
    if (!timed_) {
      started_ = now;
      timed_ = true;
    }
    // As a difference, which holds across the clock's overflow (H-2).
    uint32_t const elapsed{now - started_};
    bool const playing{animation_.visit(internal::TickAnimation{elapsed})};
    if (!playing) {
      return Error::kNone;
    }
    Variant const& animation{animation_};
    Error const drawn{cube.Draw([&animation](Frame& frame) {
      animation.visit(internal::DrawAnimation{frame});
    })};
    if (drawn != Error::kNone) {
      return drawn;
    }
    return cube.SetNextFrameReady();
  }

 private:
  static_assert(internal::AreAnimations<Animations...>::kValue,
                "Player: each animation has Tick(uint32_t) and Draw(Frame&) "
                "const");

  // monostate first: none, before Start() and after Stop().
  using Variant = utl::variant<utl::monostate, Animations...>;

  Variant animation_{};
  uint32_t started_{0u};
  // Whether started_ holds the time of the first Update() since Start().
  bool timed_{false};
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_PLAYER_H_

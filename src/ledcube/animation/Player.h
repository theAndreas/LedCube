// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief Player, which plays one animation at a time on the cube.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_ANIMATION_PLAYER_H_
#define LEDCUBE_SRC_LEDCUBE_ANIMATION_PLAYER_H_

#include <Utl.h>
#include <stddef.h>
#include <stdint.h>
#include <utl/reference_wrapper.h>
#include <utl/status.h>
#include <utl/variant.h>

#include "ledcube/Error.h"
#include "ledcube/Frame.h"
#include "ledcube/animation/Animation.h"
#include "ledcube/animation/traits.h"
#include "ledcube/attributes.h"
#include "ledcube/picture/Picture.h"

namespace ledcube {

/*! \cond */
namespace internal {

// Steps the animation a variant holds; nothing where it holds none.
struct StepAnimation {
  void operator()(utl::monostate& /*none*/) const {}
  template <typename Animation>
  void operator()(Animation& animation) const {
    animation.Step();
  }
};

// Whether the animation a variant holds is done; true where it holds none,
// as nothing is left to play.
struct IsDoneOf {
  bool operator()(utl::monostate const& /*none*/) const { return true; }
  template <typename Animation>
  bool operator()(Animation const& animation) const {
    return animation.IsDone();
  }
};

// The time of a step of the animation a variant holds; 0 where it holds
// none, which no step is made of.
struct StepTimeOf {
  uint16_t operator()(utl::monostate const& /*none*/) const { return 0u; }
  template <typename Animation>
  uint16_t operator()(Animation const& animation) const {
    return animation.GetMillisecondsPerStep();
  }
};

/*
 * Makes the alternative of Variant at `index`, one of Index to Last, by its
 * default constructor: a comparison for each alternative but the last, which
 * is taken without one, as `index` lies within them.
 */
template <typename Variant, size_t Index, size_t Last,
          bool IsLast = (Index == Last)>
struct EmplaceAt {
  static void In(Variant& variant, size_t index) {
    if (index == Index) {
      variant.template emplace<Index>();
    } else {
      EmplaceAt<Variant, Index + 1u, Last>::In(variant, index);
    }
  }
};

template <typename Variant, size_t Index, size_t Last>
struct EmplaceAt<Variant, Index, Last, true> {
  static void In(Variant& variant, size_t /*index*/) {
    variant.template emplace<Index>();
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

/*
 * Draws `animation` on `picture`: by its Draw() of a picture where it has one,
 * else by its Draw() of a frame, laid at the full level.
 */
template <typename Animation, bool = HasPictureDraw<Animation>::kValue>
struct PictureDrawOf {
  static void Draw(Animation const& animation, Picture& picture) {
    animation.Draw(picture);
  }
};

template <typename Animation>
struct PictureDrawOf<Animation, false> {
  static void Draw(Animation const& animation, Picture& picture) {
    DrawOneBit(picture, [&animation](Frame& frame) { animation.Draw(frame); });
  }
};

// Draws the animation a variant holds on `picture`; nothing where it holds
// none.
struct DrawAnimationOnPicture {
  utl::reference_wrapper<Picture> picture;

  void operator()(utl::monostate const& /*none*/) const {}
  template <typename Animation>
  void operator()(Animation const& animation) const {
    PictureDrawOf<Animation>::Draw(animation, picture.get());
  }
};

/*
 * What a Player gives the cube to draw with: the animation a variant holds,
 * on the image the cube lends, a frame or a picture.
 */
template <typename Variant>
struct DrawPlayed {
  utl::reference_wrapper<Variant const> animation;

  void operator()(Frame& frame) const {
    animation.get().visit(DrawAnimation{frame});
  }
  void operator()(Picture& picture) const {
    animation.get().visit(DrawAnimationOnPicture{picture});
  }
};

}  // namespace internal
/*! \endcond */

/*!
 * \brief Plays one of `Animations` at a time on the cube: steps it in its time
 *        and draws it on the next frame.
 *
 * It holds the animation it plays in place, so that on the AVR it takes the
 * RAM of the largest of `Animations` and 6 bytes more; not the sum of them
 * all, and no heap. An animation is a type of its own, as Animation.h says, so
 * that a call of it is no virtual one. On a cube that shows a Picture, as with
 * Atmega328pTimer1Bam, an animation that has a Draw() of a picture draws at its
 * levels, and one that has not is laid at the full level.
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
 *                    it refuses when compiling unless each has Step(), Draw(),
 *                    IsDone() and GetMillisecondsPerStep() as Animation.h says.
 */
template <typename... Animations>
class Player {
 public:
  /*!
   * \brief Starts the animation of type `Animation`, made of `args`, in place
   *        of the one it plays.
   *
   * \tparam Animation One of `Animations`; any other stops the build.
   * \param[in] args What its constructor takes.
   */
  template <typename Animation, typename... Args>
  void Start(Args&&... args) {
    animation_.template emplace<Animation>(static_cast<Args&&>(args)...);
    timed_ = false;
  }

  /*!
   * \brief Starts the animation at `index` among `Animations`, made by its
   *        default constructor, in place of the one it plays.
   *
   * For a playlist, which knows the animation by its index only when it
   * runs.
   *
   * \param[in] index Its position among `Animations`, from 0.
   * \return Ok, or Error::kOutOfRange, the animation it plays left as it was,
   *         if `index` lies beyond `Animations`.
   * \pre Each of `Animations` has a default constructor; the build stops where
   *      StartAt() is called otherwise.
   */
  LEDCUBE_NODISCARD utl::Status StartAt(uint8_t index) {
    static_assert(
        internal::AllOf<internal::IsDefaultConstructible,
                        Animations...>::kValue,
        "Player: StartAt() makes each animation by its default constructor");
    if (index >= sizeof...(Animations)) {
      return Error::kOutOfRange;
    }
    // Its index in the variant is one more, after the monostate.
    internal::EmplaceAt<Variant, 1u, sizeof...(Animations)>::In(
        animation_, static_cast<size_t>(index) + 1u);
    timed_ = false;
    return utl::Status::Ok();
  }

  /*!
   * \brief Returns whether the animation it plays is done, or it plays none.
   *
   * \return True once the animation's IsDone(), and before Start() and after
   *         Stop(), as nothing is left to play.
   */
  bool IsDone() const { return animation_.visit(internal::IsDoneOf{}); }

  /*!
   * \brief Draws the animation it plays on `frame`, as it is, with no step.
   *
   * For a frame of the sketch's, as a Playlist's transition draws the next
   * picture on; Update() draws on the cube's. Draws nothing before Start()
   * or after Stop().
   *
   * \param[in,out] frame The frame to draw on.
   */
  void Draw(Frame& frame) const {
    animation_.visit(internal::DrawAnimation{frame});
  }

  /*! \brief Stops the animation it plays: from then on, Update() draws none. */
  void Stop() { animation_.template emplace<utl::monostate>(); }

  /*!
   * \brief Steps the animation it plays once the time of a step has passed, and
   *        draws it on the cube's next frame, which it marks ready.
   *
   * Called often, from `loop()`, with a millisecond clock, as `millis()`. The
   * first call after a Start() makes no step; after it, a call makes one
   * step at most, each GetMillisecondsPerStep() after the one before, or at
   * each call where that is 0. A call at which more than one step is due
   * makes one, and counts the next from itself: the animation runs slower
   * then, rather than all at once. An animation that IsDone() makes no step and
   * stays as it is. A frame is drawn as often as the cube shows one, at most
   * each 10 ms; while the frame drawn before waits to be shown, it steps the
   * animation but draws nothing. Does nothing before Start() or after Stop().
   *
   * \tparam Cube A LedCube.
   * \param[in,out] cube The cube to draw on.
   * \param[in] now The time, in milliseconds; across its overflow, the time of
   *                a step is counted right.
   * \return Ok, also when it plays nothing, or Error::kWrongState while the
   *         frame drawn before waits to be shown, or the cube does not run.
   */
  template <typename Cube>
  LEDCUBE_NODISCARD utl::Status Update(Cube& cube, uint32_t now) {
    if (IsPlayingNone()) {
      return utl::Status::Ok();
    }
    if (timed_) {
      StepIfDue(now);
    } else {
      last_step_ = now;
      timed_ = true;
    }
    utl::Status const drawn{
        cube.Draw(internal::DrawPlayed<Variant>{animation_})};
    if (!drawn.IsOk()) {
      return drawn;
    }
    return cube.SetNextFrameReady();
  }

 private:
  static_assert(internal::AllOf<internal::IsAnimation, Animations...>::kValue,
                "Player: each animation has Step(), Draw(Frame&) const, "
                "IsDone() const and GetMillisecondsPerStep() const");

  bool IsPlayingNone() const {
    return animation_.template holds_alternative<utl::monostate>();
  }

  /*
   * Steps the animation once the time of a step has passed since the last,
   * as a difference, which holds across the clock's overflow (H-2); from a
   * call at which more than one step is due, the next is counted from `now`.
   */
  void StepIfDue(uint32_t now) {
    uint16_t const step_time{animation_.visit(internal::StepTimeOf{})};
    bool const due{(now - last_step_) >= step_time};
    if (due && !IsDone()) {
      animation_.visit(internal::StepAnimation{});
      last_step_ += step_time;
      bool const late{(now - last_step_) >= step_time};
      if (late) {
        last_step_ = now;
      }
    }
  }

  // `monostate` first: none, before Start() and after Stop().
  using Variant = utl::variant<utl::monostate, Animations...>;

  Variant animation_{};
  // The time of the last step, or of the first Update() since Start().
  uint32_t last_step_{0u};
  // Whether last_step_ holds a time since Start().
  bool timed_{false};
};

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_ANIMATION_PLAYER_H_

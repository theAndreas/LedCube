// Copyright 2017 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief LedCube, which drives an 8x8x8 LED cube through 74HC595 shift
 *        registers.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_LEDCUBE_H_
#define LEDCUBE_SRC_LEDCUBE_LEDCUBE_H_

#include <Utl.h>
#include <stdint.h>
#include <utl/status.h>

#include "ledcube/Error.h"
#include "ledcube/Frame.h"  // IWYU pragma: export
#include "ledcube/Images.h"
#include "ledcube/attributes.h"
#include "ledcube/hardware/ShiftRegisterChain.h"  // IWYU pragma: export
#include "ledcube/hardware/brightness.h"          // IWYU pragma: export
#include "ledcube/hardware/layer_callbacks.h"
#include "ledcube/picture/Picture.h"

namespace ledcube {

/*! \brief The layers of the cube, one above the other. */
constexpr uint8_t kLayers{kLedsPerSide};

namespace internal {

/*
 * The timer of a LedCube that does not dim: Update() shows each layer at once,
 * and a cube has no code of the other levels, as the level is known when
 * compiling.
 */
struct NoDimming {
  static constexpr bool kDims{false};
  using Image = Frame;
  // No timer to set up, start or stop: the sketch calls Update().
  static void Begin(LayerCallbacks /*callbacks*/) {}
  static utl::Status Start() { return utl::Status::Ok(); }
  static void Stop() {}
  static constexpr uint8_t Brightness() { return kMaxBrightness; }
  template <typename Chain>
  static void Show(uint8_t /*level*/) {
    Chain::Show();
  }
  static constexpr bool LayerWaiting() { return false; }
  static void SetLayerWaiting(bool /*waiting*/) {}
};

// Draw() prefers a drawing on the image itself, then one of one bit on a
// picture.
struct OneBit {};
struct OnTheImage : OneBit {};

}  // namespace internal

/*! \brief The state of a LedCube, which Begin(), Start() and Stop() change. */
enum class CubeState : uint8_t {
  kNone,    /*!< Made, Begin() not called yet. */
  kInit,    /*!< In Begin(). */
  kReady,   /*!< After Begin(): ready to Start(). */
  kRunning, /*!< After Start(): Update() shows the frame. */
  kStopped  /*!< After Stop(): Update() shows nothing. */
};

/*!
 * \brief Drives an 8x8x8 LED cube through a chain of 74HC595 shift registers.
 *
 * It holds two frames: the one it shows, a layer at each Update(), and the
 * next one, which a sketch draws on in Draw() and marks ready with
 * SetNextFrameReady(). The pins are known when compiling, so that on the AVR
 * each write to them is a write to the port register, not a call of the core's
 * `digitalWrite()`.
 *
 * \code{.cpp}
 * ledcube::LedCube<11, 13, 10> cube;  // data, clock, storage
 * \endcode
 *
 * \tparam DataPin The pin at the serial input (SER) of the first 74HC595.
 * \tparam ClockPin The pin at the shift clock (SRCLK) of every 74HC595.
 * \tparam StoragePin The pin at the storage clock (RCLK) of every 74HC595.
 * \tparam Timer The timer that calls Update() and Light() from Start() on, and
 *               that the cube dims through, for SetBrightness(), as Timer<1>,
 *               or OeTimer<1, 9> for a cube with a pin at OE, or BamTimer<1>
 *               for a level per voxel, or OeBamTimer<1, 9> for both. None by
 *               default: then the sketch calls Update(), and the cube shows
 *               each layer at the full brightness.
 */
template <uint8_t DataPin, uint8_t ClockPin, uint8_t StoragePin,
          typename Timer = internal::NoDimming>
class LedCube {
 private:
  using Chain =
      ledcube::internal::ShiftRegisterChain<DataPin, ClockPin, StoragePin>;
  using Frame = ledcube::Frame;
  using Image = typename Timer::Image;

  static constexpr uint8_t kMaxRefreshes{0xFFu};

  /*
   * Update() may run in a timer's interrupt and the rest in the sketch: what
   * both write, or one writes and the other reads, is volatile, a byte, which
   * the AVR reads and writes at once (coding-style.md H-6). The images are not:
   * the sketch draws the next one only while next_frame_ready_ is false, and
   * the interrupts swap and copy only while it is true, so that the flag hands
   * them over, and __atomic_signal_fence() keeps the compiler to that order, as
   * Utl's spsc_queue does.
   */
  uint8_t volatile current_layer_{0u};
  CubeState volatile state_{CubeState::kNone};
  internal::Images<Image> images_{};
  bool volatile next_frame_ready_{false};
  // The refreshes a frame is shown at least, as SetFrameDuration() sets them.
  uint8_t volatile frame_duration_{0u};
  // The refreshes the shown frame has had, up to kMaxRefreshes; Update()
  // alone counts them.
  uint8_t refreshes_shown_{0u};

  utl::Status PendingStatus() {
    return next_frame_ready() ? utl::Status{Error::kWrongState}
                              : utl::Status::Ok();
  }

  void EndRefresh();
  void HandBackNextImage();

  /*
   * The cube the timer's interrupts drive: the one Begin() was called on last,
   * as a timer drives one cube. AtmegaTimer calls a function of no arguments,
   * so these reach the cube through it.
   */
  static LedCube*& Driven() {
    // A false finding: nullptr is a constant initialization, which the check
    // cannot tell of a type of the template (S-1).
    // NOLINTNEXTLINE(bugprone-dynamic-static-initializers)
    static LedCube* driven{nullptr};
    return driven;
  }
  static void UpdateDriven() { Driven()->Update(); }
  static void LightDriven() { Driven()->Light(); }

  // A drawing on the image itself, a frame or a picture.
  template <typename Drawing>
  static auto DrawOn(Image& image, Drawing const& drawing,
                     internal::OnTheImage /*preferred*/)
      -> decltype(drawing(image)) {
    return drawing(image);
  }

  // A drawing of one bit on a picture, laid at the full level.
  template <typename Drawing>
  static void DrawOn(Picture& picture, Drawing const& drawing,
                     internal::OneBit /*fallback*/) {
    internal::DrawOneBit(picture, drawing);
  }

 public:
  /*!
   * \brief Returns the layer that Update() shows next.
   *
   * \return The layer, 0 to 7; 8 after Update() showed the top layer, until the
   *         next Update() starts over at 0.
   */
  uint8_t current_layer() { return current_layer_; }

  /*! \brief Returns the state, as Begin(), Start() and Stop() set it. */
  CubeState state() { return state_; }

  /*!
   * \brief Returns whether the next frame is marked ready, until it is shown
   *        and the one after it starts as its copy.
   *
   * While it is, Update() may swap the frames at any time, as from a timer's
   * interrupt: a sketch draws the next frame only once this is false.
   */
  bool next_frame_ready() {
    bool const ready{next_frame_ready_};
    // What Update() copied into the next frame is there once the flag says so.
    __atomic_signal_fence(__ATOMIC_ACQUIRE);
    return ready;
  }

  /*!
   * \brief Calls `drawing` with the next frame or picture, to draw on, unless
   *        one waits to be shown.
   *
   * The next frame starts as a copy of the one shown. Within `drawing` it is
   * the sketch's alone, so that the unchecked functions of Frame, those
   * without `At`, need no check of their own:
   *
   * \code{.cpp}
   * utl::Status const drawn{cube.Draw([](ledcube::Frame& frame) {
   *   frame.SetVoxel(3, 4, 7);
   *   frame.SetPlane(ledcube::Plane{ledcube::Axis::kZ, 0});
   * })};
   * ledcube::Discard(cube.SetNextFrameReady());  // drawn: show it
   * \endcode
   *
   * With BamTimer or OeBamTimer the cube shows a
   * Picture, and `drawing` takes a `Picture&` to draw at a level per voxel, or
   * a `Frame&` as above: then it is given the voxels lit at any level, and what
   * it leaves lit is shown at the full level, the rest dark. That takes 128
   * bytes of the stack while it runs.
   *
   * \code{.cpp}
   * utl::Status const drawn{cube.Draw([](ledcube::Picture& picture) {
   *   picture.SetVoxel(3, 4, 7, ledcube::Pen{2});
   * })};
   * \endcode
   *
   * \tparam Drawing A function, or a lambda, that takes a `Frame&`, or with a
   *                 timer that shows pictures a `Picture&`.
   * \param[in] drawing What draws the frame; called once, or not at all.
   * \return Ok, or Error::kWrongState while next_frame_ready(), without calling
   *         `drawing`.
   * \warning The frame is the next one while `drawing` runs, not after: a
   *          reference kept beyond it may refer to the frame shown after the
   *          next swap.
   */
  template <typename Drawing>
  LEDCUBE_NODISCARD utl::Status Draw(Drawing const& drawing) {
    utl::Status const pending{PendingStatus()};
    if (pending.IsOk()) {
      DrawOn(images_.Next(), drawing, internal::OnTheImage{});
    }
    return pending;
  }

  LEDCUBE_NODISCARD utl::Status SetNextFrameReady();

  /*!
   * \brief Sets how many refreshes Update() shows a frame at least, before the
   *        next one marked ready.
   *
   * A refresh is the 8 calls of Update() of a frame: 10 ms when
   * the timer calls it, so that 20 shows each frame for 200 ms at
   * least. 0 and 1 both show it for one refresh at least, as Update() swaps
   * the frames only after the top layer. The refreshes of the shown frame
   * count from when it was shown, so that a frame marked ready after them is
   * shown after the refresh it was marked in.
   *
   * \param[in] refreshes The refreshes, up to 255: 2.55 s at 10 ms each.
   */
  void SetFrameDuration(uint8_t refreshes) { frame_duration_ = refreshes; }

  /*!
   * \brief Sets the brightness: the share of its time each layer is lit, by the
   *        lightness of CIE 1931.
   *
   * Only for a cube given a timer that dims, as ledcube::Timer; for one
   * without, the call does not compile. Below the full level, the timer's
   * second interrupt calls Light(), which lights each layer late, but for the
   * dark levels of OeTimer, which Update() lights itself:
   *
   * \code{.cpp}
   * ledcube::LedCube<11, 13, 10, ledcube::Timer<1>> cube;
   *
   * cube.SetBrightness(8);  // a fifth of the time, half as bright to the eye
   * \endcode
   *
   * A sketch that never sets a level below the full has no second interrupt:
   * the timer turns it on only then. While the level changes, one layer may
   * stay dark for once with ledcube::Timer, none with OeTimer. Called after
   * Begin(), which sets the timer up for it; the level stays when another cube
   * of the same timer is begun.
   *
   * The darkest levels of ledcube::Timer are bounded by the board: OE of its
   * 74HC595 is tied to ground (roadmap.md D-6), so only a latch of zeros
   * darkens a layer, and the zeros are shifted in after the layer is lit, which
   * the next layer's interrupt waits for. A layer is lit at least that long,
   * with the two interrupts' entries: 40 us when bit-banged, measured in
   * simavr, so that levels 1 to 3 light alike; some 19 us with LEDCUBE_USE_SPI,
   * estimated, so that levels 1 and 2 light alike. With a pin at OE,
   * OeTimer has no such bound and takes 256 levels.
   *
   * With BamTimer the brightness dims every level of the picture
   * alike, and only down to a bound, see its TakesLevel(); the timer calls
   * Light() at every level. OeBamTimer dims so too, with no bound, in 256
   * levels.
   *
   * \tparam Dims Whether Timer dims; a template only so that a cube without one
   *              compiles until this is called.
   * \param[in] level The brightness, 0 for dark to the timer's kMaxBrightness,
   *                  the full and the level before any call.
   * \return Ok, or Error::kWrongState before Begin(), or Error::kOutOfRange
   *         above the timer's kMaxBrightness, or below the least level of
   *         BamTimer but 0, the brightness left as it was.
   */
  template <bool Dims = Timer::kDims>
  utl::Status SetBrightness(uint8_t level) {
    static_assert(Dims,
                  "LedCube: SetBrightness() needs a timer that dims, as "
                  "LedCube<11, 13, 10, Timer<1>>");
    // kInit lasts only within Begin(), which sets no level.
    if (state_ == CubeState::kNone) {
      return Error::kWrongState;
    }
    if (level > Timer::kMaxBrightness) {
      return Error::kOutOfRange;
    }
    // The timer keeps the level, which Update() and Light() ask it for.
    return internal::Images<Image>::template SetBrightness<Timer>(level);
  }

  void Begin();
  LEDCUBE_NODISCARD utl::Status Start();
  LEDCUBE_NODISCARD utl::Status Stop();
  void Update();
  void Light();
};

/*!
 * \brief Makes the pins of the chain outputs, clears the shift registers, sets
 *        the timer up, stopped, and makes the cube ready to Start().
 *
 * Called once, in `setup()`. Until then, the 74HC595 show what they held at
 * power-on. A timer drives one cube: the one Begin() was called on last.
 */
template <uint8_t DataPin, uint8_t ClockPin, uint8_t StoragePin, typename Timer>
void LedCube<DataPin, ClockPin, StoragePin, Timer>::Begin() {
  state_ = CubeState::kInit;
  Timer::SetLayerWaiting(false);
  Chain::Begin();
  // First: it stops a timer that another cube began, so that no interrupt
  // calls through Driven() while it changes.
  Timer::Begin(internal::LayerCallbacks{&UpdateDriven, &LightDriven});
  Driven() = this;
  state_ = CubeState::kReady;
}

/*!
 * \brief Starts the cube and its timer: from then on, the timer calls Update()
 *        800 times a second, and each shows a layer.
 *
 * \return Ok, or Error::kWrongState unless the cube is ready after Begin() or
 *         stopped, or where its timer runs already, started by another than the
 *         cube.
 */
template <uint8_t DataPin, uint8_t ClockPin, uint8_t StoragePin, typename Timer>
utl::Status LedCube<DataPin, ClockPin, StoragePin, Timer>::Start() {
  bool const startable{(state_ == CubeState::kReady) ||
                       (state_ == CubeState::kStopped)};
  if (!startable) {
    return Error::kWrongState;
  }
  // Its first interrupt comes a layer's time later, after the state below.
  utl::Status const started{Timer::Start()};
  if (started.IsOk()) {
    state_ = CubeState::kRunning;
  }
  return started;
}

/*!
 * \brief Stops the cube and its timer, and darkens the cube: from then on,
 *        Update() does nothing.
 *
 * \return Ok, or Error::kWrongState unless the cube runs.
 */
template <uint8_t DataPin, uint8_t ClockPin, uint8_t StoragePin, typename Timer>
utl::Status LedCube<DataPin, ClockPin, StoragePin, Timer>::Stop() {
  if (state_ == CubeState::kRunning) {
    // First, so that an Update() from an interrupt no longer shifts while
    // the chain is cleared.
    state_ = CubeState::kStopped;
    Timer::Stop();
    // Before the zeros, so that a Light() from an interrupt shifts nothing
    // among them.
    Timer::SetLayerWaiting(false);
    // Else the layer shown last would stay lit, all the time instead of an
    // eighth of it.
    Chain::Clear();
    return utl::Status::Ok();
  }
  return Error::kWrongState;
}

/*!
 * \brief Darkens the layer shown before and shows the next layer of the shown
 *        frame.
 *
 * Called by the timer 800 times a second from Start() on, or with no timer by
 * the sketch, at a steady pace: each call shifts out one layer and its 64
 * voxels. At the full brightness it shows the layer at
 * once, below it Light() does, at 0 nothing does; at the dark levels of
 * OeTimer it lights the layer itself and waits until it is dark
 * again, 48 us at most. With BamTimer or OeBamTimer it
 * shifts the first plane of the layer, and Light() shows each; a picture that
 * no Light() copied, after a change of the level or Stop() between the swap
 * and the plane whose slice holds the copy, it copies itself, beyond the
 * cycles of the slices, so that at the full level, and at the levels of
 * OeBamTimer that pulse, that one layer stays dark. Does nothing
 * unless the cube runs.
 */
template <uint8_t DataPin, uint8_t ClockPin, uint8_t StoragePin, typename Timer>
void LedCube<DataPin, ClockPin, StoragePin, Timer>::Update() {
  if (state_ == CubeState::kRunning) {
    /*
     * First, before the frames may be swapped: the layer before is lit up to
     * here, a time the same for every layer. A layer the level changed under
     * before Light() came still waits in the shift registers: zeros first.
     */
    if (Timer::LayerWaiting()) {
      Chain::Clear();
      Timer::SetLayerWaiting(false);
    } else {
      Chain::Darken();
    }
    // A picture Light() did not copy, as it came no more for the layer.
    if (images_.CopyIfPending()) {
      HandBackNextImage();
    }
    uint8_t layer{current_layer_};
    if (layer >= kLayers) {
      layer = 0u;
      EndRefresh();
    }
    if (Timer::Brightness() != 0u) {
      images_.template ShowLayer<Timer, Chain>(layer);
    }
    current_layer_ = static_cast<uint8_t>(layer + 1u);
  }
}

/*!
 * \brief Lights the layer Update() shifted out and left waiting for it, below
 *        the full brightness.
 *
 * Called from the timer's second interrupt, which comes as long before the
 * next Update() as the brightness lights a layer; see SetBrightness(). With
 * BamTimer or OeBamTimer it comes four times a layer, at
 * every level, and shows a plane each time. Does nothing unless Update() left a
 * layer waiting for it, so that an interrupt that comes as the level changes,
 * or while the cube does not run, lights nothing it should not.
 */
template <uint8_t DataPin, uint8_t ClockPin, uint8_t StoragePin, typename Timer>
void LedCube<DataPin, ClockPin, StoragePin, Timer>::Light() {
  // Only Update() sets it, while the cube runs; Begin() and Stop() clear it.
  if (Timer::LayerWaiting()) {
    if (images_.template LightLayer<Timer, Chain>(current_layer_)) {
      HandBackNextImage();
    }
  }
}

/*!
 * \brief Counts the refresh of the shown frame that ended, and shows the next
 *        frame if it is marked ready and the shown one has had its refreshes.
 */
template <uint8_t DataPin, uint8_t ClockPin, uint8_t StoragePin, typename Timer>
void LedCube<DataPin, ClockPin, StoragePin, Timer>::EndRefresh() {
  // Held at the most, so that a frame shown longer than the longest duration
  // does not count from 0 again.
  if (refreshes_shown_ < kMaxRefreshes) {
    refreshes_shown_ = static_cast<uint8_t>(refreshes_shown_ + 1u);
  }
  bool const due{next_frame_ready_ && (refreshes_shown_ >= frame_duration_)};
  if (due) {
    // The next frame is drawn once the flag says so, not before.
    __atomic_signal_fence(__ATOMIC_ACQUIRE);
    // A picture is copied later, and handed back then.
    if (images_.Swap()) {
      HandBackNextImage();
    }
    refreshes_shown_ = 0u;
  }
}

/*!
 * \brief Hands the next frame back to the sketch, once it is a copy of the one
 *        shown.
 *
 * A sketch draws the frame after on what it sees, not on the frame before.
 */
template <uint8_t DataPin, uint8_t ClockPin, uint8_t StoragePin, typename Timer>
void LedCube<DataPin, ClockPin, StoragePin, Timer>::HandBackNextImage() {
  // Swapped and copied before the flag hands the next frame back.
  __atomic_signal_fence(__ATOMIC_RELEASE);
  next_frame_ready_ = false;
}

/*!
 * \brief Marks the next frame as drawn, ready to show.
 *
 * Update() shows it after the top layer of the shown frame, once the shown
 * frame has had the refreshes SetFrameDuration() asks.
 *
 * \return Ok, or Error::kWrongState unless the cube runs.
 */
template <uint8_t DataPin, uint8_t ClockPin, uint8_t StoragePin, typename Timer>
utl::Status LedCube<DataPin, ClockPin, StoragePin, Timer>::SetNextFrameReady() {
  if (state_ != CubeState::kRunning) {
    return Error::kWrongState;
  }
  // The frame is drawn before the flag hands it over.
  __atomic_signal_fence(__ATOMIC_RELEASE);
  next_frame_ready_ = true;
  return utl::Status::Ok();
}

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_LEDCUBE_H_

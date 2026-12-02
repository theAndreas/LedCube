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
#include <utl/array.h>

#include "Arduino.h"
#include "ledcube/Error.h"
#include "ledcube/Frame.h"               // IWYU pragma: export
#include "ledcube/ShiftRegisterChain.h"  // IWYU pragma: export
#include "ledcube/attributes.h"

namespace ledcube {

/*! \brief The layers of the cube, one above the other. */
constexpr uint8_t kLayers{kLedsPerSide};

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
 * The pins are known when compiling, so that on the AVR each write to them is
 * a write to the port register, not a call of the core's `digitalWrite()`.
 *
 * \code{.cpp}
 * ledcube::LedCube<13, 11, 12> cube;  // data, clock, storage
 * \endcode
 *
 * \tparam DataPin The pin at the serial input (SER) of the first 74HC595.
 * \tparam ClockPin The pin at the shift clock (SRCLK) of every 74HC595.
 * \tparam StoragePin The pin at the storage clock (RCLK) of every 74HC595.
 */
template <uint8_t DataPin, uint8_t ClockPin, uint8_t StoragePin>
class LedCube {
 private:
  using Chain =
      ledcube::internal::ShiftRegisterChain<DataPin, ClockPin, StoragePin>;
  using Frame = ledcube::Frame;

  // The two frames: the one shown and the one drawn into for after it.
  static constexpr uint8_t kFrames{2u};
  static constexpr uint8_t kMaxRefreshes{0xFFu};

  // Update() may run in a timer's interrupt and the rest in the sketch: what
  // both write, or one writes and the other reads, is volatile, a byte, which
  // the AVR reads and writes at once (CodingStyle H-6). The frames and
  // current_frame_ are not: the sketch draws the next frame only while
  // next_frame_ready_ is false, and Update() swaps and copies only while it is
  // true, so that the flag hands them over, and __atomic_signal_fence() keeps
  // the compiler to that order, as Utl's spsc_queue does.
  uint8_t volatile current_layer_{0u};
  CubeState volatile state_{CubeState::kNone};
  // The index of the frame shown; the other is the next.
  uint8_t current_frame_{0u};
  utl::array<Frame, kFrames> frames_{};
  bool volatile next_frame_ready_{false};
  // The refreshes a frame is shown at least, as SetFrameDuration() sets them.
  uint8_t volatile frame_duration_{0u};
  // The refreshes the shown frame has had, up to kMaxRefreshes; Update()
  // alone counts them.
  uint8_t refreshes_shown_{0u};

  // Error::kWrongState while the next frame is marked ready, as Update() may
  // then copy into it at any time.
  Error PendingError() {
    return next_frame_ready() ? Error::kWrongState : Error::kNone;
  }

  Frame& CurrentFrame() & { return frames_[current_frame_]; }
  Frame& NextFrame() & { return frames_[NextFrameIndex()]; }
  uint8_t NextFrameIndex() const {
    return static_cast<uint8_t>(kFrames - 1u - current_frame_);
  }

  void ShowNextFrame();
  void EndRefresh();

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
   * \brief Returns whether the next frame is marked ready, until Update() shows
   *        it.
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
   * \brief Calls `drawing` with the next frame, to draw on, unless a frame
   *        waits to be shown.
   *
   * The next frame starts as a copy of the one shown. Within `drawing` it is
   * the sketch's alone, so that the unchecked functions of Frame, those
   * ending in `Fast`, need no check of their own:
   *
   * \code{.cpp}
   * ledcube::Error const error{cube.Draw([](ledcube::Frame& frame) {
   *   frame.SetVoxelFast(3, 4, 7);
   *   ledcube::Discard(frame.SetPlane(ledcube::Axis::kZ, 0));
   * })};
   * ledcube::Discard(cube.SetNextFrameReady());  // drawn: show it
   * \endcode
   *
   * \tparam Drawing A function, or a lambda, that takes a `Frame&`.
   * \param[in] drawing What draws the frame; called once, or not at all.
   * \return Error::kNone, or Error::kWrongState while next_frame_ready(),
   *         without calling `drawing`, as Update() may then copy into the next
   *         frame at any time.
   * \warning The frame is the next one while `drawing` runs, not after: a
   *          reference kept beyond it may refer to the frame shown after the
   *          next swap.
   */
  template <typename Drawing>
  LEDCUBE_NODISCARD Error Draw(Drawing const& drawing) {
    Error const pending{PendingError()};
    if (pending == Error::kNone) {
      drawing(NextFrame());
    }
    return pending;
  }

  LEDCUBE_NODISCARD Error SetNextFrameReady();

  /*!
   * \brief Sets how many refreshes Update() shows a frame at least, before the
   *        next one marked ready.
   *
   * A refresh is the 8 calls of Update() of a frame: 10 ms when
   * Atmega328pTimer1 calls it, so that 20 shows each frame for 200 ms at
   * least. 0 and 1 both show it for one refresh at least, as Update() swaps
   * the frames only after the top layer. The refreshes of the shown frame
   * count from when it was shown, so that a frame marked ready after them is
   * shown after the refresh it was marked in.
   *
   * \param[in] refreshes The refreshes, up to 255: 2.55 s at 10 ms each.
   */
  void SetFrameDuration(uint8_t refreshes) { frame_duration_ = refreshes; }

  void Begin();
  LEDCUBE_NODISCARD Error Start();
  LEDCUBE_NODISCARD Error Stop();
  void Update();

  /*!
   * \brief Lights the voxel at `x`, `y` and `z` in the next frame.
   *
   * \param[in] x X-axis coordinate.
   * \param[in] y Y-axis coordinate.
   * \param[in] z Z-axis coordinate.
   * \return Error::kNone; Error::kWrongState while next_frame_ready(), as
   *         Update() may then copy into the next frame; else Error::kOutOfRange
   *         if a coordinate lies beyond the cube.
   */
  LEDCUBE_NODISCARD Error SetVoxel(uint8_t x, uint8_t y, uint8_t z) {
    Error const pending{PendingError()};
    return (pending == Error::kNone) ? NextFrame().SetVoxel(x, y, z) : pending;
  }
  /*!
   * \brief Darkens the voxel at `x`, `y` and `z` in the next frame.
   *
   * \param[in] x X-axis coordinate.
   * \param[in] y Y-axis coordinate.
   * \param[in] z Z-axis coordinate.
   * \return Error::kNone; Error::kWrongState while next_frame_ready(), as
   *         Update() may then copy into the next frame; else Error::kOutOfRange
   *         if a coordinate lies beyond the cube.
   */
  LEDCUBE_NODISCARD Error ClearVoxel(uint8_t x, uint8_t y, uint8_t z) {
    Error const pending{PendingError()};
    return (pending == Error::kNone) ? NextFrame().ClearVoxel(x, y, z)
                                     : pending;
  }
  /*!
   * \brief Lights or darkens the voxel at `x`, `y` and `z` in the next frame.
   *
   * \param[in] x X-axis coordinate.
   * \param[in] y Y-axis coordinate.
   * \param[in] z Z-axis coordinate.
   * \param[in] value True to light it, false to darken it.
   * \return Error::kNone; Error::kWrongState while next_frame_ready(), as
   *         Update() may then copy into the next frame; else Error::kOutOfRange
   *         if a coordinate lies beyond the cube.
   */
  LEDCUBE_NODISCARD Error WriteVoxel(uint8_t x, uint8_t y, uint8_t z,
                                     bool value) {
    Error const pending{PendingError()};
    return (pending == Error::kNone) ? NextFrame().WriteVoxel(x, y, z, value)
                                     : pending;
  }
  /*!
   * \brief Reads whether the voxel at `x`, `y` and `z` of the next frame is
   *        lit.
   *
   * \param[in] x X-axis coordinate.
   * \param[in] y Y-axis coordinate.
   * \param[in] z Z-axis coordinate.
   * \param[out] value True if it is lit; left as it is on an error.
   * \return Error::kNone; Error::kWrongState while next_frame_ready(), as
   *         Update() may then copy into the next frame; else Error::kOutOfRange
   *         if a coordinate lies beyond the cube.
   */
  LEDCUBE_NODISCARD Error GetVoxel(uint8_t x, uint8_t y, uint8_t z,
                                   bool* value) {
    Error const pending{PendingError()};
    return (pending == Error::kNone) ? NextFrame().GetVoxel(x, y, z, value)
                                     : pending;
  }

  /*!
   * \brief Lights the voxel at `x`, `y` and `z` in the next frame, unchecked.
   *
   * As SetVoxel(), without its check, for a loop whose coordinates lie within
   * the cube by its bounds.
   *
   * \param[in] x X-axis coordinate.
   * \param[in] y Y-axis coordinate.
   * \param[in] z Z-axis coordinate.
   * \pre Each coordinate is below kLedsPerSide; beyond, it writes outside the
   *      frame, which is undefined.
   * \pre next_frame_ready() is false: else Update() may copy into the frame at
   *      any time.
   */
  void SetVoxelFast(uint8_t x, uint8_t y, uint8_t z) {
    NextFrame().SetVoxelFast(x, y, z);
  }
  /*!
   * \brief Darkens the voxel at `x`, `y` and `z` in the next frame, unchecked.
   *
   * \param[in] x X-axis coordinate.
   * \param[in] y Y-axis coordinate.
   * \param[in] z Z-axis coordinate.
   * \pre As SetVoxelFast().
   */
  void ClearVoxelFast(uint8_t x, uint8_t y, uint8_t z) {
    NextFrame().ClearVoxelFast(x, y, z);
  }
  /*!
   * \brief Lights or darkens the voxel at `x`, `y` and `z` in the next frame,
   *        unchecked.
   *
   * \param[in] x X-axis coordinate.
   * \param[in] y Y-axis coordinate.
   * \param[in] z Z-axis coordinate.
   * \param[in] value True to light it, false to darken it.
   * \pre As SetVoxelFast().
   */
  void WriteVoxelFast(uint8_t x, uint8_t y, uint8_t z, bool value) {
    NextFrame().WriteVoxelFast(x, y, z, value);
  }
  /*!
   * \brief Returns whether the voxel at `x`, `y` and `z` of the next frame is
   *        lit, unchecked.
   *
   * \param[in] x X-axis coordinate.
   * \param[in] y Y-axis coordinate.
   * \param[in] z Z-axis coordinate.
   * \return 1 if it is lit, 0 if not.
   * \pre Each coordinate is below kLedsPerSide; beyond, it reads outside the
   *      frame, which is undefined.
   * \pre next_frame_ready() is false: else Update() may copy into the frame at
   *      any time.
   */
  uint8_t GetVoxelFast(uint8_t x, uint8_t y, uint8_t z) {
    return NextFrame().GetVoxelFast(x, y, z);
  }

  /*!
   * \brief Reads the voxels along x at `y` and `z` of the next frame.
   *
   * \param[in] y Y-axis coordinate.
   * \param[in] z Z-axis coordinate.
   * \param[out] value The voxels, a bit each, the voxel at x = 0 in bit 0, set
   *                   where lit; left as it is on an error.
   * \return Error::kNone; Error::kWrongState while next_frame_ready(), as
   *         Update() may then copy into the next frame; else Error::kOutOfRange
   *         if a coordinate lies beyond the cube.
   */
  LEDCUBE_NODISCARD Error GetVoxelsX(uint8_t y, uint8_t z, uint8_t* value) {
    Error const pending{PendingError()};
    return (pending == Error::kNone) ? NextFrame().GetVoxelsX(y, z, value)
                                     : pending;
  }
  /*!
   * \brief Writes the voxels along x at `y` and `z` of the next frame.
   *
   * \param[in] y Y-axis coordinate.
   * \param[in] z Z-axis coordinate.
   * \param[in] value The voxels, a bit each, the voxel at x = 0 in bit 0, set
   *                  to light it.
   * \return Error::kNone; Error::kWrongState while next_frame_ready(), as
   *         Update() may then copy into the next frame; else Error::kOutOfRange
   *         if a coordinate lies beyond the cube.
   */
  LEDCUBE_NODISCARD Error SetVoxelsX(uint8_t y, uint8_t z, uint8_t value) {
    Error const pending{PendingError()};
    return (pending == Error::kNone) ? NextFrame().SetVoxelsX(y, z, value)
                                     : pending;
  }
  /*!
   * \brief Reads the voxels along y at `x` and `z` of the next frame.
   *
   * \param[in] x X-axis coordinate.
   * \param[in] z Z-axis coordinate.
   * \param[out] value The voxels, a bit each, the voxel at y = 0 in bit 0, set
   *                   where lit; left as it is on an error.
   * \return Error::kNone; Error::kWrongState while next_frame_ready(), as
   *         Update() may then copy into the next frame; else Error::kOutOfRange
   *         if a coordinate lies beyond the cube.
   */
  LEDCUBE_NODISCARD Error GetVoxelsY(uint8_t x, uint8_t z, uint8_t* value) {
    Error const pending{PendingError()};
    return (pending == Error::kNone) ? NextFrame().GetVoxelsY(x, z, value)
                                     : pending;
  }
  /*!
   * \brief Writes the voxels along y at `x` and `z` of the next frame.
   *
   * \param[in] x X-axis coordinate.
   * \param[in] z Z-axis coordinate.
   * \param[in] value The voxels, a bit each, the voxel at y = 0 in bit 0, set
   *                  to light it.
   * \return Error::kNone; Error::kWrongState while next_frame_ready(), as
   *         Update() may then copy into the next frame; else Error::kOutOfRange
   *         if a coordinate lies beyond the cube.
   */
  LEDCUBE_NODISCARD Error SetVoxelsY(uint8_t x, uint8_t z, uint8_t value) {
    Error const pending{PendingError()};
    return (pending == Error::kNone) ? NextFrame().SetVoxelsY(x, z, value)
                                     : pending;
  }
  /*!
   * \brief Reads the voxels along z at `x` and `y` of the next frame.
   *
   * \param[in] x X-axis coordinate.
   * \param[in] y Y-axis coordinate.
   * \param[out] value The voxels, a bit each, the voxel at z = 0 in bit 0, set
   *                   where lit; left as it is on an error.
   * \return Error::kNone; Error::kWrongState while next_frame_ready(), as
   *         Update() may then copy into the next frame; else Error::kOutOfRange
   *         if a coordinate lies beyond the cube.
   */
  LEDCUBE_NODISCARD Error GetVoxelsZ(uint8_t x, uint8_t y, uint8_t* value) {
    Error const pending{PendingError()};
    return (pending == Error::kNone) ? NextFrame().GetVoxelsZ(x, y, value)
                                     : pending;
  }
  /*!
   * \brief Writes the voxels along z at `x` and `y` of the next frame.
   *
   * \param[in] x X-axis coordinate.
   * \param[in] y Y-axis coordinate.
   * \param[in] value The voxels, a bit each, the voxel at z = 0 in bit 0, set
   *                  to light it.
   * \return Error::kNone; Error::kWrongState while next_frame_ready(), as
   *         Update() may then copy into the next frame; else Error::kOutOfRange
   *         if a coordinate lies beyond the cube.
   */
  LEDCUBE_NODISCARD Error SetVoxelsZ(uint8_t x, uint8_t y, uint8_t value) {
    Error const pending{PendingError()};
    return (pending == Error::kNone) ? NextFrame().SetVoxelsZ(x, y, value)
                                     : pending;
  }

  /*!
   * \brief Returns the voxels along x at `y` and `z` of the next frame,
   *        unchecked.
   *
   * \param[in] y Y-axis coordinate.
   * \param[in] z Z-axis coordinate.
   * \return The voxels, a bit each, the voxel at x = 0 in bit 0, set where lit.
   * \pre As GetVoxelFast().
   */
  uint8_t GetVoxelsXFast(uint8_t y, uint8_t z) {
    return NextFrame().GetVoxelsXFast(y, z);
  }
  /*!
   * \brief Writes the voxels along x at `y` and `z` of the next frame,
   *        unchecked.
   *
   * \param[in] y Y-axis coordinate.
   * \param[in] z Z-axis coordinate.
   * \param[in] value The voxels, a bit each, the voxel at x = 0 in bit 0, set
   *                  to light it.
   * \pre As SetVoxelFast().
   */
  void SetVoxelsXFast(uint8_t y, uint8_t z, uint8_t value) {
    NextFrame().SetVoxelsXFast(y, z, value);
  }
  /*!
   * \brief Returns the voxels along y at `x` and `z` of the next frame,
   *        unchecked.
   *
   * \param[in] x X-axis coordinate.
   * \param[in] z Z-axis coordinate.
   * \return The voxels, a bit each, the voxel at y = 0 in bit 0, set where lit.
   * \pre As GetVoxelFast().
   */
  uint8_t GetVoxelsYFast(uint8_t x, uint8_t z) {
    return NextFrame().GetVoxelsYFast(x, z);
  }
  /*!
   * \brief Writes the voxels along y at `x` and `z` of the next frame,
   *        unchecked.
   *
   * \param[in] x X-axis coordinate.
   * \param[in] z Z-axis coordinate.
   * \param[in] value The voxels, a bit each, the voxel at y = 0 in bit 0, set
   *                  to light it.
   * \pre As SetVoxelFast().
   */
  void SetVoxelsYFast(uint8_t x, uint8_t z, uint8_t value) {
    NextFrame().SetVoxelsYFast(x, z, value);
  }
  /*!
   * \brief Returns the voxels along z at `x` and `y` of the next frame,
   *        unchecked.
   *
   * \param[in] x X-axis coordinate.
   * \param[in] y Y-axis coordinate.
   * \return The voxels, a bit each, the voxel at z = 0 in bit 0, set where lit.
   * \pre As GetVoxelFast().
   */
  uint8_t GetVoxelsZFast(uint8_t x, uint8_t y) {
    return NextFrame().GetVoxelsZFast(x, y);
  }
  /*!
   * \brief Writes the voxels along z at `x` and `y` of the next frame,
   *        unchecked.
   *
   * \param[in] x X-axis coordinate.
   * \param[in] y Y-axis coordinate.
   * \param[in] value The voxels, a bit each, the voxel at z = 0 in bit 0, set
   *                  to light it.
   * \pre As SetVoxelFast().
   */
  void SetVoxelsZFast(uint8_t x, uint8_t y, uint8_t value) {
    NextFrame().SetVoxelsZFast(x, y, value);
  }

  /*!
   * \brief Darkens every voxel of the next frame.
   *
   * \return Error::kNone, or Error::kWrongState while next_frame_ready(), as
   *         Update() may then copy into the next frame.
   */
  LEDCUBE_NODISCARD Error ClearVoxels() {
    Error const error{PendingError()};
    if (error == Error::kNone) {
      NextFrame().ClearVoxels();
    }
    return error;
  }
  /*!
   * \brief Lights every voxel of the next frame.
   *
   * \return Error::kNone, or Error::kWrongState while next_frame_ready(), as
   *         Update() may then copy into the next frame.
   */
  LEDCUBE_NODISCARD Error SetVoxels() {
    Error const error{PendingError()};
    if (error == Error::kNone) {
      NextFrame().SetVoxels();
    }
    return error;
  }

  /*!
   * \brief Lights every voxel of the plane across `axis` at `index` in the next
   *        frame.
   *
   * \code{.cpp}
   * ledcube::Discard(cube.SetPlane(ledcube::Axis::kZ, 0));  // the bottom layer
   * \endcode
   *
   * \param[in] axis The axis the plane lies across: across kZ it is a layer.
   * \param[in] index Its coordinate along `axis`.
   * \return Error::kNone; Error::kWrongState while next_frame_ready(), as
   *         Update() may then copy into the next frame; else Error::kOutOfRange
   *         if `index` lies beyond the cube, or no enumerator names `axis`.
   */
  LEDCUBE_NODISCARD Error SetPlane(Axis axis, uint8_t index) {
    Error const pending{PendingError()};
    return (pending == Error::kNone) ? NextFrame().SetPlane(axis, index)
                                     : pending;
  }
  /*!
   * \brief Darkens every voxel of the plane across `axis` at `index` in the
   *        next frame.
   *
   * \param[in] axis The axis the plane lies across: across kZ it is a layer.
   * \param[in] index Its coordinate along `axis`.
   * \return As SetPlane().
   */
  LEDCUBE_NODISCARD Error ClearPlane(Axis axis, uint8_t index) {
    Error const pending{PendingError()};
    return (pending == Error::kNone) ? NextFrame().ClearPlane(axis, index)
                                     : pending;
  }
};

/*!
 * \brief Makes the pins of the chain outputs, clears the shift registers and
 *        makes the cube ready to Start().
 *
 * Called once, in `setup()`. Until then, the 74HC595 show what they held at
 * power-on.
 */
template <uint8_t DataPin, uint8_t ClockPin, uint8_t StoragePin>
void LedCube<DataPin, ClockPin, StoragePin>::Begin() {
  state_ = CubeState::kInit;
  Chain::Begin();
  state_ = CubeState::kReady;
}

/*!
 * \brief Starts the cube: from then on, each Update() shows a layer.
 *
 * \return Error::kNone, or Error::kWrongState unless the cube is ready after
 *         Begin() or stopped.
 */
template <uint8_t DataPin, uint8_t ClockPin, uint8_t StoragePin>
Error LedCube<DataPin, ClockPin, StoragePin>::Start() {
  bool const startable{(state_ == CubeState::kReady) ||
                       (state_ == CubeState::kStopped)};
  if (startable) {
    state_ = CubeState::kRunning;
    return Error::kNone;
  }
  return Error::kWrongState;
}

/*!
 * \brief Stops the cube and darkens it: from then on, Update() does nothing.
 *
 * It clears the shift registers, as the layer shown last would stay lit
 * otherwise, all the time instead of an eighth of it.
 *
 * \return Error::kNone, or Error::kWrongState unless the cube runs.
 */
template <uint8_t DataPin, uint8_t ClockPin, uint8_t StoragePin>
Error LedCube<DataPin, ClockPin, StoragePin>::Stop() {
  if (state_ == CubeState::kRunning) {
    // First, so that an Update() from an interrupt no longer shifts while
    // the chain is cleared.
    state_ = CubeState::kStopped;
    Chain::Clear();
    return Error::kNone;
  }
  return Error::kWrongState;
}

/*!
 * \brief Shows the next layer of the shown frame.
 *
 * Called at a steady pace, best from a timer's interrupt:
 * each call shifts out one layer and its 64 voxels, so that a frame takes 8
 * calls, a refresh. After the top layer it shows the next frame, if
 * SetNextFrameReady() marked it so and the shown frame has had the refreshes
 * SetFrameDuration() asks. Does nothing unless the cube runs.
 */
template <uint8_t DataPin, uint8_t ClockPin, uint8_t StoragePin>
void LedCube<DataPin, ClockPin, StoragePin>::Update() {
  if (state_ == CubeState::kRunning) {
    uint8_t layer{current_layer_};
    if (layer >= kLayers) {
      layer = 0u;
      EndRefresh();
    }
    Chain::ShowLayer(CurrentFrame(), layer);
    current_layer_ = static_cast<uint8_t>(layer + 1u);
  }
}

/*!
 * \brief Counts the refresh of the shown frame that ended, and shows the next
 *        frame if it is marked ready and the shown one has had its refreshes.
 */
template <uint8_t DataPin, uint8_t ClockPin, uint8_t StoragePin>
void LedCube<DataPin, ClockPin, StoragePin>::EndRefresh() {
  // Held at the most, so that a frame shown longer than the longest duration
  // does not count from 0 again.
  if (refreshes_shown_ < kMaxRefreshes) {
    refreshes_shown_ = static_cast<uint8_t>(refreshes_shown_ + 1u);
  }
  bool const due{next_frame_ready_ && (refreshes_shown_ >= frame_duration_)};
  if (due) {
    // The next frame is drawn once the flag says so, not before.
    __atomic_signal_fence(__ATOMIC_ACQUIRE);
    ShowNextFrame();
    // Swapped and copied before the flag hands the next frame back.
    __atomic_signal_fence(__ATOMIC_RELEASE);
    next_frame_ready_ = false;
    refreshes_shown_ = 0u;
  }
}

/*!
 * \brief Marks the next frame as drawn, ready to show.
 *
 * Update() shows it after the top layer of the shown frame, once the shown
 * frame has had the refreshes SetFrameDuration() asks.
 *
 * \return Error::kNone, or Error::kWrongState unless the cube runs.
 */
template <uint8_t DataPin, uint8_t ClockPin, uint8_t StoragePin>
Error LedCube<DataPin, ClockPin, StoragePin>::SetNextFrameReady() {
  if (state_ != CubeState::kRunning) {
    return Error::kWrongState;
  }
  // The frame is drawn before the flag hands it over.
  __atomic_signal_fence(__ATOMIC_RELEASE);
  next_frame_ready_ = true;
  return Error::kNone;
}

/*!
 * \brief Shows the next frame and starts the one after it as a copy of it.
 *
 * A sketch draws the frame after on what it sees, not on the frame before.
 */
template <uint8_t DataPin, uint8_t ClockPin, uint8_t StoragePin>
void LedCube<DataPin, ClockPin, StoragePin>::ShowNextFrame() {
  current_frame_ = NextFrameIndex();
  NextFrame() = CurrentFrame();
}

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_LEDCUBE_H_

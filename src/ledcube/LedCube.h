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
#include <utl/bit.h>

#include "Arduino.h"
#include "ledcube/Error.h"
#include "ledcube/OutputPin.h"
#include "ledcube/attributes.h"

namespace ledcube {

/*! \brief The LEDs along each edge of the cube. */
constexpr uint8_t kLedsPerSide{8};
/*! \brief The layers of the cube, one above the other. */
constexpr uint8_t kLayers{kLedsPerSide};
/*! \brief The 74HC595 in the chain: one for the layers, one per row. */
constexpr uint8_t kShiftRegisters{9};
/*! \brief The outputs of a 74HC595. */
constexpr uint8_t kShiftRegisterWidth{8};

/*! \brief The state of a LedCube, which Begin(), Start() and Stop() change. */
enum class CubeState : uint8_t {
  kNone,    /*!< Made, Begin() not called yet. */
  kInit,    /*!< In Begin(). */
  kReady,   /*!< After Begin(): ready to Start(). */
  kRunning, /*!< After Start(): Update() shows the frame. */
  kStopped  /*!< After Stop(): Update() shows nothing. */
};

/*! \brief An axis of the cube. */
enum class Axis : uint8_t {
  kX, /*!< Within a row, the bits of a byte of the frame. */
  kY, /*!< Across the rows of a layer. */
  kZ  /*!< Across the layers. */
};

namespace internal {

// Whether an enumerator names `axis`: a value cast from a number may not.
constexpr bool IsNamed(Axis axis) {
  return static_cast<uint8_t>(axis) <= static_cast<uint8_t>(Axis::kZ);
}

}  // namespace internal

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
  using DataOutput = ledcube::internal::OutputPin<DataPin>;
  using ClockOutput = ledcube::internal::OutputPin<ClockPin>;
  using StorageOutput = ledcube::internal::OutputPin<StoragePin>;
  // The voxels along x of a layer, by y; a frame is the layers, by z.
  using Row = utl::array<uint8_t, kLedsPerSide>;
  using Frame = utl::array<Row, kLedsPerSide>;

  // The two frames: the one shown and the one drawn into for after it.
  static constexpr uint8_t kFrames{2u};
  static constexpr uint8_t kAllLit{0xFFu};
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

  static constexpr bool IsInside(uint8_t coordinate) {
    return coordinate < kLedsPerSide;
  }
  static constexpr bool IsInside(uint8_t first, uint8_t second) {
    return IsInside(first) && IsInside(second);
  }
  static constexpr bool IsInside(uint8_t x, uint8_t y, uint8_t z) {
    return IsInside(x, y) && IsInside(z);
  }
  static constexpr bool IsPlane(Axis axis, uint8_t index) {
    return internal::IsNamed(axis) && IsInside(index);
  }
  // Error::kWrongState while the next frame is marked ready, as Update() may
  // then copy into it at any time.
  Error PendingError() {
    return next_frame_ready() ? Error::kWrongState : Error::kNone;
  }
  // As PendingError(), else Error::kOutOfRange unless `inside`.
  Error AccessError(bool inside) {
    Error const pending{PendingError()};
    if (pending != Error::kNone) {
      return pending;
    }
    return inside ? Error::kNone : Error::kOutOfRange;
  }

  Frame& CurrentFrame() & { return frames_[current_frame_]; }
  Frame& NextFrame() & { return frames_[NextFrameIndex()]; }
  uint8_t NextFrameIndex() const {
    return static_cast<uint8_t>(kFrames - 1u - current_frame_);
  }

  void ClearCube();
  void ShowLayer(uint8_t);
  void SendData(uint8_t data);
  void SwitchBufferPointer();
  void ShowNextFrame();
  void EndRefresh();
  void WritePlane(Axis axis, uint8_t index, bool lit);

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

  LEDCUBE_NODISCARD Error SetVoxel(uint8_t, uint8_t, uint8_t);
  LEDCUBE_NODISCARD Error ClearVoxel(uint8_t, uint8_t, uint8_t);
  LEDCUBE_NODISCARD Error WriteVoxel(uint8_t, uint8_t, uint8_t, bool);
  LEDCUBE_NODISCARD Error GetVoxel(uint8_t, uint8_t, uint8_t, bool*);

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
    NextFrame()[y][z] = utl::Bit<uint8_t>::SetBit(NextFrame()[y][z], x);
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
    NextFrame()[y][z] = utl::Bit<uint8_t>::ClearBit(NextFrame()[y][z], x);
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
    NextFrame()[y][z] =
        utl::Bit<uint8_t>::WriteBit(NextFrame()[y][z], x, value);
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
    return utl::Bit<uint8_t>::ReadBit(NextFrame()[y][z], x) ? uint8_t{1u}
                                                            : uint8_t{0u};
  }

  LEDCUBE_NODISCARD Error GetVoxelsX(uint8_t, uint8_t, uint8_t*);
  LEDCUBE_NODISCARD Error SetVoxelsX(uint8_t, uint8_t, uint8_t);
  LEDCUBE_NODISCARD Error GetVoxelsY(uint8_t, uint8_t, uint8_t*);
  LEDCUBE_NODISCARD Error SetVoxelsY(uint8_t, uint8_t, uint8_t);
  LEDCUBE_NODISCARD Error GetVoxelsZ(uint8_t, uint8_t, uint8_t*);
  LEDCUBE_NODISCARD Error SetVoxelsZ(uint8_t, uint8_t, uint8_t);

  uint8_t GetVoxelsXFast(uint8_t, uint8_t);
  void SetVoxelsXFast(uint8_t, uint8_t, uint8_t);
  uint8_t GetVoxelsYFast(uint8_t, uint8_t);
  void SetVoxelsYFast(uint8_t, uint8_t, uint8_t);
  uint8_t GetVoxelsZFast(uint8_t, uint8_t);
  void SetVoxelsZFast(uint8_t, uint8_t, uint8_t);

  /*!
   * \brief Darkens every voxel of the next frame.
   *
   * \return Error::kNone, or Error::kWrongState while next_frame_ready(), as
   *         Update() may then copy into the next frame.
   */
  LEDCUBE_NODISCARD Error ClearVoxels() {
    Error const error{PendingError()};
    if (error == Error::kNone) {
      NextFrame() = Frame{};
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
      for (Row& row : NextFrame()) {
        row.fill(kAllLit);
      }
    }
    return error;
  }

  LEDCUBE_NODISCARD Error SetPlane(Axis axis, uint8_t index);
  LEDCUBE_NODISCARD Error ClearPlane(Axis axis, uint8_t index);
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
  // A write to a pin that is still an input only switches its pull-up.
  DataOutput::Begin();
  ClockOutput::Begin();
  StorageOutput::Begin();
  ClearCube();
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
    ClearCube();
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
    ShowLayer(layer);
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
 * \brief Clear all LEDs on the cube.
 *
 * This function initializes the shift registers with zero.
 */
template <uint8_t DataPin, uint8_t ClockPin, uint8_t StoragePin>
void LedCube<DataPin, ClockPin, StoragePin>::ClearCube() {
  DataOutput::Write(LOW);

  for (uint8_t i{0u}; i < (kShiftRegisters * kShiftRegisterWidth); i++) {
    ClockOutput::Write(HIGH);
    ClockOutput::Write(LOW);
  }
  StorageOutput::Write(HIGH);
  StorageOutput::Write(LOW);
}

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
template <uint8_t DataPin, uint8_t ClockPin, uint8_t StoragePin>
Error LedCube<DataPin, ClockPin, StoragePin>::SetVoxel(uint8_t x, uint8_t y,
                                                       uint8_t z) {
  Error const error{AccessError(IsInside(x, y, z))};
  if (error == Error::kNone) {
    SetVoxelFast(x, y, z);
  }
  return error;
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
template <uint8_t DataPin, uint8_t ClockPin, uint8_t StoragePin>
Error LedCube<DataPin, ClockPin, StoragePin>::ClearVoxel(uint8_t x, uint8_t y,
                                                         uint8_t z) {
  Error const error{AccessError(IsInside(x, y, z))};
  if (error == Error::kNone) {
    ClearVoxelFast(x, y, z);
  }
  return error;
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
template <uint8_t DataPin, uint8_t ClockPin, uint8_t StoragePin>
Error LedCube<DataPin, ClockPin, StoragePin>::WriteVoxel(uint8_t x, uint8_t y,
                                                         uint8_t z,
                                                         bool value) {
  Error const error{AccessError(IsInside(x, y, z))};
  if (error == Error::kNone) {
    WriteVoxelFast(x, y, z, value);
  }
  return error;
}

/*!
 * \brief Reads whether the voxel at `x`, `y` and `z` of the next frame is lit.
 *
 * \param[in] x X-axis coordinate.
 * \param[in] y Y-axis coordinate.
 * \param[in] z Z-axis coordinate.
 * \param[out] value True if it is lit; left as it is on an error.
 * \return Error::kNone; Error::kWrongState while next_frame_ready(), as
 *         Update() may then copy into the next frame; else Error::kOutOfRange
 *         if a coordinate lies beyond the cube.
 */
template <uint8_t DataPin, uint8_t ClockPin, uint8_t StoragePin>
Error LedCube<DataPin, ClockPin, StoragePin>::GetVoxel(uint8_t x, uint8_t y,
                                                       uint8_t z, bool* value) {
  Error const error{AccessError(IsInside(x, y, z))};
  if (error == Error::kNone) {
    *value = GetVoxelFast(x, y, z) != 0u;
  }
  return error;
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
template <uint8_t DataPin, uint8_t ClockPin, uint8_t StoragePin>
Error LedCube<DataPin, ClockPin, StoragePin>::GetVoxelsX(uint8_t y, uint8_t z,
                                                         uint8_t* value) {
  Error const error{AccessError(IsInside(y, z))};
  if (error == Error::kNone) {
    *value = GetVoxelsXFast(y, z);
  }
  return error;
}

/*!
 * \brief Writes the voxels along x at `y` and `z` of the next frame.
 *
 * \param[in] y Y-axis coordinate.
 * \param[in] z Z-axis coordinate.
 * \param[in] value The voxels, a bit each, the voxel at x = 0 in bit 0, set to
 *                  light it.
 * \return Error::kNone; Error::kWrongState while next_frame_ready(), as
 *         Update() may then copy into the next frame; else Error::kOutOfRange
 *         if a coordinate lies beyond the cube.
 */
template <uint8_t DataPin, uint8_t ClockPin, uint8_t StoragePin>
Error LedCube<DataPin, ClockPin, StoragePin>::SetVoxelsX(uint8_t y, uint8_t z,
                                                         uint8_t value) {
  Error const error{AccessError(IsInside(y, z))};
  if (error == Error::kNone) {
    SetVoxelsXFast(y, z, value);
  }
  return error;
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
template <uint8_t DataPin, uint8_t ClockPin, uint8_t StoragePin>
Error LedCube<DataPin, ClockPin, StoragePin>::GetVoxelsY(uint8_t x, uint8_t z,
                                                         uint8_t* value) {
  Error const error{AccessError(IsInside(x, z))};
  if (error == Error::kNone) {
    *value = GetVoxelsYFast(x, z);
  }
  return error;
}

/*!
 * \brief Writes the voxels along y at `x` and `z` of the next frame.
 *
 * \param[in] x X-axis coordinate.
 * \param[in] z Z-axis coordinate.
 * \param[in] value The voxels, a bit each, the voxel at y = 0 in bit 0, set to
 *                  light it.
 * \return Error::kNone; Error::kWrongState while next_frame_ready(), as
 *         Update() may then copy into the next frame; else Error::kOutOfRange
 *         if a coordinate lies beyond the cube.
 */
template <uint8_t DataPin, uint8_t ClockPin, uint8_t StoragePin>
Error LedCube<DataPin, ClockPin, StoragePin>::SetVoxelsY(uint8_t x, uint8_t z,
                                                         uint8_t value) {
  Error const error{AccessError(IsInside(x, z))};
  if (error == Error::kNone) {
    SetVoxelsYFast(x, z, value);
  }
  return error;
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
template <uint8_t DataPin, uint8_t ClockPin, uint8_t StoragePin>
Error LedCube<DataPin, ClockPin, StoragePin>::GetVoxelsZ(uint8_t x, uint8_t y,
                                                         uint8_t* value) {
  Error const error{AccessError(IsInside(x, y))};
  if (error == Error::kNone) {
    *value = GetVoxelsZFast(x, y);
  }
  return error;
}

/*!
 * \brief Writes the voxels along z at `x` and `y` of the next frame.
 *
 * \param[in] x X-axis coordinate.
 * \param[in] y Y-axis coordinate.
 * \param[in] value The voxels, a bit each, the voxel at z = 0 in bit 0, set to
 *                  light it.
 * \return Error::kNone; Error::kWrongState while next_frame_ready(), as
 *         Update() may then copy into the next frame; else Error::kOutOfRange
 *         if a coordinate lies beyond the cube.
 */
template <uint8_t DataPin, uint8_t ClockPin, uint8_t StoragePin>
Error LedCube<DataPin, ClockPin, StoragePin>::SetVoxelsZ(uint8_t x, uint8_t y,
                                                         uint8_t value) {
  Error const error{AccessError(IsInside(x, y))};
  if (error == Error::kNone) {
    SetVoxelsZFast(x, y, value);
  }
  return error;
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
template <uint8_t DataPin, uint8_t ClockPin, uint8_t StoragePin>
uint8_t LedCube<DataPin, ClockPin, StoragePin>::GetVoxelsXFast(uint8_t y,
                                                               uint8_t z) {
  return NextFrame()[y][z];
}

/*!
 * \brief Writes the voxels along x at `y` and `z` of the next frame, unchecked.
 *
 * \param[in] y Y-axis coordinate.
 * \param[in] z Z-axis coordinate.
 * \param[in] value The voxels, a bit each, the voxel at x = 0 in bit 0, set to
 *                  light it.
 * \pre As SetVoxelFast().
 */
template <uint8_t DataPin, uint8_t ClockPin, uint8_t StoragePin>
void LedCube<DataPin, ClockPin, StoragePin>::SetVoxelsXFast(uint8_t y,
                                                            uint8_t z,
                                                            uint8_t value) {
  NextFrame()[y][z] = value;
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
template <uint8_t DataPin, uint8_t ClockPin, uint8_t StoragePin>
uint8_t LedCube<DataPin, ClockPin, StoragePin>::GetVoxelsYFast(uint8_t x,
                                                               uint8_t z) {
  uint8_t value{0u};
  for (uint8_t y{0u}; y < kLedsPerSide; y++) {
    value = utl::Bit<uint8_t>::WriteBit(
        value, y, utl::Bit<uint8_t>::ReadBit(NextFrame()[y][z], x));
  }
  return value;
}

/*!
 * \brief Writes the voxels along y at `x` and `z` of the next frame, unchecked.
 *
 * \param[in] x X-axis coordinate.
 * \param[in] z Z-axis coordinate.
 * \param[in] value The voxels, a bit each, the voxel at y = 0 in bit 0, set to
 *                  light it.
 * \pre As SetVoxelFast().
 */
template <uint8_t DataPin, uint8_t ClockPin, uint8_t StoragePin>
void LedCube<DataPin, ClockPin, StoragePin>::SetVoxelsYFast(uint8_t x,
                                                            uint8_t z,
                                                            uint8_t value) {
  for (uint8_t y{0u}; y < kLedsPerSide; y++) {
    WriteVoxelFast(x, y, z, utl::Bit<uint8_t>::ReadBit(value, y));
  }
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
template <uint8_t DataPin, uint8_t ClockPin, uint8_t StoragePin>
uint8_t LedCube<DataPin, ClockPin, StoragePin>::GetVoxelsZFast(uint8_t x,
                                                               uint8_t y) {
  uint8_t value{0u};
  for (uint8_t z{0u}; z < kLedsPerSide; z++) {
    value = utl::Bit<uint8_t>::WriteBit(
        value, z, utl::Bit<uint8_t>::ReadBit(NextFrame()[y][z], x));
  }
  return value;
}

/*!
 * \brief Writes the voxels along z at `x` and `y` of the next frame, unchecked.
 *
 * \param[in] x X-axis coordinate.
 * \param[in] y Y-axis coordinate.
 * \param[in] value The voxels, a bit each, the voxel at z = 0 in bit 0, set to
 *                  light it.
 * \pre As SetVoxelFast().
 */
template <uint8_t DataPin, uint8_t ClockPin, uint8_t StoragePin>
void LedCube<DataPin, ClockPin, StoragePin>::SetVoxelsZFast(uint8_t x,
                                                            uint8_t y,
                                                            uint8_t value) {
  for (uint8_t z{0u}; z < kLedsPerSide; z++) {
    WriteVoxelFast(x, y, z, utl::Bit<uint8_t>::ReadBit(value, z));
  }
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
template <uint8_t DataPin, uint8_t ClockPin, uint8_t StoragePin>
Error LedCube<DataPin, ClockPin, StoragePin>::SetPlane(Axis axis,
                                                       uint8_t index) {
  Error const error{AccessError(IsPlane(axis, index))};
  if (error == Error::kNone) {
    WritePlane(axis, index, true);
  }
  return error;
}

/*!
 * \brief Darkens every voxel of the plane across `axis` at `index` in the next
 *        frame.
 *
 * \param[in] axis The axis the plane lies across: across kZ it is a layer.
 * \param[in] index Its coordinate along `axis`.
 * \return As SetPlane().
 */
template <uint8_t DataPin, uint8_t ClockPin, uint8_t StoragePin>
Error LedCube<DataPin, ClockPin, StoragePin>::ClearPlane(Axis axis,
                                                         uint8_t index) {
  Error const error{AccessError(IsPlane(axis, index))};
  if (error == Error::kNone) {
    WritePlane(axis, index, false);
  }
  return error;
}

// Lights or darkens the plane across `axis` at `index` of the next frame, a
// named axis and an index within the cube. Across Y and Z the plane is whole
// bytes of the frame, across X one bit of each.
template <uint8_t DataPin, uint8_t ClockPin, uint8_t StoragePin>
void LedCube<DataPin, ClockPin, StoragePin>::WritePlane(Axis axis,
                                                        uint8_t index,
                                                        bool lit) {
  Frame& frame{NextFrame()};
  uint8_t const voxels{lit ? kAllLit : uint8_t{0u}};
  switch (axis) {
    case Axis::kX:
      for (Row& row : frame) {
        for (uint8_t& along_x : row) {
          along_x = utl::Bit<uint8_t>::WriteBit(along_x, index, lit);
        }
      }
      break;
    case Axis::kY:
      frame[index].fill(voxels);
      break;
    default:  // Axis::kZ, as IsPlane() lets no other through.
      for (Row& row : frame) {
        row[index] = voxels;
      }
      break;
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
 * \brief Send data to shift registers.
 *
 * This function shifts the given data to the shift registers 74HC595.
 *
 * \param[in] data Data (Byte) to send.
 */
template <uint8_t DataPin, uint8_t ClockPin, uint8_t StoragePin>
void LedCube<DataPin, ClockPin, StoragePin>::SendData(uint8_t data) {
  // The most significant bit first. Always that bit, the rest moved up after
  // it: a bit by a number that changes takes the AVR a loop of shifts.
  constexpr uint8_t kFirstBit{kShiftRegisterWidth - 1u};
  uint8_t rest{data};
  for (uint8_t sent{0u}; sent < kShiftRegisterWidth; sent++) {
    DataOutput::Write(utl::Bit<uint8_t>::ReadBit(rest, kFirstBit) ? HIGH : LOW);
    ClockOutput::Write(HIGH);
    ClockOutput::Write(LOW);
    rest = utl::Bit<uint8_t>::ShiftUp(rest, 1u);
  }
}

/*!
 * \brief Show a given layer on the cube.
 *
 * This function shows a given layer on the cube.
 *
 * \param[in] layer Layer which should be shown on the cube.
 * \pre `layer` < kLayers, as Update() ensures.
 */
template <uint8_t DataPin, uint8_t ClockPin, uint8_t StoragePin>
void LedCube<DataPin, ClockPin, StoragePin>::ShowLayer(uint8_t layer) {
  /* put on given layer */
  SendData(utl::Bit<uint8_t>::ToMask(layer));
  /* send the layer data to the shift registers */
  // Taken once: through CurrentFrame() the AVR finds the frame anew per row.
  Frame const& shown{CurrentFrame()};
  for (uint8_t y{0u}; y < kLedsPerSide; y++) {
    SendData(shown[y][layer]);
  }
  // toggle storage pin
  StorageOutput::Write(HIGH);
  StorageOutput::Write(LOW);
}

/*!
 * \brief Shows the next frame and starts the one after it as a copy of it.
 *
 * A sketch draws the frame after on what it sees, not on the frame before.
 */
template <uint8_t DataPin, uint8_t ClockPin, uint8_t StoragePin>
void LedCube<DataPin, ClockPin, StoragePin>::ShowNextFrame() {
  SwitchBufferPointer();
  NextFrame() = CurrentFrame();
}

/*!
 * \brief Switch the two frame buffers.
 *
 * This function switches the two frame buffers CubeBuffer1 and CubeBuffer2.
 */
template <uint8_t DataPin, uint8_t ClockPin, uint8_t StoragePin>
void LedCube<DataPin, ClockPin, StoragePin>::SwitchBufferPointer() {
  current_frame_ = NextFrameIndex();
}

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_LEDCUBE_H_

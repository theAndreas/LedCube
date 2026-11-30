// Copyright 2017 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief LedCube, which drives an 8x8x8 LED cube through 74HC595 shift
 *        registers.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_LEDCUBE_H_
#define LEDCUBE_SRC_LEDCUBE_LEDCUBE_H_

// The AVR has no standard library, so the ETL is told so before its first
// header; a sketch that includes the ETL itself before this header defines it.
#ifndef ETL_NO_STL
#define ETL_NO_STL
#endif

#include <Embedded_Template_Library.h>
#include <etl/array.h>
#include <stdint.h>

#include "Arduino.h"
#include "ledcube/Bit.h"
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
  using Row = etl::array<uint8_t, kLedsPerSide>;
  using Frame = etl::array<Row, kLedsPerSide>;

  // The two frames: the one shown and the one drawn into for after it.
  static constexpr uint8_t kFrames{2u};
  static constexpr uint8_t kAllLit{0xFFu};

  uint8_t current_layer_{0u};
  CubeState state_{CubeState::kNone};
  // The index of the frame shown; the other is the next.
  uint8_t current_frame_{0u};
  etl::array<Frame, kFrames> frames_{};
  bool next_frame_ready_{false};
  bool next_frame_time_elapsed_{false};

  static constexpr bool IsInside(uint8_t coordinate) {
    return coordinate < kLedsPerSide;
  }
  static constexpr bool IsInside(uint8_t first, uint8_t second) {
    return IsInside(first) && IsInside(second);
  }
  static constexpr bool IsInside(uint8_t x, uint8_t y, uint8_t z) {
    return IsInside(x, y) && IsInside(z);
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

 public:
  // get methods
  uint8_t current_layer() { return current_layer_; }
  CubeState state() { return state_; }
  bool next_frame_ready() { return next_frame_ready_; }
  bool next_frame_time_elapsed() { return next_frame_time_elapsed_; }

  // set methods
  LEDCUBE_NODISCARD Error SetNextFrameReady();
  LEDCUBE_NODISCARD Error SetNextFrameTimeElapsed();

  // methods
  void Begin();
  LEDCUBE_NODISCARD Error Start();
  LEDCUBE_NODISCARD Error Stop();
  void Update();

  LEDCUBE_NODISCARD Error SetVoxel(uint8_t, uint8_t, uint8_t);
  LEDCUBE_NODISCARD Error ClearVoxel(uint8_t, uint8_t, uint8_t);
  LEDCUBE_NODISCARD Error WriteVoxel(uint8_t, uint8_t, uint8_t, bool);
  LEDCUBE_NODISCARD Error GetVoxel(uint8_t, uint8_t, uint8_t, bool*);

  void SetVoxelFast(uint8_t x, uint8_t y, uint8_t z) {
    NextFrame()[y][z] = Bit<uint8_t>::SetBit(NextFrame()[y][z], x);
  }
  void ClearVoxelFast(uint8_t x, uint8_t y, uint8_t z) {
    NextFrame()[y][z] = Bit<uint8_t>::ClearBit(NextFrame()[y][z], x);
  }
  void WriteVoxelFast(uint8_t x, uint8_t y, uint8_t z, bool value) {
    NextFrame()[y][z] = Bit<uint8_t>::WriteBit(NextFrame()[y][z], x, value);
  }
  uint8_t GetVoxelFast(uint8_t x, uint8_t y, uint8_t z) {
    return Bit<uint8_t>::ReadBit(CurrentFrame()[y][z], x) ? uint8_t{1u}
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

  void ClearVoxels() { NextFrame() = Frame{}; }
  void SetVoxels() {
    for (Row& row : NextFrame()) {
      row.fill(kAllLit);
    }
  }

  void CopyCurrentFrameToNextFrame() { NextFrame() = CurrentFrame(); }
};

/*!
 * \brief Initialization of the Led Cube hardware.
 *
 * This function initializes the IO hardware and the shift registers 74HC595.
 */
template <uint8_t DataPin, uint8_t ClockPin, uint8_t StoragePin>
void LedCube<DataPin, ClockPin, StoragePin>::Begin() {
  state_ = CubeState::kInit;
  ClearCube();
  DataOutput::Begin();
  ClockOutput::Begin();
  StorageOutput::Begin();
  state_ = CubeState::kReady;
}

/*!
 * \brief Starts the led cube showing a frame.
 *
 * This function starts with showing the current buffer on the led cube
 * therefore Update() has to be called periodically.
 *
 * \return Error::kNone, or Error::kWrongState if the state forbids the call.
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
 * \brief Stops the led cube showing a frame.
 *
 * \return Error::kNone, or Error::kWrongState if the state forbids the call.
 */
template <uint8_t DataPin, uint8_t ClockPin, uint8_t StoragePin>
Error LedCube<DataPin, ClockPin, StoragePin>::Stop() {
  if (state_ == CubeState::kRunning) {
    state_ = CubeState::kStopped;
    return Error::kNone;
  }
  return Error::kWrongState;
}

/*!
 * \brief Show layer which is the next in line.
 *
 * This function shows one layer of the current frame on the cube has to be
 * called periodically.
 */
template <uint8_t DataPin, uint8_t ClockPin, uint8_t StoragePin>
void LedCube<DataPin, ClockPin, StoragePin>::Update() {
  if (state_ == CubeState::kRunning) {
    if (current_layer_ >= kLayers) {
      current_layer_ = 0;
      /* is next frame ready to show? */
      if (next_frame_ready_ && next_frame_time_elapsed_) {
        ShowNextFrame();
        next_frame_ready_ = false;
        next_frame_time_elapsed_ = false;
      }
    }
    ShowLayer(current_layer_);
    current_layer_++;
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
 * \brief Set a given voxel in the frame buffer.
 *
 * \param[in] x X-axis coordinate.
 * \param[in] y Y-axis coordinate.
 * \param[in] z Z-axis coordinate.
 * \return Error::kNone, or Error::kOutOfRange if a coordinate lies beyond the
 *         cube.
 */
template <uint8_t DataPin, uint8_t ClockPin, uint8_t StoragePin>
Error LedCube<DataPin, ClockPin, StoragePin>::SetVoxel(uint8_t x, uint8_t y,
                                                       uint8_t z) {
  if (!IsInside(x, y, z)) {
    return Error::kOutOfRange;
  }
  SetVoxelFast(x, y, z);
  return Error::kNone;
}

/*!
 * \brief Clear a given voxel in the frame buffer.
 *
 * \param[in] x X-axis coordinate.
 * \param[in] y Y-axis coordinate.
 * \param[in] z Z-axis coordinate.
 * \return Error::kNone, or Error::kOutOfRange if a coordinate lies beyond the
 *         cube.
 */
template <uint8_t DataPin, uint8_t ClockPin, uint8_t StoragePin>
Error LedCube<DataPin, ClockPin, StoragePin>::ClearVoxel(uint8_t x, uint8_t y,
                                                         uint8_t z) {
  if (!IsInside(x, y, z)) {
    return Error::kOutOfRange;
  }
  ClearVoxelFast(x, y, z);
  return Error::kNone;
}

/*!
 * \brief Set given voxel to a given value in the frame buffer.
 *
 * \param[in] x X-axis coordinate.
 * \param[in] y Y-axis coordinate.
 * \param[in] z Z-axis coordinate.
 * \param[in] value Voxel of value on or off.
 * \return Error::kNone, or Error::kOutOfRange if a coordinate lies beyond the
 *         cube.
 */
template <uint8_t DataPin, uint8_t ClockPin, uint8_t StoragePin>
Error LedCube<DataPin, ClockPin, StoragePin>::WriteVoxel(uint8_t x, uint8_t y,
                                                         uint8_t z,
                                                         bool value) {
  if (!IsInside(x, y, z)) {
    return Error::kOutOfRange;
  }
  WriteVoxelFast(x, y, z, value);
  return Error::kNone;
}

/*!
 * \brief Get a given voxel of the frame buffer.
 *
 * \param[in] x X-axis coordinate.
 * \param[in] y Y-axis coordinate.
 * \param[in] z Z-axis coordinate.
 * \param[out] value Voxel of value on or off.
 * \return Error::kNone, or Error::kOutOfRange if a coordinate lies beyond the
 *         cube.
 */
template <uint8_t DataPin, uint8_t ClockPin, uint8_t StoragePin>
Error LedCube<DataPin, ClockPin, StoragePin>::GetVoxel(uint8_t x, uint8_t y,
                                                       uint8_t z, bool* value) {
  if (!IsInside(x, y, z)) {
    return Error::kOutOfRange;
  }
  *value = GetVoxelFast(x, y, z) != 0u;
  return Error::kNone;
}

/*!
 * \brief Get a all voxels from the x-axis of the frame buffer.
 *
 * \param[in] y Y-axis coordinate.
 * \param[in] z Z-axis coordinate.
 * \param[out] value Voxels with value on or off.
 * \return Error::kNone, or Error::kOutOfRange if a coordinate lies beyond the
 *         cube.
 */
template <uint8_t DataPin, uint8_t ClockPin, uint8_t StoragePin>
Error LedCube<DataPin, ClockPin, StoragePin>::GetVoxelsX(uint8_t y, uint8_t z,
                                                         uint8_t* value) {
  if (!IsInside(y, z)) {
    return Error::kOutOfRange;
  }
  *value = GetVoxelsXFast(y, z);
  return Error::kNone;
}

/*!
 * \brief Set all voxels from the x-axis in the frame buffer with a given value.
 *
 * \param[in] y Y-axis coordinate.
 * \param[in] z Z-axis coordinate.
 * \param[in] value Voxels with value on or off.
 * \return Error::kNone, or Error::kOutOfRange if a coordinate lies beyond the
 *         cube.
 */
template <uint8_t DataPin, uint8_t ClockPin, uint8_t StoragePin>
Error LedCube<DataPin, ClockPin, StoragePin>::SetVoxelsX(uint8_t y, uint8_t z,
                                                         uint8_t value) {
  if (!IsInside(y, z)) {
    return Error::kOutOfRange;
  }
  SetVoxelsXFast(y, z, value);
  return Error::kNone;
}

/*!
 * \brief Get a all voxels from the y-axis of the frame buffer.
 *
 * \param[in] x X-axis coordinate.
 * \param[in] z Z-axis coordinate.
 * \param[out] value Voxels with value on or off.
 * \return Error::kNone, or Error::kOutOfRange if a coordinate lies beyond the
 *         cube.
 */
template <uint8_t DataPin, uint8_t ClockPin, uint8_t StoragePin>
Error LedCube<DataPin, ClockPin, StoragePin>::GetVoxelsY(uint8_t x, uint8_t z,
                                                         uint8_t* value) {
  if (!IsInside(x, z)) {
    return Error::kOutOfRange;
  }
  *value = GetVoxelsYFast(x, z);
  return Error::kNone;
}

/*!
 * \brief Set all voxels from the y-axis in the frame buffer with a given value.
 *
 * \param[in] x X-axis coordinate.
 * \param[in] z Z-axis coordinate.
 * \param[in] value Voxels with value on or off.
 * \return Error::kNone, or Error::kOutOfRange if a coordinate lies beyond the
 *         cube.
 */
template <uint8_t DataPin, uint8_t ClockPin, uint8_t StoragePin>
Error LedCube<DataPin, ClockPin, StoragePin>::SetVoxelsY(uint8_t x, uint8_t z,
                                                         uint8_t value) {
  if (!IsInside(x, z)) {
    return Error::kOutOfRange;
  }
  SetVoxelsYFast(x, z, value);
  return Error::kNone;
}

/*!
 * \brief Get a all voxels from the z-axis of the frame buffer.
 *
 * \param[in] x X-axis coordinate.
 * \param[in] y Y-axis coordinate.
 * \param[out] value Voxels with value on or off.
 * \return Error::kNone, or Error::kOutOfRange if a coordinate lies beyond the
 *         cube.
 */
template <uint8_t DataPin, uint8_t ClockPin, uint8_t StoragePin>
Error LedCube<DataPin, ClockPin, StoragePin>::GetVoxelsZ(uint8_t x, uint8_t y,
                                                         uint8_t* value) {
  if (!IsInside(x, y)) {
    return Error::kOutOfRange;
  }
  *value = GetVoxelsZFast(x, y);
  return Error::kNone;
}

/*!
 * \brief Set all voxels from the z-axis in the frame buffer with a given value.
 *
 * \param[in] x X-axis coordinate.
 * \param[in] y Y-axis coordinate.
 * \param[in] value Voxels with value on or off.
 * \return Error::kNone, or Error::kOutOfRange if a coordinate lies beyond the
 *         cube.
 */
template <uint8_t DataPin, uint8_t ClockPin, uint8_t StoragePin>
Error LedCube<DataPin, ClockPin, StoragePin>::SetVoxelsZ(uint8_t x, uint8_t y,
                                                         uint8_t value) {
  if (!IsInside(x, y)) {
    return Error::kOutOfRange;
  }
  SetVoxelsZFast(x, y, value);
  return Error::kNone;
}

/*!
 * \brief Get a all voxels from the x-axis of the frame buffer.
 *
 * No check for out of bounds.
 *
 * \param[in] y Y-axis coordinate.
 * \param[in] z Z-axis coordinate.
 * \return The voxels, a bit each, set where on.
 */
template <uint8_t DataPin, uint8_t ClockPin, uint8_t StoragePin>
uint8_t LedCube<DataPin, ClockPin, StoragePin>::GetVoxelsXFast(uint8_t y,
                                                               uint8_t z) {
  return CurrentFrame()[y][z];
}

/*!
 * \brief Set all voxels from the x-axis in the frame buffer with a given value.
 *
 * No check for out of bounds.
 *
 * \param[in] y Y-axis coordinate.
 * \param[in] z Z-axis coordinate.
 * \param[in] value Voxels with value on or off.
 */
template <uint8_t DataPin, uint8_t ClockPin, uint8_t StoragePin>
void LedCube<DataPin, ClockPin, StoragePin>::SetVoxelsXFast(uint8_t y,
                                                            uint8_t z,
                                                            uint8_t value) {
  NextFrame()[y][z] = value;
}

/*!
 * \brief Get a all voxels from the y-axis of the frame buffer.
 *
 * No check for out of bounds.
 *
 * \param[in] x X-axis coordinate.
 * \param[in] z Z-axis coordinate.
 * \return The voxels, a bit each, set where on.
 */
template <uint8_t DataPin, uint8_t ClockPin, uint8_t StoragePin>
uint8_t LedCube<DataPin, ClockPin, StoragePin>::GetVoxelsYFast(uint8_t x,
                                                               uint8_t z) {
  uint8_t value{0u};
  for (uint8_t y{0u}; y < kLedsPerSide; y++) {
    value = Bit<uint8_t>::WriteBit(
        value, y, Bit<uint8_t>::ReadBit(CurrentFrame()[y][z], x));
  }
  return value;
}

/*!
 * \brief Set all voxels from the y-axis in the frame buffer with a given value.
 *
 * No check for out of bounds.
 *
 * \param[in] x X-axis coordinate.
 * \param[in] z Z-axis coordinate.
 * \param[in] value Voxels with value on or off.
 */
template <uint8_t DataPin, uint8_t ClockPin, uint8_t StoragePin>
void LedCube<DataPin, ClockPin, StoragePin>::SetVoxelsYFast(uint8_t x,
                                                            uint8_t z,
                                                            uint8_t value) {
  for (uint8_t y{0u}; y < kLedsPerSide; y++) {
    WriteVoxelFast(x, y, z, Bit<uint8_t>::ReadBit(value, y));
  }
}

/*!
 * \brief Get a all voxels from the z-axis of the frame buffer.
 *
 * No check for out of bounds.
 *
 * \param[in] x X-axis coordinate.
 * \param[in] y Y-axis coordinate.
 */
template <uint8_t DataPin, uint8_t ClockPin, uint8_t StoragePin>
uint8_t LedCube<DataPin, ClockPin, StoragePin>::GetVoxelsZFast(uint8_t x,
                                                               uint8_t y) {
  uint8_t value{0u};
  for (uint8_t z{0u}; z < kLedsPerSide; z++) {
    value = Bit<uint8_t>::WriteBit(
        value, z, Bit<uint8_t>::ReadBit(CurrentFrame()[y][z], x));
  }
  return value;
}

/*!
 * \brief Set all voxels from the z-axis in the frame buffer with a given value.
 *
 * No check for out of bounds.
 *
 * \param[in] x X-axis coordinate.
 * \param[in] y Y-axis coordinate.
 * \param[in] value Voxels with value on or off.
 */
template <uint8_t DataPin, uint8_t ClockPin, uint8_t StoragePin>
void LedCube<DataPin, ClockPin, StoragePin>::SetVoxelsZFast(uint8_t x,
                                                            uint8_t y,
                                                            uint8_t value) {
  for (uint8_t z{0u}; z < kLedsPerSide; z++) {
    WriteVoxelFast(x, y, z, Bit<uint8_t>::ReadBit(value, z));
  }
}

/*!
 * \brief Set next frame to ready state.
 *
 * \return Error::kNone, or Error::kWrongState if the state forbids the call.
 */
template <uint8_t DataPin, uint8_t ClockPin, uint8_t StoragePin>
Error LedCube<DataPin, ClockPin, StoragePin>::SetNextFrameReady() {
  if (state_ != CubeState::kRunning) {
    return Error::kWrongState;
  }
  next_frame_ready_ = true;
  return Error::kNone;
}

/*!
 * \brief Set next frame time elapsed.
 *
 * \return Error::kNone, or Error::kWrongState if the state forbids the call.
 */
template <uint8_t DataPin, uint8_t ClockPin, uint8_t StoragePin>
Error LedCube<DataPin, ClockPin, StoragePin>::SetNextFrameTimeElapsed() {
  if (state_ != CubeState::kRunning) {
    return Error::kWrongState;
  }
  next_frame_time_elapsed_ = true;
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
  // The most significant bit first.
  for (uint8_t position{kShiftRegisterWidth}; position > 0u; position--) {
    uint8_t const bit{static_cast<uint8_t>(position - 1u)};
    DataOutput::Write(Bit<uint8_t>::ReadBit(data, bit) ? HIGH : LOW);
    ClockOutput::Write(HIGH);
    ClockOutput::Write(LOW);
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
  SendData(Bit<uint8_t>::ToMask(layer));
  /* send the layer data to the shift registers */
  for (uint8_t y{0u}; y < kLedsPerSide; y++) {
    SendData(CurrentFrame()[y][layer]);
  }
  // toggle storage pin
  StorageOutput::Write(HIGH);
  StorageOutput::Write(LOW);
}

/*!
 * \brief Show next frame on the cube.
 *
 * This function activates the next frame only if next frame is ready function
 * is called from timer interrupt normally.
 */
template <uint8_t DataPin, uint8_t ClockPin, uint8_t StoragePin>
void LedCube<DataPin, ClockPin, StoragePin>::ShowNextFrame() {
  SwitchBufferPointer();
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

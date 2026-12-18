// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief The two images of a LedCube, frames or pictures, and what differs
 *        between them in showing them.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_IMAGES_H_
#define LEDCUBE_SRC_LEDCUBE_IMAGES_H_

#include <Utl.h>
#include <stdint.h>
#include <utl/array.h>
#include <utl/status.h>

#include "ledcube/Error.h"
#include "ledcube/picture/Picture.h"
#include "ledcube/picture/level.h"

namespace ledcube {

/*! \cond */
namespace internal {

/*
 * The two images of a LedCube, frames or pictures, as its timer shows, and
 * what differs between the two in showing them: the one shown and the next,
 * which Swap() makes the one shown. A frame is copied into the next at once,
 * 64 bytes; a picture by CopyIfPending(), after Swap(), as its 256 bytes take
 * longer than the interrupt that swaps can wait.
 */
template <typename Image>
class Images {
 public:
  Image& Current() & { return images_[current_]; }
  Image& Next() & { return images_[NextIndex()]; }

  // Shows the next image and starts the one after it as a copy of it; returns
  // whether it copied.
  bool Swap() {
    current_ = NextIndex();
    Next() = Current();
    return true;
  }

  // Returns whether it copied: never, as Swap() does.
  static constexpr bool CopyIfPending() { return false; }

  // Shifts the layer `layer` in, which Timer shows at once or leaves to
  // LightLayer(), as its brightness asks.
  template <typename Timer, typename Chain>
  void ShowLayer(uint8_t layer) {
    Chain::ShiftLayer(Current(), layer);
    Timer::template Show<Chain>(Timer::Brightness());
  }

  /*
   * Shows the layer left waiting; returns whether it copied, never. Of
   * `next_layer`, the layer Update() counted on to after it shifted the one
   * waiting, only a picture's reads which that was: a frame waits whole.
   */
  template <typename Timer, typename Chain>
  static bool LightLayer(uint8_t const volatile& /*next_layer*/) {
    Chain::Show();
    Timer::SetLayerWaiting(false);
    return false;
  }

  // Sets the brightness of Timer, which takes each level up to its full.
  template <typename Timer>
  static utl::Status SetBrightness(uint8_t level) {
    Timer::SetBrightness(level);
    return utl::Status::Ok();
  }

 private:
  static constexpr uint8_t kImages{2u};

  uint8_t NextIndex() const {
    return static_cast<uint8_t>(kImages - 1u - current_);
  }

  uint8_t current_{0u};
  utl::array<Image, kImages> images_{};
};

template <>
class Images<Picture> {
 public:
  Picture& Current() & { return images_[current_]; }
  Picture& Next() & { return images_[NextIndex()]; }

  // Shows the next picture; CopyIfPending() starts the one after it as a copy.
  bool Swap() {
    current_ = NextIndex();
    copy_pending_ = true;
    return false;
  }

  // Starts the next picture as a copy of the one shown, once after Swap();
  // returns whether it copied.
  bool CopyIfPending() {
    bool const pending{copy_pending_};
    if (pending) {
      Next() = Current();
      copy_pending_ = false;
    }
    return pending;
  }

  // Leaves the planes of the layer `layer` to Timer.
  template <typename Timer, typename Chain>
  void ShowLayer(uint8_t layer) {
    Timer::template ShowPlanes<Chain>(Current(), layer);
  }

  /*
   * Shows the plane that waits; returns whether it copied. A picture just
   * swapped it copies after the first plane of the layer, whose slice is the
   * longest, so that the copy of its 256 bytes delays no plane's start.
   */
  template <typename Timer, typename Chain>
  bool LightLayer(uint8_t const volatile& next_layer) {
    uint8_t const layer{static_cast<uint8_t>(next_layer - 1u)};
    uint8_t const plane{Timer::template LightPlane<Chain>(Current(), layer)};
    bool const first{plane == (kBitPlanes - 1u)};
    return first && CopyIfPending();
  }

  // Sets the brightness of Timer, unless it is below the least it takes.
  template <typename Timer>
  static utl::Status SetBrightness(uint8_t level) {
    if (!Timer::TakesLevel(level)) {
      return Error::kOutOfRange;
    }
    Timer::SetBrightness(level);
    return utl::Status::Ok();
  }

 private:
  static constexpr uint8_t kImages{2u};

  uint8_t NextIndex() const {
    return static_cast<uint8_t>(kImages - 1u - current_);
  }

  uint8_t current_{0u};
  bool copy_pending_{false};
  utl::array<Picture, kImages> images_{};
};

}  // namespace internal
/*! \endcond */

}  // namespace ledcube

#endif  // LEDCUBE_SRC_LEDCUBE_IMAGES_H_

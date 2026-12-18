// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// A cube as a Player or a Playlist drives it, for the tests on the host.

#ifndef LEDCUBE_TEST_SUPPORT_FAKES_CUBEFAKE_H_
#define LEDCUBE_TEST_SUPPORT_FAKES_CUBEFAKE_H_

#include <Utl.h>
#include <stdint.h>
#include <utl/status.h>

#include "ledcube/Error.h"
#include "ledcube/Frame.h"
#include "ledcube/picture/Picture.h"

namespace ledcube {

/*
 * Draw() lends its image, a Frame or as a cube with BAM a Picture, unless one
 * waits to be shown, as LedCube's does, and SetNextFrameReady() marks it
 * waiting, unless the cube does not run. A drawing of one bit on a picture is
 * laid at the full level, as LedCube lays it.
 */
template <typename Image>
struct BasicCubeFake {
  template <typename Drawing>
  utl::Status Draw(Drawing const& drawing) {
    if (waiting) {
      return Error::kWrongState;
    }
    DrawOn(frame, drawing, uint8_t{0u});
    return utl::Status::Ok();
  }

  // A drawing on the image itself; taken where it can be, as it takes a
  // uint8_t exactly.
  template <typename Drawing>
  static auto DrawOn(Image& image, Drawing const& drawing,
                     uint8_t /*preferred*/) -> decltype(drawing(image)) {
    return drawing(image);
  }
  template <typename Drawing>
  static void DrawOn(Picture& picture, Drawing const& drawing,
                     uint16_t /*One bit*/) {
    internal::DrawOneBit(picture, drawing);
  }

  utl::Status SetNextFrameReady() {
    if (!running) {
      return Error::kWrongState;
    }
    waiting = true;
    ++frames_marked;
    return utl::Status::Ok();
  }

  // The image it lends, named so for the many tests of a Frame.
  Image frame{};
  bool waiting{false};
  bool running{true};
  uint8_t frames_marked{0u};
};

using CubeFake = BasicCubeFake<Frame>;
using PictureCubeFake = BasicCubeFake<Picture>;

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FAKES_CUBEFAKE_H_

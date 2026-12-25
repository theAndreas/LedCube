// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/component/PlaylistTest.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_COMPONENT_PLAYLISTFIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_COMPONENT_PLAYLISTFIXTURE_H_

#include <Utl.h>
#include <avr/pgmspace.h>
#include <stdint.h>
#include <utl/array.h>
#include <utl/attributes.h>

#include "ledcube/Frame.h"
#include "ledcube/animation/Playlist.h"
#include "ledcube/animation/Transition.h"
#include "test/support/board.h"
#include "test/support/frames.h"

namespace ledcube {

// Lights the layer `Z` alone, a step each 10 ms; never done.
template <uint8_t Z>
class Layer {
 public:
  void Step() {}
  void Draw(Frame& frame) const {
    frame.ClearVoxels();
    for (uint8_t y{0u}; y < kLedsPerSide; y++) {
      frame.SetVoxelsX(y, Z, 0xFFu);
    }
  }
  [[nodiscard]] static bool IsDone() { return false; }
  [[nodiscard]] static uint16_t GetMillisecondsPerStep() { return 10u; }
};

// Lights the whole cube, a step each 10 ms; never done.
class AllLit {
 public:
  void Step() {}
  void Draw(Frame& frame) const {
    for (uint8_t z{0u}; z < kLedsPerSide; z++) {
      for (uint8_t y{0u}; y < kLedsPerSide; y++) {
        frame.SetVoxelsX(y, z, row_);
      }
    }
  }
  [[nodiscard]] static bool IsDone() { return false; }
  [[nodiscard]] static uint16_t GetMillisecondsPerStep() { return 10u; }

 private:
  // Each row whole.
  uint8_t row_{0xFFu};
};

using LayerPlaylist = Playlist<Layer<0>, Layer<1>, Layer<2>, Layer<3>>;

using IntoAllLitPlaylist = Playlist<Layer<0>, AllLit>;

class PlaylistTest : public CleanBoard {
 protected:
  // The voxels `frame` lights in the layer `z`.
  static uint8_t CountLitInLayer(Frame const& frame, uint8_t z) {
    uint8_t lit{0u};
    for (uint8_t y{0u}; y < kLedsPerSide; y++) {
      for (uint8_t x{0u}; x < kLedsPerSide; x++) {
        lit = static_cast<uint8_t>(lit + frame.GetVoxel(x, y, z));
      }
    }
    return lit;
  }

  /*
   * Plays `playlist` on `board` from loop(), started at the time 0, for 8
   * seconds, and returns the layers the cube shows halfway through each,
   * layer z as bit z.
   */
  template <typename Played>
  static utl::array<uint8_t, 8> LayersEachSecond(Board& board,
                                                 Played& playlist) {
    auto const loop{[&playlist, &board](uint32_t now) {
      utl::Discard(playlist.Update(board.cube(), now));
    }};
    utl::array<uint8_t, 8> layers{};
    board.Run(500u, loop);
    for (uint8_t& shown : layers) {
      shown = LitLayers(SeenOverARefresh(board, loop));
      board.Run(1000u - Board::kMillisecondsPerRefresh, loop);
    }
    return layers;
  }
};

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_COMPONENT_PLAYLISTFIXTURE_H_

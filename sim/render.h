// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*
 * A frame as text, for the simulator's terminal. The front, the left and the
 * top are those the library names: the front is x = 0, the left y = 0, the
 * top layer z = 7. A lit voxel is `#`, a dark one `.`, and each line ends in
 * a line feed.
 */

#ifndef LEDCUBE_SIM_RENDER_H_
#define LEDCUBE_SIM_RENDER_H_

#include <string>

#include "ledcube/Frame.h"

namespace ledcube::sim {

/*
 * Returns the layers of `frame` side by side, z = 0 at the left, below a line
 * that names them. Each is seen from above, as from in front of the cube: the
 * front at the bottom, the left at the left.
 */
std::string RenderLayers(Frame const& frame);

/*
 * Returns what is seen of `frame` from in front of it, below a line that says
 * so: the top layer at the top, the left at the left, and a voxel lit
 * wherever one is lit behind it.
 */
std::string RenderFront(Frame const& frame);

}  // namespace ledcube::sim

#endif  // LEDCUBE_SIM_RENDER_H_

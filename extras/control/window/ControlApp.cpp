// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*
 * The control program (roadmap.md W-3): the firmware of extras/firmware/ on a
 * simulated board, its cube drawn in 3D, or on a real one at a serial port,
 * with a panel and a console for its messages, in a window of wxWidgets. `make
 * control` builds and starts it.
 */

#include "extras/control/window/ControlApp.h"

#include <wx/app.h>

#include <random>

#include "extras/control/window/ControlFrame.h"

namespace control {

bool ControlApp::OnInit() {
  // A seed of its own at each start, as the noise of the open pin on the
  // board gives one, so that the effects of chance differ.
  std::random_device host{};
  auto* const frame{new ControlFrame{host()}};
  frame->Show();
  return true;
}

}  // namespace control

// wxWidgets' main(), which makes the application.
wxIMPLEMENT_APP(control::ControlApp);

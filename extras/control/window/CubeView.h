// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// The cube drawn in 3D, as the simulated board shows it.

#ifndef LEDCUBE_EXTRAS_CONTROL_WINDOW_CUBEVIEW_H_
#define LEDCUBE_EXTRAS_CONTROL_WINDOW_CUBEVIEW_H_

#include <stdint.h>
#include <wx/event.h>
#include <wx/gdicmn.h>
#include <wx/panel.h>
#include <wx/window.h>

#include "extras/control/view/projection.h"
#include "ledcube/Frame.h"

namespace control {

/*
 * A panel that draws the 512 LEDs of the cube, lit as the last look saw
 * them, at the brightness of message 2, and turns the cube as the pointer
 * drags it. wxWidgets reaches its handlers through Bind(), and owns it as a
 * child of its window.
 */
class CubeView : public wxPanel {
 public:
  explicit CubeView(wxWindow* parent);

  // Shows `seen`, what a look saw, at `brightness`.
  void Draw(ledcube::Frame const& seen, uint8_t brightness);

 private:
  void OnPaint(wxPaintEvent& event);
  void OnPress(wxMouseEvent& event);
  void OnDrag(wxMouseEvent& event);
  void OnRelease(wxMouseEvent& event);
  void OnCaptureLost(wxMouseCaptureLostEvent& event);

  ledcube::Frame seen_{};
  uint8_t brightness_{0u};
  ViewAngles view_{kFirstView};
  // Where the pointer was at the last event of a drag.
  wxPoint dragged_from_{};
};

}  // namespace control

#endif  // LEDCUBE_EXTRAS_CONTROL_WINDOW_CUBEVIEW_H_

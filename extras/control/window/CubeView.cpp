// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "extras/control/window/CubeView.h"

#include <stdint.h>
#include <wx/brush.h>
#include <wx/colour.h>
#include <wx/dcbuffer.h>
#include <wx/defs.h>
#include <wx/event.h>
#include <wx/gdicmn.h>
#include <wx/panel.h>
#include <wx/pen.h>
#include <wx/window.h>

#include <algorithm>
#include <cmath>

#include "extras/control/view/projection.h"
#include "extras/control/view/voxel_colour.h"
#include "ledcube/Frame.h"

namespace control {

namespace {

// Large enough for the cube to read at once, small enough beside the console.
constexpr int kLeastSide{480};

wxColour ToColour(Rgb colour) {
  return wxColour{colour.red, colour.green, colour.blue};
}

}  // namespace

CubeView::CubeView(wxWindow* parent)
    : wxPanel{parent, wxID_ANY, wxDefaultPosition,
              wxSize{kLeastSide, kLeastSide}} {
  // Painted whole on each Draw(), from a buffer, so that it does not flicker.
  SetBackgroundStyle(wxBG_STYLE_PAINT);
  Bind(wxEVT_PAINT, &CubeView::OnPaint, this);
  Bind(wxEVT_LEFT_DOWN, &CubeView::OnPress, this);
  Bind(wxEVT_MOTION, &CubeView::OnDrag, this);
  Bind(wxEVT_LEFT_UP, &CubeView::OnRelease, this);
  Bind(wxEVT_MOUSE_CAPTURE_LOST, &CubeView::OnCaptureLost, this);
}

void CubeView::Draw(ledcube::Frame const& seen, uint8_t brightness) {
  seen_ = seen;
  brightness_ = brightness;
  Refresh(false);
}

void CubeView::OnPaint(wxPaintEvent& /*event*/) {
  wxAutoBufferedPaintDC dc{this};
  dc.SetBackground(wxBrush{ToColour(kBackground)});
  dc.Clear();
  dc.SetPen(*wxTRANSPARENT_PEN);
  wxSize const size{GetClientSize()};
  for (ProjectedVoxel const& voxel :
       ProjectVoxels(view_, Viewport{size.GetWidth(), size.GetHeight()})) {
    bool const lit{
        seen_.GetVoxel(voxel.voxel_x, voxel.voxel_y, voxel.voxel_z) != 0u};
    dc.SetBrush(wxBrush{ToColour(VoxelColour(lit, brightness_))});
    wxPoint const centre{static_cast<int>(std::lround(voxel.x)),
                         static_cast<int>(std::lround(voxel.y))};
    int const radius{std::max(1, static_cast<int>(std::lround(voxel.radius)))};
    dc.DrawCircle(centre, radius);
  }
}

void CubeView::OnPress(wxMouseEvent& event) {
  dragged_from_ = event.GetPosition();
  CaptureMouse();
}

void CubeView::OnDrag(wxMouseEvent& event) {
  if (!event.Dragging() || !event.LeftIsDown()) {
    return;
  }
  wxPoint const now{event.GetPosition()};
  view_ = Turn(view_, Drag{now.x - dragged_from_.x, now.y - dragged_from_.y});
  dragged_from_ = now;
  Refresh(false);
}

void CubeView::OnRelease(wxMouseEvent& /*event*/) {
  if (HasCapture()) {
    ReleaseMouse();
  }
}

// The drag ends with the capture, which wxWidgets asks a handler of as it
// takes the pointer away, as to a dialog that opens.
void CubeView::OnCaptureLost(wxMouseCaptureLostEvent& /*event*/) {}

}  // namespace control

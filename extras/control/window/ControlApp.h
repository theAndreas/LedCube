// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// The application of the control program, which wxWidgets makes and runs.

#ifndef LEDCUBE_EXTRAS_CONTROL_WINDOW_CONTROLAPP_H_
#define LEDCUBE_EXTRAS_CONTROL_WINDOW_CONTROLAPP_H_

#include <wx/app.h>

namespace control {

/*
 * The application: it opens the main window, which wxWidgets destroys as it
 * closes, and the program ends with it. wxWidgets calls OnInit() through its
 * class, which is why the function is virtual (C-6).
 */
class ControlApp : public wxApp {
 public:
  bool OnInit() override;
};

}  // namespace control

// wxGetApp(), which wxIMPLEMENT_APP() defines, declared for every file.
wxDECLARE_APP(control::ControlApp);

#endif  // LEDCUBE_EXTRAS_CONTROL_WINDOW_CONTROLAPP_H_

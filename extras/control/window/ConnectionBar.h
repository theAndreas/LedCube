// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// The choice between the simulated board and one at a serial port.

#ifndef LEDCUBE_EXTRAS_CONTROL_WINDOW_CONNECTIONBAR_H_
#define LEDCUBE_EXTRAS_CONTROL_WINDOW_CONNECTIONBAR_H_

#include <wx/combobox.h>
#include <wx/panel.h>
#include <wx/window.h>

#include <functional>
#include <string>

namespace control {

/*
 * A list of the simulated board and the serial ports of the host, read anew
 * each time it opens, in which the path of another port can be typed, and the
 * button that connects to what it shows: choosing alone does not, as opening
 * a port resets the board.
 */
class ConnectionBar : public wxPanel {
 public:
  // Told the path of the port to connect to, empty for the simulated board.
  using Connect = std::function<void(std::string const& path)>;

  ConnectionBar(wxWindow* parent, Connect connect);

  // Shows the simulated board, as after a connection that failed.
  void ShowSimulation();

 private:
  void ListPorts();
  void ConnectToChosen();

  Connect connect_;
  wxComboBox* choice_;
};

}  // namespace control

#endif  // LEDCUBE_EXTRAS_CONTROL_WINDOW_CONNECTIONBAR_H_

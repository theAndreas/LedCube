// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// The window of the control program: the cube in 3D beside a console to the
// simulated board.

#ifndef LEDCUBE_EXTRAS_CONTROL_WINDOW_CONTROLFRAME_H_
#define LEDCUBE_EXTRAS_CONTROL_WINDOW_CONTROLFRAME_H_

#include <stdint.h>
#include <wx/event.h>
#include <wx/frame.h>
#include <wx/sizer.h>
#include <wx/textctrl.h>
#include <wx/timer.h>

#include <chrono>
#include <string>

#include "extras/control/board/SimulatedBoard.h"
#include "extras/control/window/ControlPanel.h"
#include "extras/control/window/CubeView.h"
#include "extras/control/window/MessageBuilder.h"

namespace control {

/*
 * The main window: it runs the firmware on a SimulatedBoard, by the time that
 * passes on the host, draws what the cube shows in a CubeView, and sends the
 * lines of its console to the board. Each answer is shown as it came, and
 * below it read back into names by DescribeAnswer(). The ControlPanel sends the
 * messages by its controls, and shows the answers in them. Create opens the
 * MessageBuilder, which writes a line into the console's input.
 */
class ControlFrame : public wxFrame {
 public:
  // Begins the board with `seed`, the noise of the open pin on the board.
  explicit ControlFrame(uint32_t seed);

 private:
  using Clock = std::chrono::steady_clock;

  void AddConsole(wxSizer& sizer);
  void Insert(std::string const& line);
  void SendInput();
  void Send(std::string const& line);
  std::string Exchange(std::string const& line);
  void RefreshPanel();
  void Print(std::string const& text);
  void OnTimer(wxTimerEvent& event);
  void OnClose(wxCloseEvent& event);

  SimulatedBoard board_;
  CubeView* cube_view_;
  ControlPanel* panel_;
  MessageBuilder* builder_;
  wxTextCtrl* output_{nullptr};
  wxTextCtrl* input_{nullptr};
  wxTimer timer_;
  Clock::time_point advanced_{Clock::now()};
  Clock::time_point refreshed_{Clock::now()};
};

}  // namespace control

#endif  // LEDCUBE_EXTRAS_CONTROL_WINDOW_CONTROLFRAME_H_

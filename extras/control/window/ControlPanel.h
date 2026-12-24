// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// The panel that sets by controls what the messages set.

#ifndef LEDCUBE_EXTRAS_CONTROL_WINDOW_CONTROLPANEL_H_
#define LEDCUBE_EXTRAS_CONTROL_WINDOW_CONTROLPANEL_H_

#include <stdint.h>
#include <wx/panel.h>
#include <wx/sizer.h>
#include <wx/statbox.h>
#include <wx/window.h>

#include <functional>
#include <string>
#include <string_view>
#include <vector>

#include "extras/control/messages/message_catalog.h"

namespace control {

/*
 * A group for each message of the catalog, and in it a control for each of its
 * options, by ControlKindOf(): so a message added to the catalog has its
 * controls. A control changed hands its message to `send` at once; Take()
 * brings the controls in line with an answer, whoever asked for it, so that
 * the panel shows what the firmware holds and not what was clicked.
 */
class ControlPanel : public wxPanel {
 public:
  using Send = std::function<void(std::string const& line)>;

  ControlPanel(wxWindow* parent, Send send);

  /*
   * Shows the values of `answer`, a line without its end, but in a control
   * somebody is setting: a slider or a number with the focus, and a text typed
   * and not sent.
   */
  void Take(std::string_view answer);

 private:
  // The control of an option, and how a value answered is shown in it.
  struct Shown {
    uint8_t message;
    char letter;
    std::function<void(std::string_view value)> show;
  };

  wxSizer* AddGroup(Message const& message);
  void AddOption(wxStaticBoxSizer& group, Message const& message,
                 Option const& option);
  void AddButtons(wxStaticBoxSizer& group, Message const& message,
                  Option const& option);
  void AddChoice(wxStaticBoxSizer& group, Message const& message,
                 Option const& option);
  void AddSlider(wxStaticBoxSizer& group, Message const& message,
                 Option const& option);
  void AddNumber(wxStaticBoxSizer& group, Message const& message,
                 Option const& option);
  void AddText(wxStaticBoxSizer& group, Message const& message,
               Option const& option);
  void AddReading(wxStaticBoxSizer& group, Message const& message,
                  Option const& option);
  void AddNow(wxStaticBoxSizer& group);
  void SendOption(Message const& message, Option const& option,
                  std::string const& value);

  Send send_;
  std::vector<Shown> shown_;
};

}  // namespace control

#endif  // LEDCUBE_EXTRAS_CONTROL_WINDOW_CONTROLPANEL_H_

// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "extras/control/window/ControlFrame.h"

#include <stdint.h>
#include <wx/button.h>
#include <wx/defs.h>
#include <wx/event.h>
#include <wx/font.h>
#include <wx/frame.h>
#include <wx/gdicmn.h>
#include <wx/sizer.h>
#include <wx/string.h>
#include <wx/textctrl.h>
#include <wx/timer.h>

#include <algorithm>
#include <chrono>
#include <string>
#include <string_view>

#include "extras/control/messages/compose_line.h"
#include "extras/control/messages/describe_answer.h"
#include "extras/control/messages/message_catalog.h"
#include "extras/control/window/ControlPanel.h"
#include "extras/control/window/CubeView.h"
#include "extras/control/window/MessageBuilder.h"

namespace control {

namespace {

// The time between two looks at the cube: a refresh of the board, 100 a
// second, which a desktop keeps to as it can.
constexpr int kMillisecondsPerLook{10};
// How often the panel asks for what changes on its own, the time and the
// seconds running.
constexpr std::chrono::seconds kRefreshPanelEvery{1};
constexpr int kBorder{8};
constexpr int kConsoleWidth{420};
constexpr int kConsoleHeight{180};
// The output: lines that are not wrapped, as the answers are read by their
// columns. A mask of named masks (H-9).
constexpr int kOutputStyle{wxTE_MULTILINE | wxTE_READONLY | wxTE_DONTWRAP};
// What stands before a line sent, in the console.
constexpr std::string_view kSent{"> "};
constexpr std::string_view kLineEnd{"\r\n"};

}  // namespace

ControlFrame::ControlFrame(uint32_t seed)
    : wxFrame{nullptr, wxID_ANY, "LedCube"},
      cube_view_{new CubeView{this}},
      panel_{new ControlPanel{this,
                              [this](std::string const& line) { Send(line); }}},
      builder_{new MessageBuilder{
          this, [this](std::string const& line) { Insert(line); }}},
      timer_{this} {
  board_.Begin(seed);
  auto* const sizer{new wxBoxSizer{wxHORIZONTAL}};
  sizer->Add(cube_view_, wxSizerFlags{1}.Expand());
  auto* const side{new wxBoxSizer{wxVERTICAL}};
  side->Add(panel_, wxSizerFlags{}.Expand());
  AddConsole(*side);
  sizer->Add(side, wxSizerFlags{}.Expand());
  SetSizerAndFit(sizer);
  Bind(wxEVT_TIMER, &ControlFrame::OnTimer, this);
  Bind(wxEVT_CLOSE_WINDOW, &ControlFrame::OnClose, this);
  RefreshPanel();
  timer_.Start(kMillisecondsPerLook);
}

void ControlFrame::AddConsole(wxSizer& sizer) {
  auto* const console{new wxBoxSizer{wxVERTICAL}};
  auto* const line{new wxBoxSizer{wxHORIZONTAL}};
  output_ = new wxTextCtrl{this,
                           wxID_ANY,
                           "",
                           wxDefaultPosition,
                           wxSize{kConsoleWidth, kConsoleHeight},
                           kOutputStyle};
  input_ = new wxTextCtrl{
      this, wxID_ANY, "", wxDefaultPosition, wxDefaultSize, wxTE_PROCESS_ENTER};
  auto* const send{new wxButton{this, wxID_ANY, "&Send"}};
  auto* const create{new wxButton{this, wxID_ANY, "&Create"}};
  wxFont const fixed{wxFontInfo{}.Family(wxFONTFAMILY_TELETYPE)};
  output_->SetFont(fixed);
  input_->SetFont(fixed);
  input_->SetHint("2 -B100");
  auto const send_line{[this](wxCommandEvent& /*event*/) { SendInput(); }};
  input_->Bind(wxEVT_TEXT_ENTER, send_line);
  send->Bind(wxEVT_BUTTON, send_line);
  create->Bind(wxEVT_BUTTON, [this](wxCommandEvent& /*event*/) {
    builder_->Show();
    builder_->Raise();
  });
  line->Add(input_, wxSizerFlags{1}.CentreVertical());
  line->Add(send, wxSizerFlags{}.Border(wxLEFT, kBorder));
  line->Add(create, wxSizerFlags{}.Border(wxLEFT, kBorder));
  console->Add(output_, wxSizerFlags{1}.Expand().Border(wxALL, kBorder));
  console->Add(line, wxSizerFlags{}.Expand().Border(wxALL, kBorder));
  sizer.Add(console, wxSizerFlags{1}.Expand());
}

// Writes `line` into the input, where it is sent from, or changed first.
void ControlFrame::Insert(std::string const& line) {
  input_->ChangeValue(wxString::FromUTF8(line));
  input_->SetFocus();
  input_->SetInsertionPointEnd();
}

// Sends the line of the input, which is emptied for the next.
void ControlFrame::SendInput() {
  std::string const line{input_->GetValue().utf8_string()};
  input_->Clear();
  Send(line);
}

/*
 * Sends `line`, and prints it, the answer as it came, and the answer read back
 * into names. A message may change what another answers, as an effect chosen
 * ends the playlist, so the panel asks for all anew.
 */
void ControlFrame::Send(std::string const& line) {
  std::string const answered{Exchange(line)};
  std::string text{kSent};
  text += line;
  text += '\n';
  text += answered;
  text += '\n';
  text += DescribeAnswer(answered);
  Print(text);
  RefreshPanel();
}

// Sends `line` to the board, shows the answer in the panel, and returns it
// without its line's end.
std::string ControlFrame::Exchange(std::string const& line) {
  std::string answer{board_.Send(line)};
  answer.erase(std::min(answer.find(kLineEnd), answer.size()));
  panel_->Take(answer);
  return answer;
}

// Asks for the values of every message, unprinted, as nobody typed it.
void ControlFrame::RefreshPanel() {
  for (Message const& message : message_catalog::Messages()) {
    Exchange(ComposeLine(message.number, {}));
  }
  refreshed_ = Clock::now();
}

void ControlFrame::Print(std::string const& text) {
  output_->AppendText(wxString::FromUTF8(text));
}

// Runs the board on by the time since the last tick, and shows what it lit.
void ControlFrame::OnTimer(wxTimerEvent& /*event*/) {
  Clock::time_point const now{Clock::now()};
  auto const passed{
      std::chrono::duration_cast<std::chrono::milliseconds>(now - advanced_)};
  // The milliseconds not run stay for the next tick, as the board runs in
  // whole milliseconds.
  advanced_ += passed;
  int64_t const milliseconds{std::max<int64_t>(passed.count(), 0)};
  uint32_t const before{board_.now()};
  board_.Advance(
      static_cast<uint32_t>(std::min<int64_t>(milliseconds, UINT32_MAX)));
  // A look only after a refresh at least, as one of less would show some of
  // the layers alone; until then the view keeps the look before.
  if (board_.now() != before) {
    cube_view_->Draw(board_.Look(), board_.brightness());
  }
  if ((now - refreshed_) >= kRefreshPanelEvery) {
    RefreshPanel();
  }
}

// The timer stopped first, so that no tick reaches a window that is gone.
void ControlFrame::OnClose(wxCloseEvent& event) {
  timer_.Stop();
  event.Skip();
}

}  // namespace control

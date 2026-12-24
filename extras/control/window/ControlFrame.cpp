// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "extras/control/window/ControlFrame.h"

#include <stddef.h>
#include <stdint.h>
#include <wx/button.h>
#include <wx/defs.h>
#include <wx/event.h>
#include <wx/font.h>
#include <wx/frame.h>
#include <wx/gdicmn.h>
#include <wx/sizer.h>
#include <wx/strconv.h>
#include <wx/string.h>
#include <wx/textctrl.h>
#include <wx/timer.h>

#include <algorithm>
#include <chrono>
#include <optional>
#include <string>
#include <string_view>
#include <system_error>
#include <utility>

#include "extras/control/messages/compose_line.h"
#include "extras/control/messages/describe_answer.h"
#include "extras/control/messages/message_catalog.h"
#include "extras/control/serial/MessageLink.h"
#include "extras/control/window/ConnectionBar.h"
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
constexpr std::string_view kNoAnswer{"(no answer)"};
constexpr char const* kSimulationStatus{"Simulated board"};

// The time as a SerialBoard counts it, which may overflow.
uint32_t ToMilliseconds(std::chrono::steady_clock::time_point time) {
  return static_cast<uint32_t>(
      std::chrono::duration_cast<std::chrono::milliseconds>(
          time.time_since_epoch())
          .count());
}

}  // namespace

ControlFrame::ControlFrame(uint32_t seed)
    : wxFrame{nullptr, wxID_ANY, "LedCube"},
      cube_view_{new CubeView{this}},
      connection_{new ConnectionBar{
          this, [this](std::string const& path) { Connect(path); }}},
      panel_{new ControlPanel{this,
                              [this](std::string const& line) { Send(line); }}},
      builder_{new MessageBuilder{
          this, [this](std::string const& line) { Insert(line); }}},
      timer_{this} {
  board_.Begin(seed);
  auto* const sizer{new wxBoxSizer{wxHORIZONTAL}};
  sizer->Add(cube_view_, wxSizerFlags{1}.Expand());
  auto* const side{new wxBoxSizer{wxVERTICAL}};
  side->Add(connection_, wxSizerFlags{}.Expand());
  side->Add(panel_, wxSizerFlags{}.Expand());
  AddConsole(*side);
  sizer->Add(side, wxSizerFlags{}.Expand());
  CreateStatusBar();
  SetStatusText(kSimulationStatus);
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

// Sends `line` to the board there is: the simulated one answers at once, the
// one at the serial port at a later tick.
void ControlFrame::Send(std::string const& line) {
  Request request{line, true};
  if (serial_board_.IsOpen()) {
    serial_board_.Queue(std::move(request));
  } else {
    ShowExchange(AskSimulation(std::move(request)));
  }
}

/*
 * Shows an answer in the panel and, where somebody sent the message, prints the
 * two, the answer as it came and then read back into names. Such a message may
 * change what another answers, as an effect chosen ends the playlist, so the
 * panel asks for all anew.
 */
void ControlFrame::ShowExchange(Exchange const& exchange) {
  if (exchange.answer.has_value()) {
    panel_->Enable();
    panel_->Take(*exchange.answer);
  }
  if (!exchange.request.typed) {
    return;
  }
  std::string text{kSent};
  text += exchange.request.line;
  text += '\n';
  text += exchange.answer.value_or(std::string{kNoAnswer});
  text += '\n';
  text += DescribeAnswer(exchange.answer.value_or(""));
  Print(text);
  RefreshPanel();
}

Exchange ControlFrame::AskSimulation(Request request) {
  std::string answer{board_.Send(request.line)};
  answer.erase(std::min(answer.find(kLineEnd), answer.size()));
  return Exchange{std::move(request), std::move(answer)};
}

// Asks for the values of every message, unprinted, as nobody typed it: the
// simulated board at once, the one at the serial port tick by tick.
void ControlFrame::RefreshPanel() {
  refreshed_ = Clock::now();
  if (serial_board_.IsOpen()) {
    round_.Restart(ToMilliseconds(refreshed_));
    return;
  }
  for (Message const& message : message_catalog::Messages()) {
    Request const request{ComposeLine(message.number, {}), false};
    panel_->Take(AskSimulation(request).answer.value_or(""));
  }
}

// Connects to the serial port at `path`, or to the simulated board where it is
// empty.
void ControlFrame::Connect(std::string const& path) {
  if (path.empty()) {
    ReturnToSimulation("Simulated board");
    return;
  }
  GiveUpQueued();
  std::error_code const error{
      serial_board_.Open(path, ToMilliseconds(Clock::now()))};
  if (error) {
    ReturnToSimulation(path + ": " + error.message());
    return;
  }
  port_ = path;
  Print("Connected to " + port_ + "\n");
  SetStatusText(wxString::FromUTF8(port_ + ": waiting for the board to start"));
  // Until the board answers, as it shows the values of the one before.
  panel_->Disable();
  ShowCube(false);
  RefreshPanel();
}

// Goes on with the simulated board from where it stood, and prints `reason`.
void ControlFrame::ReturnToSimulation(std::string const& reason) {
  GiveUpQueued();
  serial_board_.Close();
  panel_->Enable();
  connection_->ShowSimulation();
  Print(reason + '\n');
  SetStatusText(kSimulationStatus);
  ShowCube(true);
  advanced_ = Clock::now();
  RefreshPanel();
}

// Prints what was sent to the serial board and not answered, before it is left.
void ControlFrame::GiveUpQueued() {
  std::optional<Exchange> exchange{serial_board_.GiveUp()};
  while (exchange.has_value()) {
    ShowExchange(*exchange);
    exchange = serial_board_.GiveUp();
  }
}

// Shows or hides the cube, and fits the window to what is left.
void ControlFrame::ShowCube(bool shown) {
  if (cube_view_->IsShown() != shown) {
    cube_view_->Show(shown);
    GetSizer()->SetSizeHints(this);
  }
}

// As Latin-1 where it is no UTF-8, as the bytes of another sketch or at
// another baud rate may be, which would print nothing otherwise.
void ControlFrame::Print(std::string const& text) {
  wxString const decoded{wxString::FromUTF8(text)};
  bool const is_utf8{!decoded.empty() || text.empty()};
  output_->AppendText(
      is_utf8 ? decoded : wxString{text.c_str(), wxConvISO8859_1, text.size()});
}

void ControlFrame::OnTimer(wxTimerEvent& /*event*/) {
  Clock::time_point const now{Clock::now()};
  if (serial_board_.IsOpen()) {
    PollSerialBoard(now);
    return;
  }
  AdvanceSimulation(now);
  if ((now - refreshed_) >= kRefreshPanelEvery) {
    RefreshPanel();
  }
}

// Runs the board on by the time since the last tick, and shows what it lit.
void ControlFrame::AdvanceSimulation(Clock::time_point now) {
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
}

// Shows what the board at the serial port answered, and asks it for the values
// of the panel in turn.
void ControlFrame::PollSerialBoard(Clock::time_point now) {
  std::optional<Exchange> const exchange{
      serial_board_.Poll(ToMilliseconds(now))};
  if (exchange.has_value()) {
    ShowExchange(*exchange);
    std::string const state{exchange->answer.has_value() ? ": connected"
                                                         : ": no answer"};
    SetStatusText(wxString::FromUTF8(port_ + state));
  }
  if (!serial_board_.IsOpen()) {
    ReturnToSimulation(port_ + ": the connection is lost");
    return;
  }
  std::optional<size_t> const question{
      round_.TakeNext(ToMilliseconds(now), serial_board_.IsIdle())};
  if (question.has_value()) {
    Message const& message{message_catalog::Messages()[*question]};
    serial_board_.Queue(Request{ComposeLine(message.number, {}), false});
  }
}

// The timer stopped first, so that no tick reaches a window that is gone.
void ControlFrame::OnClose(wxCloseEvent& event) {
  timer_.Stop();
  event.Skip();
}

}  // namespace control

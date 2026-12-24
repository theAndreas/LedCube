// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "extras/control/window/ConnectionBar.h"

#include <wx/button.h>
#include <wx/combobox.h>
#include <wx/defs.h>
#include <wx/event.h>
#include <wx/gdicmn.h>
#include <wx/panel.h>
#include <wx/sizer.h>
#include <wx/stattext.h>
#include <wx/string.h>
#include <wx/window.h>

#include <string>
#include <utility>

#include "extras/control/serial/list_serial_ports.h"
#include "extras/control/window/to_wx.h"

namespace control {

namespace {

constexpr int kBorder{8};
constexpr char const* kSimulation{"Simulated board"};

}  // namespace

ConnectionBar::ConnectionBar(wxWindow* parent, Connect connect)
    : wxPanel{parent},
      connect_{std::move(connect)},
      choice_{new wxComboBox{this, wxID_ANY, kSimulation, wxDefaultPosition,
                             wxDefaultSize, 0, nullptr, wxTE_PROCESS_ENTER}} {
  auto* const sizer{new wxBoxSizer{wxHORIZONTAL}};
  auto* const connect_button{new wxButton{this, wxID_ANY, "C&onnect"}};
  ListPorts();
  choice_->Bind(wxEVT_COMBOBOX_DROPDOWN,
                [this](wxCommandEvent& /*event*/) { ListPorts(); });
  auto const connect_to_chosen{
      [this](wxCommandEvent& /*event*/) { ConnectToChosen(); }};
  choice_->Bind(wxEVT_TEXT_ENTER, connect_to_chosen);
  connect_button->Bind(wxEVT_BUTTON, connect_to_chosen);
  sizer->Add(new wxStaticText{this, wxID_ANY, "Board"},
             wxSizerFlags{}.CentreVertical().Border(wxALL, kBorder));
  sizer->Add(choice_, wxSizerFlags{1}.CentreVertical());
  sizer->Add(connect_button,
             wxSizerFlags{}.CentreVertical().Border(wxALL, kBorder));
  SetSizer(sizer);
}

void ConnectionBar::ShowSimulation() { choice_->SetValue(kSimulation); }

// The text is put back, as a list set anew empties it.
void ConnectionBar::ListPorts() {
  wxString const shown{choice_->GetValue()};
  choice_->Clear();
  choice_->Append(kSimulation);
  for (std::string const& port : ListSerialPorts("/dev")) {
    choice_->Append(ToWx(port));
  }
  choice_->SetValue(shown);
}

void ConnectionBar::ConnectToChosen() {
  wxString const chosen{choice_->GetValue()};
  connect_((chosen == kSimulation) ? std::string{} : chosen.utf8_string());
}

}  // namespace control

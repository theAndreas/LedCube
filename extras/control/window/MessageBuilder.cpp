// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "extras/control/window/MessageBuilder.h"

#include <stddef.h>
#include <wx/button.h>
#include <wx/checkbox.h>
#include <wx/choice.h>
#include <wx/defs.h>
#include <wx/dialog.h>
#include <wx/event.h>
#include <wx/gdicmn.h>
#include <wx/sizer.h>
#include <wx/stattext.h>
#include <wx/string.h>
#include <wx/textctrl.h>
#include <wx/window.h>

#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "extras/control/messages/compose_line.h"
#include "extras/control/messages/message_catalog.h"

namespace control {

namespace {

constexpr int kBorder{8};
constexpr int kValueWidth{120};
constexpr int kPreviewWidth{320};

wxString ToWx(std::string_view text) {
  return wxString::FromUTF8(text.data(), text.size());
}

// "<number>  <name>", as a value or a message is offered.
wxString NumberedName(unsigned int number, std::string_view name) {
  return wxString::Format("%u  ", number) + ToWx(name);
}

}  // namespace

MessageBuilder::MessageBuilder(wxWindow* parent, Insert insert)
    : wxDialog{parent, wxID_ANY, "Message"}, insert_{std::move(insert)} {
  SetSizer(new wxBoxSizer{wxVERTICAL});
  AddMessageChoice();
  AddOptionRows();
  AddPreviewAndInsert();
  Bind(wxEVT_CLOSE_WINDOW, &MessageBuilder::OnClose, this);
  ShowOptionsOfMessage();
  CentreOnParent();
}

void MessageBuilder::AddMessageChoice() {
  message_ = new wxChoice{this, wxID_ANY};
  for (Message const& message : message_catalog::Messages()) {
    message_->Append(NumberedName(message.number, message.label));
  }
  message_->SetSelection(0);
  message_->Bind(wxEVT_CHOICE,
                 [this](wxCommandEvent& /*event*/) { ShowOptionsOfMessage(); });
  GetSizer()->Add(message_, wxSizerFlags{}.Expand().Border(wxALL, kBorder));
}

/*
 * A row for each option of the message with the most, built once and shown
 * or hidden for the message chosen, rather than made anew at each choice.
 */
void MessageBuilder::AddOptionRows() {
  auto const update{[this](wxCommandEvent& /*event*/) { UpdatePreview(); }};
  for (OptionRow& row : rows_) {
    row.use = new wxCheckBox{this, wxID_ANY, ""};
    row.typed = new wxTextCtrl{this, wxID_ANY, "", wxDefaultPosition,
                               wxSize{kValueWidth, -1}};
    row.chosen = new wxChoice{this, wxID_ANY};
    auto* const line{new wxBoxSizer{wxHORIZONTAL}};
    row.use->Bind(wxEVT_CHECKBOX, update);
    row.typed->Bind(wxEVT_TEXT, update);
    row.chosen->Bind(wxEVT_CHOICE, update);
    line->Add(row.use, wxSizerFlags{1}.CentreVertical());
    line->Add(row.typed, wxSizerFlags{}.CentreVertical());
    line->Add(row.chosen, wxSizerFlags{}.CentreVertical());
    GetSizer()->Add(line, wxSizerFlags{}.Expand().Border(wxALL, kBorder));
  }
}

void MessageBuilder::AddPreviewAndInsert() {
  auto* const label{new wxStaticText{this, wxID_ANY, "Line"}};
  preview_ = new wxTextCtrl{
      this,         wxID_ANY, "", wxDefaultPosition, wxSize{kPreviewWidth, -1},
      wxTE_READONLY};
  auto* const insert{new wxButton{this, wxID_ANY, "&Insert"}};
  insert->Bind(wxEVT_BUTTON, &MessageBuilder::OnInsert, this);
  GetSizer()->Add(label, wxSizerFlags{}.Border(wxALL, kBorder));
  GetSizer()->Add(preview_, wxSizerFlags{}.Expand().Border(wxALL, kBorder));
  GetSizer()->Add(insert, wxSizerFlags{}.Expand().Border(wxALL, kBorder));
}

/*
 * Brings the rows in line with the message chosen: each unticked, so that no
 * value of the message before is sent under a letter at the same place, and
 * those beyond its options, or only answered, hidden.
 */
void MessageBuilder::ShowOptionsOfMessage() {
  Message const& message{ChosenMessage()};
  for (size_t index{0u}; index < rows_.size(); ++index) {
    OptionRow const& row{rows_[index]};
    bool const sent{(index < message.options.size()) &&
                    !message.options[index].answered_only};
    bool const named{sent && !message.options[index].value_names.empty()};
    row.use->SetValue(false);
    if (sent) {
      FillOptionRow(row, message.options[index]);
    }
    row.use->Show(sent);
    row.typed->Show(sent && !named);
    row.chosen->Show(named);
  }
  Layout();
  GetSizer()->SetSizeHints(this);
  UpdatePreview();
}

// Labels `row` with `option`, and offers its names or the range to type in.
void MessageBuilder::FillOptionRow(OptionRow const& row, Option const& option) {
  row.use->SetLabel(wxString::Format("-%c  ", option.letter) +
                    ToWx(option.label));
  row.chosen->Clear();
  for (size_t index{0u}; index < option.value_names.size(); ++index) {
    unsigned int const value{option.minimum + static_cast<unsigned int>(index)};
    row.chosen->Append(NumberedName(value, option.value_names[index]));
  }
  row.chosen->SetSelection(0);
  row.typed->ChangeValue("");
  row.typed->SetHint(
      (option.argument == Argument::kText)
          ? wxString{"text"}
          : wxString::Format("%u..%u", option.minimum, option.maximum));
}

void MessageBuilder::UpdatePreview() {
  preview_->SetValue(
      ToWx(ComposeLine(ChosenMessage().number, ChosenOptions())));
}

Message const& MessageBuilder::ChosenMessage() const {
  return message_catalog::Messages()[static_cast<size_t>(
      message_->GetSelection())];
}

// The options ticked, with the number of the name chosen, or as typed.
std::vector<ChosenOption> MessageBuilder::ChosenOptions() const {
  Message const& message{ChosenMessage()};
  std::vector<ChosenOption> chosen;
  for (size_t index{0u}; index < message.options.size(); ++index) {
    Option const& option{message.options[index]};
    bool const ticked{!option.answered_only && rows_[index].use->IsChecked()};
    if (!ticked) {
      continue;
    }
    std::string const value{
        option.value_names.empty()
            ? rows_[index].typed->GetValue().utf8_string()
            : std::to_string(option.minimum +
                             rows_[index].chosen->GetSelection())};
    chosen.push_back(ChosenOption{option.letter, value});
  }
  return chosen;
}

void MessageBuilder::OnInsert(wxCommandEvent& /*event*/) {
  insert_(preview_->GetValue().utf8_string());
  Hide();
}

// Hidden, not destroyed, so that the next Create brings the message chosen
// back.
void MessageBuilder::OnClose(wxCloseEvent& /*event*/) { Hide(); }

}  // namespace control

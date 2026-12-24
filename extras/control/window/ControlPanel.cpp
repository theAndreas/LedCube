// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "extras/control/window/ControlPanel.h"

#include <stddef.h>
#include <stdint.h>
#include <wx/button.h>
#include <wx/choice.h>
#include <wx/datetime.h>
#include <wx/defs.h>
#include <wx/event.h>
#include <wx/gdicmn.h>
#include <wx/panel.h>
#include <wx/sizer.h>
#include <wx/slider.h>
#include <wx/spinctrl.h>
#include <wx/statbox.h>
#include <wx/stattext.h>
#include <wx/string.h>
#include <wx/textctrl.h>
#include <wx/window.h>

#include <optional>
#include <string>
#include <string_view>
#include <utility>

#include "extras/control/messages/compose_line.h"
#include "extras/control/messages/control_kind.h"
#include "extras/control/messages/fit_text.h"
#include "extras/control/messages/message_catalog.h"
#include "extras/control/messages/parse_answer.h"
#include "extras/control/messages/to_number.h"
#include "extras/control/window/to_wx.h"
#include "extras/firmware/src/Messages.h"
#include "extras/firmware/src/Settings.h"

namespace control {

namespace {

constexpr int kBorder{4};
// The sides of the border of what stands behind a label or a control, whose
// own border keeps it off, and of a group (H-9).
constexpr int kBehind{wxTOP | wxBOTTOM | wxRIGHT};
constexpr int kLeftAndRight{wxLEFT | wxRIGHT};
constexpr int kNumberWidth{120};
constexpr int kTextWidth{200};

wxStaticText* NewLabel(wxStaticBoxSizer const& group, std::string_view text) {
  return new wxStaticText{group.GetStaticBox(), wxID_ANY, ToWx(text)};
}

// Adds `window` to the row of its group, behind its label.
void AddLabelled(wxStaticBoxSizer& group, std::string_view label,
                 wxWindow* window, int proportion) {
  group.Add(NewLabel(group, label),
            wxSizerFlags{}.CentreVertical().Border(wxALL, kBorder));
  group.Add(window,
            wxSizerFlags{proportion}.CentreVertical().Border(kBehind, kBorder));
}

}  // namespace

ControlPanel::ControlPanel(wxWindow* parent, Send send)
    : wxPanel{parent}, send_{std::move(send)} {
  auto* const sizer{new wxBoxSizer{wxVERTICAL}};
  for (Message const& message : message_catalog::Messages()) {
    sizer->Add(AddGroup(message),
               wxSizerFlags{}.Expand().Border(kLeftAndRight, kBorder));
  }
  SetSizer(sizer);
}

void ControlPanel::Take(std::string_view answer) {
  Answer const parsed{ParseAnswer(answer)};
  if (parsed.message == nullptr) {
    return;
  }
  for (AnswerPart const& part : parsed.parts) {
    for (Shown const& shown : shown_) {
      bool const meant{(part.kind == AnswerPartKind::kValue) &&
                       (shown.message == parsed.message->number) &&
                       (shown.letter == part.letter.front())};
      if (meant) {
        shown.show(part.value);
      }
    }
  }
}

// The group of `message`, its options in a row.
wxSizer* ControlPanel::AddGroup(Message const& message) {
  auto* const group{
      new wxStaticBoxSizer{wxHORIZONTAL, this, ToWx(message.label)}};
  for (Option const& option : message.options) {
    AddOption(*group, message, option);
  }
  if (message.number == firmware::kTimeMessage) {
    AddNow(*group);
  }
  return group;
}

void ControlPanel::AddOption(wxStaticBoxSizer& group, Message const& message,
                             Option const& option) {
  switch (ControlKindOf(message, option)) {
    case ControlKind::kButtons:
      AddButtons(group, message, option);
      break;
    case ControlKind::kChoice:
      AddChoice(group, message, option);
      break;
    case ControlKind::kSlider:
      AddSlider(group, message, option);
      break;
    case ControlKind::kNumber:
      AddNumber(group, message, option);
      break;
    case ControlKind::kText:
      AddText(group, message, option);
      break;
    case ControlKind::kReading:
      AddReading(group, message, option);
      break;
  }
}

void ControlPanel::AddButtons(wxStaticBoxSizer& group, Message const& message,
                              Option const& option) {
  for (size_t index{0u}; index < option.value_names.size(); ++index) {
    auto* const button{new wxButton{
        group.GetStaticBox(), wxID_ANY, ToWx(option.value_names[index]),
        wxDefaultPosition, wxDefaultSize, wxBU_EXACTFIT}};
    std::string const value{std::to_string(option.minimum + index)};
    button->Bind(wxEVT_BUTTON,
                 [this, &message, &option, value](wxCommandEvent& /*event*/) {
                   SendOption(message, option, value);
                 });
    group.Add(button, wxSizerFlags{}.CentreVertical().Border(wxALL, kBorder));
  }
}

void ControlPanel::AddChoice(wxStaticBoxSizer& group, Message const& message,
                             Option const& option) {
  auto* const choice{new wxChoice{group.GetStaticBox(), wxID_ANY}};
  for (std::string_view const name : option.value_names) {
    choice->Append(ToWx(name));
  }
  auto const send{[this, &message, &option, choice](wxCommandEvent& /*event*/) {
    SendOption(message, option,
               std::to_string(option.minimum + choice->GetSelection()));
  }};
  choice->Bind(wxEVT_CHOICE, send);
  shown_.push_back(Shown{
      message.number, option.letter, [&option, choice](std::string_view value) {
        std::optional<uint16_t> const number{ToNumber(value)};
        choice->SetSelection(number.has_value() ? (*number - option.minimum)
                                                : wxNOT_FOUND);
      }});
  AddLabelled(group, option.label, choice, 1);
  // A list tells of a change alone, but the name it shows may not be what the
  // cube does: the effect chosen while the playlist plays, to play it alone.
  auto* const set{new wxButton{group.GetStaticBox(), wxID_ANY, "Set",
                               wxDefaultPosition, wxDefaultSize,
                               wxBU_EXACTFIT}};
  set->Bind(wxEVT_BUTTON, send);
  group.Add(set, wxSizerFlags{}.CentreVertical().Border(kBehind, kBorder));
}

// Sent once the slider rests, not at each step of a drag, which would fill the
// console.
void ControlPanel::AddSlider(wxStaticBoxSizer& group, Message const& message,
                             Option const& option) {
  auto* const slider{new wxSlider{
      group.GetStaticBox(), wxID_ANY, option.minimum, option.minimum,
      option.maximum, wxDefaultPosition, wxDefaultSize, wxSL_HORIZONTAL}};
  auto* const level{NewLabel(group, std::to_string(option.maximum))};
  auto const show_level{[level, slider] {
    level->SetLabel(wxString::Format("%d", slider->GetValue()));
  }};
  slider->Bind(wxEVT_SLIDER,
               [show_level](wxCommandEvent& /*event*/) { show_level(); });
  slider->Bind(wxEVT_SCROLL_CHANGED, [this, &message, &option,
                                      slider](wxScrollEvent& event) {
    SendOption(message, option, std::to_string(slider->GetValue()));
    event.Skip();
  });
  shown_.push_back(Shown{message.number, option.letter,
                         [slider, show_level](std::string_view value) {
                           if (slider->HasFocus()) {
                             return;
                           }
                           slider->SetValue(ToNumber(value).value_or(0u));
                           show_level();
                         }});
  group.Add(slider, wxSizerFlags{1}.CentreVertical());
  group.Add(level, wxSizerFlags{}.CentreVertical().Border(wxALL, kBorder));
}

void ControlPanel::AddNumber(wxStaticBoxSizer& group, Message const& message,
                             Option const& option) {
  auto* const number{new wxSpinCtrl{group.GetStaticBox(), wxID_ANY, "",
                                    wxDefaultPosition, wxSize{kNumberWidth, -1},
                                    wxSP_ARROW_KEYS, option.minimum,
                                    option.maximum, option.minimum}};
  number->Bind(wxEVT_SPINCTRL, [this, &message, &option,
                                number](wxSpinEvent& /*event*/) {
    SendOption(message, option, std::to_string(number->GetValue()));
  });
  shown_.push_back(
      Shown{message.number, option.letter, [number](std::string_view value) {
              if (number->HasFocus()) {
                return;
              }
              number->SetValue(ToNumber(value).value_or(0u));
            }});
  AddLabelled(group, option.label, number, 0);
}

/*
 * Sent by Enter, as a text half typed is none to show, and as the message can
 * carry it. Until then it is kept, whatever is answered meanwhile, also where
 * the focus goes elsewhere; Escape gives it up for what the firmware holds.
 */
void ControlPanel::AddText(wxStaticBoxSizer& group, Message const& message,
                           Option const& option) {
  auto* const text{new wxTextCtrl{group.GetStaticBox(), wxID_ANY, "",
                                  wxDefaultPosition, wxSize{kTextWidth, -1},
                                  wxTE_PROCESS_ENTER}};
  text->SetToolTip(
      wxString::Format("Enter sends it, without any \"-\" and cut to %u bytes; "
                       "Escape gives it up",
                       static_cast<unsigned int>(firmware::kTextCapacity)));
  text->Bind(wxEVT_TEXT_ENTER, [this, &message, &option,
                                text](wxCommandEvent& /*event*/) {
    text->DiscardEdits();
    SendOption(message, option, FitText(text->GetValue().utf8_string()));
  });
  text->Bind(wxEVT_KEY_DOWN, [text](wxKeyEvent& event) {
    if (event.GetKeyCode() == WXK_ESCAPE) {
      text->DiscardEdits();
    }
    event.Skip();
  });
  shown_.push_back(
      Shown{message.number, option.letter, [text](std::string_view value) {
              wxString const answered{ToWx(value)};
              // Only where it differs, as it moves the caret.
              if (!text->IsModified() && (text->GetValue() != answered)) {
                text->ChangeValue(answered);
              }
            }});
  AddLabelled(group, option.label, text, 1);
}

void ControlPanel::AddReading(wxStaticBoxSizer& group, Message const& message,
                              Option const& option) {
  auto* const reading{NewLabel(group, "-")};
  shown_.push_back(Shown{message.number, option.letter,
                         [this, &option, reading](std::string_view value) {
                           std::string_view const name{
                               message_catalog::FindValueName(option, value)};
                           wxString const text{
                               ToWx(name.empty() ? value : name)};
                           if (reading->GetLabel() != text) {
                             reading->SetLabel(text);
                             // What stands beside it moves as it grows.
                             Layout();
                           }
                         }});
  AddLabelled(group, option.label, reading, 0);
}

// Sets the time of day to that of the PC, which the cube has no clock for.
void ControlPanel::AddNow(wxStaticBoxSizer& group) {
  auto* const now{new wxButton{group.GetStaticBox(), wxID_ANY, "Now",
                               wxDefaultPosition, wxDefaultSize,
                               wxBU_EXACTFIT}};
  now->Bind(wxEVT_BUTTON, [this](wxCommandEvent& /*event*/) {
    wxDateTime const time{wxDateTime::Now()};
    send_(ComposeLine(firmware::kTimeMessage,
                      {ChosenOption{'H', std::to_string(time.GetHour())},
                       ChosenOption{'M', std::to_string(time.GetMinute())}}));
  });
  group.Add(now, wxSizerFlags{}.CentreVertical().Border(wxALL, kBorder));
}

void ControlPanel::SendOption(Message const& message, Option const& option,
                              std::string const& value) {
  send_(ComposeLine(message.number, {ChosenOption{option.letter, value}}));
}

}  // namespace control

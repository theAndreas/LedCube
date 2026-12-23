// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// The dialog that puts a message together from the message catalog, as
// Wordclock's simulator has one.

#ifndef LEDCUBE_EXTRAS_CONTROL_WINDOW_MESSAGEBUILDER_H_
#define LEDCUBE_EXTRAS_CONTROL_WINDOW_MESSAGEBUILDER_H_

#include <stddef.h>
#include <wx/checkbox.h>
#include <wx/choice.h>
#include <wx/dialog.h>
#include <wx/event.h>
#include <wx/textctrl.h>
#include <wx/window.h>

#include <array>
#include <functional>
#include <string>
#include <vector>

#include "extras/control/messages/compose_line.h"
#include "extras/control/messages/message_catalog.h"

namespace control {

/*
 * Offers each message of the catalog by its number and name, and a row for
 * each option it is sent with: a box that puts the option into the message,
 * and its value, chosen by name where the catalog names the values, typed
 * otherwise. An option only answered has no row. The line is shown as it is
 * put together, and Insert hands it to `insert` and hides the dialog: the
 * line is sent from the console, where it can still be changed.
 *
 * Shown by Show(), not ShowModal(), so that the console stays reachable;
 * closing it hides it, and the main window destroys it with itself.
 */
class MessageBuilder : public wxDialog {
 public:
  using Insert = std::function<void(std::string const&)>;

  MessageBuilder(wxWindow* parent, Insert insert);

 private:
  // A row of an option: whether it is sent, and its value, typed or chosen.
  struct OptionRow {
    wxCheckBox* use;
    wxTextCtrl* typed;
    wxChoice* chosen;
  };

  void AddMessageChoice();
  void AddOptionRows();
  void AddPreviewAndInsert();
  void ShowOptionsOfMessage();
  static void FillOptionRow(OptionRow const& row, Option const& option);
  void UpdatePreview();
  [[nodiscard]] Message const& ChosenMessage() const;
  [[nodiscard]] std::vector<ChosenOption> ChosenOptions() const;
  void OnInsert(wxCommandEvent& event);
  void OnClose(wxCloseEvent& event);

  Insert insert_;
  wxChoice* message_{nullptr};
  std::array<OptionRow, message_catalog::kMostOptions> rows_{};
  wxTextCtrl* preview_{nullptr};
};

}  // namespace control

#endif  // LEDCUBE_EXTRAS_CONTROL_WINDOW_MESSAGEBUILDER_H_

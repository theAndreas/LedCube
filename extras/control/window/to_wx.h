// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// A text of the program as wxWidgets takes one.

#ifndef LEDCUBE_EXTRAS_CONTROL_WINDOW_TO_WX_H_
#define LEDCUBE_EXTRAS_CONTROL_WINDOW_TO_WX_H_

#include <wx/string.h>

#include <string_view>

namespace control {

// Returns `text`, in UTF-8, as wxWidgets keeps it.
inline wxString ToWx(std::string_view text) {
  return wxString::FromUTF8(text.data(), text.size());
}

}  // namespace control

#endif  // LEDCUBE_EXTRAS_CONTROL_WINDOW_TO_WX_H_

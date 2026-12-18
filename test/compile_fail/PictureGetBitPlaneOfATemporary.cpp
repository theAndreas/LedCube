// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// A bit plane of a picture gone at the end of the statement, which the
// reference would outlive: the overload for a temporary is deleted (C-16).
//
// Expected: deleted (member )?function .*GetBitPlane

#include "ledcube/Frame.h"
#include "ledcube/picture/Picture.h"

// GCC says "deleted function", clang "deleted member function", and GCC quotes
// the name in the quotes of the locale, hence no quote in the expected text.
void Case() { ledcube::Frame const& plane{ledcube::Picture{}.GetBitPlane(0u)}; }

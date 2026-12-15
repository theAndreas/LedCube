// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the tests of test/unit/ledcube/attributes_test.cpp share.

#ifndef LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_ATTRIBUTES_FIXTURE_H_
#define LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_ATTRIBUTES_FIXTURE_H_

#include "ledcube/attributes.h"

namespace ledcube {

// A result that must not be dropped, and an effect that shows the call.
class Sender {
 public:
  LEDCUBE_NODISCARD bool Send() {
    sent_ = true;
    return true;
  }

  LEDCUBE_NODISCARD bool sent() const { return sent_; }

 private:
  bool sent_{false};
};

}  // namespace ledcube

#endif  // LEDCUBE_TEST_SUPPORT_FIXTURES_UNIT_LEDCUBE_ATTRIBUTES_FIXTURE_H_

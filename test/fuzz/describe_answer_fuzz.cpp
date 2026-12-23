// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*
 * Fuzzes the reading of an answer into names. What must hold for every line:
 * it is read into nothing, or into lines that each end and are indented below
 * the raw answer. It stops at the first that does not hold, which libFuzzer
 * then reports with its input.
 */

#include <stddef.h>
#include <stdint.h>
#include <utl/span.h>

#include <algorithm>
#include <cstdlib>
#include <string>
#include <string_view>

#include "extras/control/messages/describe_answer.h"

namespace {

constexpr std::string_view kIndent{"   "};

// Whether each line of `described` is indented and ended.
bool IsIndentedLines(std::string_view described) {
  std::string_view rest{described};
  while (!rest.empty()) {
    size_t const end{rest.find('\n')};
    bool const indented{rest.substr(0u, kIndent.size()) == kIndent};
    if (!indented || (end == std::string_view::npos)) {
      return false;
    }
    rest.remove_prefix(end + 1u);
  }
  return true;
}

}  // namespace

// The name libFuzzer calls, which is not the project's to choose.
// NOLINTNEXTLINE(readability-identifier-naming): N-3, libFuzzer's name
extern "C" int LLVMFuzzerTestOneInput(uint8_t const* data, size_t size) {
  // Without an LF, as DescribeAnswer() takes one line without its end.
  utl::span<uint8_t const> const bytes{data, size};
  std::string line{bytes.begin(), bytes.end()};
  line.erase(std::remove(line.begin(), line.end(), '\n'), line.end());
  if (!IsIndentedLines(control::DescribeAnswer(line))) {
    // NOLINTNEXTLINE(bugprone-unsafe-functions): TS-29, libFuzzer reports it
    std::abort();
  }
  return 0;
}

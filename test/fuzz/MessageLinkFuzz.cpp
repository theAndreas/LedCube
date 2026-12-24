// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*
 * Fuzzes what a board sends. What must hold for all bytes: a request sent
 * comes back exactly once, with the first line received as its answer, which
 * holds no LF, or with none only where no line ended.
 */

#include <stddef.h>
#include <stdint.h>
#include <utl/span.h>

#include <algorithm>
#include <cstdlib>
#include <optional>
#include <string>

#include "extras/control/serial/MessageLink.h"

namespace {

constexpr uint32_t kSentAt{2000u};
constexpr uint32_t kGivenUpAt{3000u};

// Whether a request answered by `bytes`, in two parts, comes back as it must.
bool HoldsFor(std::string const& bytes) {
  control::MessageLink link{0u};
  link.Queue(control::Request{"2", true});
  std::string const sent{link.TakeBytes(kSentAt)};
  size_t const half{bytes.size() / 2u};
  link.Receive(bytes.substr(0u, half));
  link.Receive(bytes.substr(half));
  std::optional<control::Exchange> const exchange{
      link.TakeExchange(kGivenUpAt)};
  if ((sent != "2\n") || !exchange.has_value() || !link.IsIdle()) {
    return false;
  }
  bool const has_line{std::find(bytes.begin(), bytes.end(), '\n') !=
                      bytes.end()};
  bool const is_line{exchange->answer.value_or("").find('\n') ==
                     std::string::npos};
  return is_line && (exchange->answer.has_value() == has_line);
}

}  // namespace

// The name libFuzzer calls, which is not the project's to choose.
// NOLINTNEXTLINE(readability-identifier-naming): N-3, libFuzzer's name
extern "C" int LLVMFuzzerTestOneInput(uint8_t const* data, size_t size) {
  utl::span<uint8_t const> const bytes{data, size};
  if (!HoldsFor(std::string{bytes.begin(), bytes.end()})) {
    // NOLINTNEXTLINE(bugprone-unsafe-functions): TS-29, libFuzzer reports it
    std::abort();
  }
  return 0;
}

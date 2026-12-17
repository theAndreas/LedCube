// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// The command line of the simulator in the terminal.

#ifndef LEDCUBE_SIM_OPTIONS_H_
#define LEDCUBE_SIM_OPTIONS_H_

#include <stdint.h>
#include <utl/span.h>

#include <optional>

namespace ledcube::sim {

/*
 * Returns the seed of the effects that `arguments`, as main() takes them, ask
 * for: that of `--seed N`, N from 0 to 2^32 - 1; `otherwise` where there is no
 * argument but the program's name; none for any other.
 */
std::optional<uint32_t> ReadSeed(utl::span<char const* const> arguments,
                                 uint32_t otherwise);

}  // namespace ledcube::sim

#endif  // LEDCUBE_SIM_OPTIONS_H_

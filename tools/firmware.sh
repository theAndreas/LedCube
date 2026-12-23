#!/bin/bash
#
# Copyright 2026 Andreas Burnickl
# SPDX-License-Identifier: GPL-3.0-or-later
#
# Compiles the firmware of extras/firmware/ for the Arduino Mega 2560, the target mega of
# tools/project.sh, as compile_examples.sh compiles an example: through arduino-cli, with the
# library from this repository, the warnings of BOARD_WARNINGS, and failing where it does not
# compile or warns in a file of the project's own. In gnu++17 rather than the core's gnu++11, as
# the parser of the messages asks (roadmap.md W-2); the flag comes after the core's, so it wins.
# Prints the flash and the RAM it takes. A script of the project's own, which `make firmware`
# runs, and with it `make check`; .github/workflows/firmware.yml runs it for every pull request.

set -euo pipefail

# shellcheck source=tools/common.sh
source "$(dirname "${BASH_SOURCE[0]}")/common.sh"

main() {
  if [[ $# -gt 0 ]]; then
    err "Usage: $0"
    exit 2
  fi
  select_target mega
  local build_dir
  build_dir="$(target_build_dir)"
  local -r build_path="${build_dir}/firmware"
  local output
  if ! output="$(arduino-cli compile --fqbn "${FQBN}" --library "${ROOT_DIR}" --warnings all \
    --build-path "${build_path}" \
    --build-property "compiler.cpp.extra_flags=${BOARD_WARNINGS} -std=gnu++17" \
    "${ROOT_DIR}/extras/firmware" 2>&1)"; then
    err "The firmware does not compile:"
    err "${output}"
    exit 1
  fi
  local warnings
  warnings="$(own_warnings "${output}" "${ROOT_DIR}" 1)"
  if [[ -n "${warnings}" ]]; then
    err "The firmware warns:"
    err "${warnings}"
    exit 1
  fi
  grep -E '^(Sketch uses|Global variables use)' <<< "${output}"
}

main "$@"

#!/bin/bash
#
# Copyright 2026 Andreas Burnickl
# SPDX-License-Identifier: GPL-3.0-or-later
#
# Compiles the firmware of extras/firmware/ for the Arduino Mega 2560 and the Black Pill, the
# targets mega and stm32 of tools/project.sh, or for the one named, as compile_examples.sh
# compiles an example: through arduino-cli, with the library from this repository, the warnings of
# BOARD_WARNINGS, and failing where it does not compile or warns in a file of the project's own. In
# gnu++17, as the parser of the messages asks (roadmap.md W-2), where the core of the Mega takes
# gnu++11; the flag comes after the core's, so it wins. Prints the flash and the RAM it takes, and
# fails where the README's table gives others for the Mega, or with --fix writes them in, by
# firmware_sizes.py: the Black Pill is not in the table until the firmware has run on it. A script
# of the project's own, which `make firmware` runs, and with it `make check`;
# .github/workflows/firmware.yml runs it for every pull request.
#
# Usage:
#   tools/firmware.sh [--fix] [mega|stm32]

set -euo pipefail

# shellcheck source=tools/common.sh
source "$(dirname "${BASH_SOURCE[0]}")/common.sh"

# The last two sectors of the Black Pill's flash, 256 of its 512 KB, keep the settings, Stm32Flash.h:
# the linker fails where the firmware would reach into them.
readonly STM32_FLASH=$((256 * 1024))

# Compiles the firmware for the target given, and prints what it takes.
compile() {
  select_target "$1"
  local build_dir
  build_dir="$(target_build_dir)"
  local board="${FQBN}"
  local limit=()
  if [[ "$1" == "stm32" ]]; then
    # Serial through the USB port of the board, not a USART.
    board="${FQBN},usb=CDCgen"
    limit=(--build-property "upload.maximum_size=${STM32_FLASH}")
  fi
  local output
  if ! output="$(arduino-cli compile --fqbn "${board}" --library "${ROOT_DIR}" --warnings all \
    --build-path "${build_dir}/firmware" "${limit[@]}" \
    --build-property "compiler.cpp.extra_flags=${BOARD_WARNINGS} -std=gnu++17" \
    "${ROOT_DIR}/extras/firmware" 2>&1)"; then
    err "The firmware does not compile for $1:"
    err "${output}"
    exit 1
  fi
  local warnings
  warnings="$(own_warnings "${output}" "${ROOT_DIR}" 1)"
  if [[ -n "${warnings}" ]]; then
    err "The firmware warns for $1:"
    err "${warnings}"
    exit 1
  fi
  grep -E '^(Sketch uses|Global variables use)' <<< "${output}"
}

main() {
  local fix=()
  if [[ "${1:-}" == "--fix" ]]; then
    fix=(--fix)
    shift
  fi
  if [[ $# -gt 1 || ! "${1:-mega}" =~ ^(mega|stm32)$ ]]; then
    err "Usage: $0 [--fix] [mega|stm32]"
    exit 2
  fi
  local boards=("$@")
  if ((${#boards[@]} == 0)); then
    boards=(mega stm32)
  fi
  local board
  local sizes
  for board in "${boards[@]}"; do
    sizes="$(compile "${board}")"
    echo "${board}:"
    echo "${sizes}"
    if [[ "${board}" == "mega" ]]; then
      python3 "${ROOT_DIR}/tools/firmware_sizes.py" "${fix[@]}" <<< "${sizes}"
    fi
  done
}

main "$@"

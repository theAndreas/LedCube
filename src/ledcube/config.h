// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*!
 * \file
 * \brief The switches of the library's configuration.
 *
 * Each can be given on the compiler's command line instead, as the tests and
 * `make examples` build each variant, or with arduino-cli:
 * `--build-property "compiler.cpp.extra_flags=-DLEDCUBE_USE_SPI=1"`. The
 * Arduino IDE passes a sketch's defines to no library, so for a sketch built
 * there a switch is changed here.
 */

#ifndef LEDCUBE_SRC_LEDCUBE_CONFIG_H_
#define LEDCUBE_SRC_LEDCUBE_CONFIG_H_

/*!
 * \brief `1` shifts the chain out through the hardware SPI, `0` bit-bangs it on
 *        any three pins. Any other value fails when compiling.
 *
 * With `1`, SER takes the pin MOSI and SRCLK the pin SCK, D11 and D13 on the
 * Uno, D51 and D52 on the Mega, PA7 and PA5 on the Black Pill, and RCLK any
 * other pin but MISO, D12 on the Uno, D50 on the Mega and PA6 on the Black
 * Pill, which the SPI makes an input; LedCube checks all three when compiling.
 * On an AVR SS, D10 on the Uno and D53 on the Mega, is best for RCLK: SS must
 * stay an output, or the SPI stops being the master of its bus and the next
 * Update() waits for ever. The cube then takes the bus for itself, at 8 MHz on
 * an AVR of 16 MHz and at most 12 MHz on an STM32: no other device may share
 * it. For an AVR and an STM32: on another board `1` does not compile.
 */
#ifndef LEDCUBE_USE_SPI
// NOLINTNEXTLINE(cppcoreguidelines-macro-usage): T-6, T-27, #if reads it
#define LEDCUBE_USE_SPI 0
#endif

static_assert((LEDCUBE_USE_SPI == 1) || (LEDCUBE_USE_SPI == 0),
              "LEDCUBE_USE_SPI is 1 or 0");

#endif  // LEDCUBE_SRC_LEDCUBE_CONFIG_H_

// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// The firmware of the cube, on an Arduino Mega 2560 (roadmap.md W-2) or a Black
// Pill, an STM32F411CE (W-6): the library's effects, its texts and its clocks
// in a playlist, dimmed, on the Mega by OE. A program on the PC controls it by
// the messages of docs/serial-commands.md, one a line, through the serial port
// at 115200 baud. Built in gnu++17 by `make firmware`.

#include <Arduino.h>
#include <Utl.h>
#include <stdint.h>
#include <utl/command/command_answer.h>
#include <utl/command/command_reader.h>

#include "LedCube.h"
#include "src/Messages.h"
#include "src/Persistence.h"
#include "src/Settings.h"
#include "src/Show.h"

#if defined(__AVR_ATmega2560__)
#include "src/EepromStorage.h"
#elif defined(ARDUINO_ARCH_STM32)
#include "src/FlashLog.h"
#include "src/Stm32Flash.h"
#else
#error "The firmware is built for the Arduino Mega 2560 or a Black Pill."
#endif

constexpr uint8_t kDataPin{MOSI};   // SER, the serial input of the first
constexpr uint8_t kClockPin{SCK};   // SRCLK, the shift clock of every one
constexpr uint8_t kStoragePin{SS};  // RCLK, the storage clock of every one
constexpr uint8_t kNoisePin{A0};
constexpr uint32_t kBaudRate{115200u};

namespace {

#ifdef __AVR_ATmega2560__
// OE of the layers' 74HC595, at a pin of port B, which a pulse dims by: D9
// lies in port H on the Mega, beyond the I/O space, as SelfCheck says.
constexpr uint8_t kOutputEnablePin{12};
using Timer = ledcube::OeTimer<1, kOutputEnablePin>;
using Storage = firmware::EepromStorage;
Storage storage;
#else
// Without a pin at OE, which only an AVR dims by yet: in 16 levels.
using Timer = ledcube::Timer<1>;
using Storage = firmware::FlashLog<firmware::Stm32Flash>;
firmware::Stm32Flash flash;
Storage storage{flash};
#endif
using Cube = ledcube::LedCube<kDataPin, kClockPin, kStoragePin, Timer>;
Cube cube;
using Show = firmware::Show<Cube, Timer::kMaxBrightness>;
using Persistence = firmware::Persistence<Show, Storage>;
Show show{cube};
Persistence persistence{show, storage};
firmware::Messages<Show, Persistence> messages{show, persistence};
utl::CommandReader<firmware::kLineLength> reader;

// The first byte the linker leaves free after the variables, where a heap
// would begin, by the name each toolchain gives it; the firmware takes none.
#ifdef __AVR_ATmega2560__
extern "C" char __heap_start;  // NOLINT(bugprone-reserved-identifier): avr-libc's
char const& variables_end{__heap_start};
#else
extern "C" char _end;  // NOLINT(bugprone-reserved-identifier): the core's
char const& variables_end{_end};
#endif

// The bytes between the variables and the stack, at the deepest a message is
// read from.
uint32_t FreeMemory() {
  char top{0};
  // NOLINTBEGIN(cppcoreguidelines-pro-type-reinterpret-cast): T-9, the two
  // addresses as numbers, as they lie in no one array to subtract them in
  uintptr_t const stack{reinterpret_cast<uintptr_t>(&top)};
  uintptr_t const end{reinterpret_cast<uintptr_t>(&variables_end)};
  // NOLINTEND(cppcoreguidelines-pro-type-reinterpret-cast)
  return static_cast<uint32_t>(stack - end);
}

}  // namespace

void setup() {
  Serial.begin(kBaudRate);
  // So that the effects of chance, and a shuffled playlist, show differently
  // at each start.
  auto const noise{static_cast<uint32_t>(analogRead(kNoisePin))};
  ledcube::SeedEffects(noise);
  cube.Begin();
  // Cannot fail: the cube is ready after Begin(), and Timer1 not yet running.
  utl::Discard(cube.Start());
  show.Begin();
  persistence.Load(noise);
}

void loop() {
  if (reader.Read(Serial)) {
    utl::CommandAnswer answer{Serial};
    firmware::Readings const readings{millis(), FreeMemory()};
    messages.Handle(reader.line(), reader.IsTooLong(), readings, answer);
  }
  // Refused while the frame drawn before waits to be shown: drawn again at
  // the next call.
  utl::Discard(show.Update(millis()));
  persistence.Update(millis());
}

// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// The firmware of the cube, on an Arduino Mega 2560 (roadmap.md W-2): the
// library's effects and its texts in a playlist, dimmed by OE. A program on
// the PC is to control it by messages through the serial port, which it opens
// at 115200 baud. Built in gnu++17, as the parser of the messages asks, by
// `make firmware`.

#include <Arduino.h>
#include <Utl.h>
#include <avr/pgmspace.h>
#include <stdint.h>
#include <utl/array.h>
#include <utl/flash_span.h>
#include <utl/string_view.h>

#include "LedCube.h"
#include "ledcube/animation/Transition.h"
#include "ledcube/attributes.h"

#ifndef __AVR_ATmega2560__
#error "The firmware is built for the Arduino Mega 2560, arduino:avr:mega."
#endif

constexpr uint8_t kDataPin{MOSI};   // SER, the serial input of the first
constexpr uint8_t kClockPin{SCK};   // SRCLK, the shift clock of every one
constexpr uint8_t kStoragePin{SS};  // RCLK, the storage clock of every one
// OE of the layers' 74HC595, at a pin of port B, which a pulse dims by: D9
// lies in port H on the Mega, beyond the I/O space, as SelfCheck says.
constexpr uint8_t kOutputEnablePin{12};
constexpr uint8_t kNoisePin{A0};
constexpr uint32_t kBaudRate{115200u};

namespace {

// The text the texts of the playlist run, in RAM, where a message is to write
// it.
char const kText[]{"LedCube"};

/*
 * A text of the playlist, which makes each animation by its default
 * constructor: it runs kText at `MillisecondsPerStep`, as its example does.
 */
template <typename RamText, uint16_t MillisecondsPerStep>
class ShownText {
 public:
  ShownText() : text_{utl::string_view{kText}, MillisecondsPerStep} {}
  void Step() { text_.Step(); }
  void Draw(ledcube::Frame& frame) const { text_.Draw(frame); }
  bool IsDone() const { return text_.IsDone(); }
  uint16_t GetMillisecondsPerStep() const {
    return text_.GetMillisecondsPerStep();
  }

 private:
  RamText text_;
};

using Scrolling = ShownText<ledcube::RamScrollingText, 80u>;
using Flying = ShownText<ledcube::RamFlyingText, 60u>;
using Circling = ShownText<ledcube::RamCirclingText, 80u>;
using Turning = ShownText<ledcube::RamTurningCharacters, 60u>;
using Arriving = ShownText<ledcube::RamArrivingText, 60u>;

/*
 * The show of examples/Effects, each effect after a dissolve or a wipe of
 * half a second to a second, or a cut into what starts dark, and after every
 * eighth effect one of the texts once.
 */
constexpr utl::array<ledcube::PlaylistEntry, 43> kShow PROGMEM{
    {{0u, 10u, 0u, ledcube::Transition::kDissolve, 10u},
     {1u, 0u, 2u, ledcube::Transition::kWipeDown, 5u},
     {2u, 0u, 4u, ledcube::Transition::kDissolve, 5u},
     {3u, 0u, 3u, ledcube::Transition::kWipeAlongX, 5u},
     {4u, 10u, 0u, ledcube::Transition::kWipeUp, 8u},
     {5u, 8u, 0u, ledcube::Transition::kDissolve, 8u},
     {6u, 8u, 0u, ledcube::Transition::kWipeAlongY, 5u},
     {7u, 0u, 1u, ledcube::Transition::kDissolve, 10u},
     {38u, 0u, 1u, ledcube::Transition::kDissolve, 5u},
     {8u, 0u, 1u, ledcube::Transition::kWipeDown, 5u},
     {9u, 0u, 4u, ledcube::Transition::kDissolve, 5u},
     {10u, 10u, 0u, ledcube::Transition::kWipeDown, 5u},
     {11u, 0u, 1u, ledcube::Transition::kCut, 0u},
     {12u, 0u, 4u, ledcube::Transition::kCut, 0u},
     {13u, 0u, 3u, ledcube::Transition::kWipeDown, 5u},
     {14u, 10u, 0u, ledcube::Transition::kDissolve, 8u},
     {15u, 0u, 1u, ledcube::Transition::kDissolve, 5u},
     {39u, 0u, 1u, ledcube::Transition::kDissolve, 5u},
     {16u, 0u, 2u, ledcube::Transition::kWipeDown, 5u},
     {17u, 10u, 0u, ledcube::Transition::kWipeUp, 5u},
     {18u, 20u, 0u, ledcube::Transition::kWipeDown, 5u},
     {19u, 0u, 3u, ledcube::Transition::kCut, 0u},
     {20u, 0u, 1u, ledcube::Transition::kDissolve, 5u},
     {21u, 0u, 2u, ledcube::Transition::kWipeAlongX, 5u},
     {22u, 0u, 4u, ledcube::Transition::kDissolve, 5u},
     {23u, 8u, 0u, ledcube::Transition::kWipeUp, 5u},
     {40u, 0u, 1u, ledcube::Transition::kDissolve, 5u},
     {24u, 10u, 0u, ledcube::Transition::kWipeDown, 5u},
     {25u, 0u, 1u, ledcube::Transition::kDissolve, 5u},
     {26u, 0u, 1u, ledcube::Transition::kWipeAlongX, 5u},
     {27u, 10u, 0u, ledcube::Transition::kWipeUp, 5u},
     {28u, 0u, 1u, ledcube::Transition::kWipeDown, 5u},
     {29u, 10u, 0u, ledcube::Transition::kDissolve, 5u},
     {30u, 0u, 1u, ledcube::Transition::kDissolve, 5u},
     {31u, 10u, 0u, ledcube::Transition::kWipeUp, 5u},
     {41u, 0u, 1u, ledcube::Transition::kDissolve, 5u},
     {32u, 10u, 0u, ledcube::Transition::kDissolve, 5u},
     {33u, 10u, 0u, ledcube::Transition::kWipeAlongY, 5u},
     {34u, 10u, 0u, ledcube::Transition::kWipeAlongX, 5u},
     {35u, 0u, 2u, ledcube::Transition::kDissolve, 5u},
     {36u, 60u, 1u, ledcube::Transition::kDissolve, 5u},
     {37u, 8u, 0u, ledcube::Transition::kDissolve, 5u},
     {42u, 0u, 1u, ledcube::Transition::kDissolve, 5u}}};

using Timer = ledcube::OeTimer<1, kOutputEnablePin>;
ledcube::LedCube<kDataPin, kClockPin, kStoragePin, Timer> cube;
ledcube::Playlist<
    ledcube::SineWave, ledcube::BouncingPlane, ledcube::PulsingCube,
    ledcube::PulsingSphere, ledcube::CosineSurface, ledcube::SpinningPlane,
    ledcube::Helix, ledcube::PendulumWave, ledcube::BouncingBall,
    ledcube::Heartbeat, ledcube::Rain, ledcube::RandomFill, ledcube::Lightning,
    ledcube::Splash, ledcube::DigitalRain, ledcube::UpAndDown,
    ledcube::Hourglass, ledcube::Equalizer, ledcube::FallingBlocks,
    ledcube::GrowingBox, ledcube::BouncingBox, ledcube::DiagonalPlane,
    ledcube::NestedCubes, ledcube::Tornado, ledcube::Fire, ledcube::BitPatterns,
    ledcube::TurningWireframe, ledcube::Fountain, ledcube::SettlingSnow,
    ledcube::Bubbles, ledcube::SlidingCubes, ledcube::LifeHistory,
    ledcube::TurningSlices, ledcube::Swarm, ledcube::SoundWave, ledcube::Dice,
    ledcube::Pong, ledcube::SpinningSlab, Scrolling, Flying, Circling, Turning,
    Arriving>
    playlist{utl::flash_span<ledcube::PlaylistEntry>{kShow}};

}  // namespace

void setup() {
  Serial.begin(kBaudRate);
  // So that the effects of chance show differently at each start.
  ledcube::SeedEffects(static_cast<uint32_t>(analogRead(kNoisePin)));
  cube.Begin();
  // Cannot fail: the cube is ready after Begin(), and Timer1 not yet running.
  ledcube::Discard(cube.Start());
  playlist.UseTransitions();
}

void loop() {
  // Refused while the frame drawn before waits to be shown: drawn again at
  // the next call.
  ledcube::Discard(playlist.Update(cube, millis()));
}

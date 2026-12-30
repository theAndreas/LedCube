// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "extras/control/messages/message_catalog.h"

#include <stddef.h>
#include <stdint.h>
#include <utl/array.h>
#include <utl/span.h>

#include <optional>
#include <string_view>

#include "extras/control/messages/to_number.h"
#include "extras/firmware/src/Messages.h"
#include "extras/firmware/src/Settings.h"
#include "ledcube/hardware/brightness.h"

namespace control {

namespace {

// The bound of a speed, which the firmware takes in full.
constexpr uint16_t kMaxUint16{0xFFFFu};
// The last position along an axis of the cube.
constexpr uint16_t kLastPosition{7u};
constexpr uint16_t kLastHour{23u};
constexpr uint16_t kLastMinute{59u};
// The numbers of the actions, as firmware::Action gives them.
constexpr uint16_t kFirstAction{
    static_cast<uint16_t>(firmware::Action::kStart)};
constexpr uint16_t kLastAction{static_cast<uint16_t>(firmware::Action::kSave)};

using Names = utl::span<std::string_view const>;

// In the order of firmware::WithAnimations, which examples/Effects plays.
constexpr utl::array<std::string_view, firmware::kEffects> kEffectNames{
    "Sine wave",
    "Bouncing plane",
    "Pulsing cube",
    "Pulsing sphere",
    "Cosine surface",
    "Spinning plane",
    "Helix",
    "Pendulum wave",
    "Bouncing ball",
    "Heartbeat",
    "Rain",
    "Random fill",
    "Lightning",
    "Splash",
    "Digital rain",
    "Up and down",
    "Hourglass",
    "Equalizer",
    "Falling blocks",
    "Growing box",
    "Bouncing box",
    "Diagonal plane",
    "Nested cubes",
    "Tornado",
    "Fire",
    "Bit patterns",
    "Turning wireframe",
    "Fountain",
    "Settling snow",
    "Bubbles",
    "Sliding cubes",
    "Life history",
    "Turning slices",
    "Swarm",
    "Sound wave",
    "Dice",
    "Pong",
    "Spinning slab",
    "Twisted plane",
    "Spinning frame",
    "Winding plane",
    "Tipping plane",
    "Folding plane",
    "Filling planes",
    "Filling box",
    "Unfolding voxel",
    "Rising pyramid",
    "Sparkle",
    "Toggling point",
    "Eraser",
    "Pressed voxels",
    "Dropping layer",
    "Swinging balls",
    "Wandering sphere",
    "Looping ball",
    "Corner cubes",
    "Newtons cradle",
    "Atom",
    "Christmas tree",
    "Spinning smiley",
    "Circling arrow",
    "Wandering line",
    "Ripples",
    "Sideways wave",
    "Lissajous trail",
    "Hilbert curve",
    "Fireworks",
    "Snake",
    "Metaballs",
    "Starfield",
    "Orbiting balls",
    "Twisting surface",
    "Sorted columns",
    "Radar",
    "Bird",
    "Crystal",
    "Jellyfish",
    "Pipes",
    "Life in space",
    "Plasma",
    "Gyroid",
    "Flower",
    "Sandpile",
    "Torus knot",
    "Water surface",
    "Maze",
    "Snakes",
    "Tesseract",
    "Black hole",
    "Volcano",
    "Aquarium",
    "Morphing solids",
    "Marble run",
    "Roller coaster",
    "Dominoes",
    "Beating heart",
    "Tunnel",
    "Space invaders",
    "Langtons ant",
    "Butterfly",
    "Galaxy",
    "Lorenz attractor",
    "Sloshing water",
    "Fireflies",
    "Double pendulum",
    "Rocket launch",
    "Spinning top",
    "Forest fire",
    "Dandelion",
    "Ferris wheel",
    "Moebius strip",
    "Ising model",
    "Rolling cube",
    "Vibrating plate",
    "Inchworm",
    "Dna",
    "Wind turbine",
    "Carousel",
    "Spring",
    "Umbrella",
    "Sailboat",
    "Hot air balloon",
    "Lighthouse",
    "Flag",
    "Crane",
    "Candle",
    "Saturn",
    "Spider",
    "Trampoline",
    "Seasons",
    "Gyroscope",
    "Pumpjack",
    "Staircase",
    "Kite",
    "Water wheel",
    "Slinky",
    "Hanoi towers",
    "Moon phases",
    "Helicopter",
    "Northern lights",
    "Yo yo",
    "Metronome",
    "Submarine",
    "Well",
    "Frog",
    "Menger sponge",
    "Drawbridge",
    "Solar eclipse",
    "Whale",
    "Lava lamp",
    "Octopus",
    "Lift",
    "Popcorn",
    "Parachutist",
    "Seesaw",
    "Chick",
    "Mushroom",
    "Snail",
    "Conveyor belt",
    "Dripstone cave",
    "Knights tour",
    "Eight queens",
    "Percolation",
    "Caterpillar",
    "Shadow letters",
    "Melting crystal",
    "Plasma ball",
    "Cell division"};

constexpr utl::array<std::string_view, firmware::kTextKinds> kKindNames{
    "Scrolling", "Flying", "Circling", "Turning", "Arriving"};

constexpr utl::array<std::string_view, kLastAction - kFirstAction + 1u>
    kActionNames{"Start", "Stop", "Next", "Clear", "Save"};

constexpr utl::array<std::string_view, 2> kOffOn{"Off", "On"};
constexpr utl::array<std::string_view, 2> kAloneOrPlaylist{"Effect alone",
                                                           "Shown"};
constexpr utl::array<std::string_view, 2> kOrders{"In order", "Shuffled"};
constexpr utl::array<std::string_view, 2> kDarkOrLit{"Dark", "Lit"};

// An option sent with a number, and one only answered.
constexpr Option Number(char letter, std::string_view label, uint16_t maximum,
                        Names names = {}) {
  return Option{letter, label, Argument::kNumber, 0u, maximum, names, false};
}
constexpr Option Answered(char letter, std::string_view label,
                          Argument argument, Names names = {}) {
  return Option{letter, label, argument, 0u, 0u, names, true};
}

constexpr utl::array<Option, 2> kActionOptions{
    {{'A', "Action", Argument::kNumber, kFirstAction, kLastAction,
      Names{kActionNames}, false},
     Answered('R', "Running", Argument::kNumber, Names{kOffOn})}};
constexpr utl::array<Option, 1> kBrightnessOptions{
    {Number('B', "Brightness", ledcube::kMaxFineBrightness)}};
constexpr utl::array<Option, 2> kEffectOptions{
    {Number('E', "Effect", firmware::kEffects - 1u, Names{kEffectNames}),
     Number('S', "Milliseconds per step", kMaxUint16)}};
constexpr utl::array<Option, 2> kPlaylistOptions{
    {Number('A', "Playlist", 1u, Names{kAloneOrPlaylist}),
     Number('M', "Order", 1u, Names{kOrders})}};
constexpr utl::array<Option, 3> kTextOptions{
    {Number('K', "Kind", firmware::kTextKinds - 1u, Names{kKindNames}),
     Number('S', "Milliseconds per step", kMaxUint16),
     {'T', "Text", Argument::kText, 0u, 0u, {}, false}}};
constexpr utl::array<Option, 4> kVoxelOptions{
    {Number('X', "X", kLastPosition), Number('Y', "Y", kLastPosition),
     Number('Z', "Z", kLastPosition),
     Number('L', "Lit", 1u, Names{kDarkOrLit})}};
constexpr utl::array<Option, 2> kTimeOptions{
    {Number('H', "Hour", kLastHour), Number('M', "Minute", kLastMinute)}};
constexpr utl::array<Option, 3> kStatusOptions{
    {Answered('V', "Version", Argument::kText),
     Answered('U', "Seconds running", Argument::kNumber),
     Answered('F', "Bytes free", Argument::kNumber)}};

constexpr utl::array<Message, firmware::kStatusMessage> kMessages{
    {{firmware::kActionMessage, "Action", kActionOptions},
     {firmware::kBrightnessMessage, "Brightness", kBrightnessOptions},
     {firmware::kEffectMessage, "Effect", kEffectOptions},
     {firmware::kPlaylistMessage, "Playlist", kPlaylistOptions},
     {firmware::kTextMessage, "Text", kTextOptions},
     {firmware::kVoxelMessage, "Voxel", kVoxelOptions},
     {firmware::kTimeMessage, "Time", kTimeOptions},
     {firmware::kStatusMessage, "Status", kStatusOptions}}};

}  // namespace

namespace message_catalog {

utl::span<Message const> Messages() { return kMessages; }

Message const* FindMessage(uint8_t number) {
  for (Message const& message : kMessages) {
    if (message.number == number) {
      return &message;
    }
  }
  return nullptr;
}

Option const* FindOption(Message const& message, char letter) {
  for (Option const& option : message.options) {
    if (option.letter == letter) {
      return &option;
    }
  }
  return nullptr;
}

std::string_view FindValueName(Option const& option, std::string_view value) {
  std::optional<uint16_t> const number{ToNumber(value)};
  if (!number.has_value() || (*number < option.minimum)) {
    return std::string_view{};
  }
  size_t const index{static_cast<size_t>(*number - option.minimum)};
  return (index < option.value_names.size()) ? option.value_names[index]
                                             : std::string_view{};
}

}  // namespace message_catalog

}  // namespace control

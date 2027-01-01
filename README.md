# LedCube

An Arduino library that drives an 8x8x8 LED cube of 74HC595 shift registers: a frame of 512
voxels drawn by a sketch, shown layer by layer, and transformations that shift and turn it.

## Installing

LedCube needs [Utl](https://github.com/theAndreas/Utl), a small standard library for the AVR. It
uses much of it: `Bit` for every bit it reads or writes, the voxels of a frame and the port
registers among them, `array`, views of text and of tables in flash, `variant`, and a
`reference_wrapper` made when compiling; avr-gcc in C++11 has none of these, and the ETL, which
LedCube took before, lacks the last. It needs [AtmegaTimer](https://github.com/theAndreas/AtmegaTimer)
as well, which runs the timers of the ATmega328P and the ATmega2560 and owns their interrupts: the
timer of a cube calls `Update()` and `Light()` through it, so that a sketch writes no interrupt, and
one code of the timer serves the Uno and the Mega, whose Timer3 to Timer5 it has as well. None of
them is in the Library Manager yet: clone all three into the `libraries` folder of your sketchbook,
LedCube at its release and the others at the versions that release is built against, or take the
`.zip` of a release on GitHub and add it in the Arduino IDE by "Add .ZIP Library":

```bash
git clone --branch v0.14.1 https://github.com/theAndreas/Utl ~/Arduino/libraries/Utl
git clone --branch v0.4.0 https://github.com/theAndreas/AtmegaTimer ~/Arduino/libraries/AtmegaTimer
git clone --branch v0.4.0 https://github.com/theAndreas/LedCube ~/Arduino/libraries/LedCube
```

It is built and checked for the Arduino Uno (`arduino:avr:uno`) and the Arduino Mega 2560
(`arduino:avr:mega`), and built for an STM32, the [Black Pill](docs/display.md#on-an-stm32). On a board with an
ATmega328P, as the Uno and the Nano, or an ATmega2560, as the Mega, it writes the pins through their
port registers; on any other AVR it calls the core's `digitalWrite()`, which is slower, and has no
timer: the sketch calls `Update()`. On the Mega the chain keeps to its time at pins of ports A to G
alone: ports H to L, D6 to D9, D14 to D17, D42 to D49 and A8 to A15, take a write some 8 cycles
rather than 2, and a bit-banged `Update()` 4056 cycles rather than 1864.

## Using it

```cpp
#include <LedCube.h>

// The pins at SER, SRCLK and RCLK of the chain of 74HC595, and Timer1, which
// shows a layer 800 times a second: 100 frames a second.
ledcube::LedCube<11, 13, 10, ledcube::Timer<1>> cube;

void setup() {
  cube.Begin();
  // None of these can fail: the cube is ready after Begin(), Timer1 not yet
  // running, the cube running after Start(), no frame waits to be shown yet,
  // and the voxel lies within it.
  utl::Discard(cube.Start());
  utl::Discard(cube.Draw([](ledcube::Frame& frame) { frame.SetVoxelAt(3, 4, 7); }));
  utl::Discard(cube.SetNextFrameReady());
}

void loop() {}
```

`ledcube::Timer<1>` takes Timer1 of the ATmega328P, as on the Uno and the Nano: `Begin()` sets it
up, `Start()` starts it, so that its interrupt calls `Update()` 800 times a second, which takes 100
to 135 µs a call on the Uno, and `Stop()` stops it. Timer1 is then taken: the Servo library, and
`analogWrite()` on pins 9 and 10, no longer work. On the Mega, `ledcube::Timer<3>` to
`ledcube::Timer<5>` take its Timer3 to Timer5 as well, and so do the timers of
[docs/display.md](docs/display.md) by the same numbers. The pins of the timer then lose
`analogWrite()`: 11 and 12 for Timer1, 5, 2 and 3 for Timer3, 6, 7 and 8 for Timer4, 46, 45 and 44
for Timer5. The Servo library takes Timer5 first, then Timer1, Timer3 and Timer4, twelve servos
each, so that a cube on Timer4 leaves it 36 servos and one on Timer3 24. A cube without a timer,
`ledcube::LedCube<11, 13, 10>`, leaves the calls of `Update()` to the sketch, at a steady pace, as
on another board.

### Two frames

The cube holds two frames of 64 bytes each: the one it shows and the next one, which the sketch
draws on. `Draw()` lends the sketch the next frame, a `ledcube::Frame`, for one call of the function
it is given, and every function that sets or gets a voxel, and every transformation, works on that
frame. Update() shows one layer of the shown frame per call, so that a frame takes eight calls, a
refresh; after the top layer it shows the next frame, once `SetNextFrameReady()` marked it drawn and
the shown frame has had the refreshes that `SetFrameDuration()` asks, each 10 ms from Timer1. The
next frame then starts as a copy of the one now shown, so that a sketch draws on what it sees;
`ClearVoxels()` starts it empty instead. Until it is shown, `next_frame_ready()` is true, and
`Draw()` returns `ledcube::Error::kWrongState` without calling the function, as `Update()` may copy
into the next frame at any time: a sketch draws again once it is false.

Each function that takes coordinates and ends in `At` checks them and returns
`ledcube::Error::kOutOfRange` beyond the cube; its twin without `At` does not check, for a loop whose
bounds keep it within.

### Errors

A function that can fail returns Utl's `utl::Status`, or a `utl::Result` where it reads a value, as
`GetVoxelAt()` does. The codes are those of `ledcube::Error`, the group `ledcube` of Utl's errors, and
compare with a Status as they are: `if (drawn == ledcube::Error::kWrongState)`. As in Utl, a sketch
may drop the Status of a call that draws, which draws nothing beyond the cube. The calls whose
Status a sketch has to look at warn when it is dropped: `Start()` and `Stop()` of the cube, `Draw()`,
`SetNextFrameReady()`, `ReadGlyph()`, `StartAt()` and `Update()` of a player, and `Update()`,
`Shuffle()` and `SetFavourite()` of a playlist. `utl::Discard()` drops one on purpose, with the reason in a comment,
and a Result gives its value or a fallback:

```cpp
utl::Discard(cube.Start());  // cannot fail after Begin()
utl::Result<bool> const lit{frame.GetVoxelAt(3, 4, 7)};  // or Error::kOutOfRange
bool const on{lit.ValueOr(false)};
```

### Transformations

The functions of `ledcube/graphics/transform.h` work on a frame: they shift its voxels by one along
an axis, dropping those at the edge or turning them around to the other, turn the circles of its
planes about an axis, turn the whole frame a quarter about an axis, and mirror it across one. A
circle and a quarter turn take a single plane as well, so that a slice of the cube turns alone:

```cpp
utl::Status const drawn{cube.Draw([](ledcube::Frame& frame) {
  ledcube::ShiftUpward(frame, true);  // the top layer comes in at the bottom
})};  // kWrongState while the frame drawn before waits to be shown
```

### Shapes

The functions of `ledcube/graphics/draw.h` light a shape on a frame and leave the other voxels as
they were. A box lies between two opposite corners, given as `ledcube::Voxel`s in either order, and
is filled, only its walls, or only its edges; one voxel thick, it is a rectangle. A sphere lies
about the center of the cube, its radius in half voxels, and is filled or only its shell. A line
runs between two voxels, by Bresenham's steps, the same in either direction. A circle lies in a
plane of the cube, a `ledcube::Plane`, about the cube's central axis, its radius in half voxels as
well, and is filled or only its ring:

```cpp
utl::Status const drawn{cube.Draw([](ledcube::Frame& frame) {
  // None can fail: the voxels and the plane lie within the cube, and the axis and the styles
  // are named.
  ledcube::DrawBox(frame, ledcube::Voxel{0, 0, 0}, ledcube::Voxel{7, 7, 7},
                   ledcube::BoxStyle::kEdges);  // a wireframe of the cube
  ledcube::DrawSphere(frame, 5, ledcube::SphereStyle::kFilled);
  ledcube::DrawLine(frame, ledcube::Voxel{0, 7, 0}, ledcube::Voxel{7, 0, 7});
  ledcube::DrawCircle(frame, ledcube::Plane{ledcube::Axis::kZ, 0}, 7, ledcube::CircleStyle::kRing);
})};
```

### Integer math

Animations need a sine and a distance, but the Uno has no floating point unit. `ledcube::Sine()`
and `ledcube::Cosine()` take an angle in 256ths of a turn, a `uint8_t` that wraps around by itself,
and return the value times 127, from a table of 65 bytes in flash.
`ledcube::SquaredDistanceToCenter()` gives the squared distance of a voxel to the center of the
cube in half voxels, 3 to 147, so that a sphere needs no square root:

```cpp
uint8_t const height{static_cast<uint8_t>((ledcube::Sine(phase) + 127) / 32)};  // 0 to 7
bool const inside{ledcube::SquaredDistanceToCenter(x, y, z) <= (5 * 5)};  // a sphere
```

### Boards, brightness and levels

[docs/display.md](docs/display.md) shows what drives the cube beyond this: the
[Black Pill](docs/display.md#on-an-stm32), an STM32; the
[hardware SPI](docs/display.md#hardware-spi), by which `Update()` takes a third to a half of its
time on an AVR; the [brightness](docs/display.md#brightness) of the cube, in 16 levels, or in 256 with OE at a
pin; and [levels per voxel](docs/display.md#levels-per-voxel), 11 of them.

### Animations, effects and texts

A `ledcube::Player` plays an animation, one of the library's or a class of the sketch's own:

```cpp
ledcube::Player<ledcube::SineWave> player;  // in setup(): player.Start<ledcube::SineWave>();

void loop() {
  // kWrongState while the frame drawn before waits to be shown: drawn at the next call.
  utl::Discard(player.Update(cube, millis()));
}
```

[docs/effects.md](docs/effects.md) shows how to write an
[animation](docs/effects.md#animations) and play several from a playlist, in order or shuffled,
with transitions between them, and lists the [effects](docs/effects.md#effects), the
[fonts](docs/effects.md#fonts) and the [texts](docs/effects.md#text) of the library.

## Wiring

The chain is nine 74HC595: one for the layers and one per row of a layer.
[docs/wiring.md](docs/wiring.md) gives their order and the bits each takes, and describes the
boards in [hardware/](hardware), which document this cube and are not for building anew.
`examples/WiringCheck` lights each part of a cube just built in turn, and
[docs/wiring.md](docs/wiring.md#checking-the-wiring) says which fault points to which joint or wire.

## The firmware

[extras/firmware/](extras/firmware/README.md) is the sketch with everything, for the Arduino Mega
2560 and the Black Pill, an STM32F411CE, on which it has not run yet: all effects, the texts and the
time of day in a playlist, controlled through the serial port by
[messages](docs/serial-commands.md), from the Serial Monitor or the window of `make control`, and its
settings kept across a reset. On the Mega it needs C++17, which `make firmware` sets;
[its README](extras/firmware/README.md) says what the Arduino IDE needs for it.

<!-- firmware-sizes -->
| Memory of the Mega | The firmware takes | There is | Share |
|---|---|---|---|
| Flash | 105350 | 253952 | 41 % |
| RAM | 2333 | 8192 | 28 % |
<!-- /firmware-sizes -->

## Flash and RAM

What the examples take on the Uno and the Mega:

<!-- sizes -->
| Example | Flash, uno/default | Flash, uno/spi | Flash, mega/default | Flash, mega/spi | RAM, uno/default | RAM, uno/spi | RAM, mega/default | RAM, mega/spi |
|---|---|---|---|---|---|---|---|---|
| AnalogClock | 3166 | 3128 | 3418 | 3380 | 172 | 172 | 172 | 172 |
| Brightness | 2204 | 2166 | 2454 | 2416 | 172 | 172 | 172 | 172 |
| CirclingTime | 4408 | 4370 | 4660 | 4622 | 190 | 190 | 190 | 190 |
| FewEffects | 8460 | 8422 | 8772 | 8734 | 292 | 292 | 292 | 292 |
| SineWave | 2234 | 2196 | 2482 | 2444 | 164 | 164 | 164 | 164 |
| Texts | 6642 | 6604 | 6892 | 6854 | 191 | 191 | 191 | 191 |
| WiringCheck | 2614 | 2576 | 2862 | 2824 | 179 | 179 | 179 | 179 |
| Demo | 4408 | 4370 | 4646 | 4608 | 155 | 155 | 155 | 155 |
| Levels | 2792 | 2730 | 3042 | 2980 | 564 | 564 | 564 | 564 |
| SelfCheck | 18922 | 14278 | 22356 | 14730 | 519 | 504 | 549 | 504 |
| Effects |  |  | 89772 | 89688 |  |  | 917 | 915 |
<!-- /sizes -->

`Effects` plays every effect and does not fit the Uno, for which `FewEffects` plays eight. The STM32
is not in the table yet, as the library has not run on the board.

## Developing

The dev container in [.devcontainer/](.devcontainer/README.md) carries every tool; `make` lists
every build and check. [docs/developing.md](docs/developing.md) shows them, how to flash a board,
and how to see the cube without one: `make sim` in the terminal, `make web` in the browser,
`make control` in a window. The plan lies in [docs/roadmap.md](docs/roadmap.md).

## Licence

GPL-3.0-or-later, see [LICENSE](LICENSE).

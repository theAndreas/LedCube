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
git clone --branch v0.13.3 https://github.com/theAndreas/Utl ~/Arduino/libraries/Utl
git clone --branch v0.3.0 https://github.com/theAndreas/AtmegaTimer ~/Arduino/libraries/AtmegaTimer
git clone --branch v0.4.0 https://github.com/theAndreas/LedCube ~/Arduino/libraries/LedCube
```

It is built and checked for the Arduino Uno (`arduino:avr:uno`) and the Arduino Mega 2560
(`arduino:avr:mega`), and built for an STM32, the [Black Pill](#on-an-stm32). On a board with an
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
  ledcube::Discard(cube.Start());
  ledcube::Discard(cube.Draw([](ledcube::Frame& frame) { frame.SetVoxelAt(3, 4, 7); }));
  ledcube::Discard(cube.SetNextFrameReady());
}

void loop() {}
```

`ledcube::Timer<1>` takes Timer1 of the ATmega328P, as on the Uno and the Nano: `Begin()` sets it
up, `Start()` starts it, so that its interrupt calls `Update()` 800 times a second, which takes 100
to 135 µs a call on the Uno, and `Stop()` stops it. Timer1 is then taken: the Servo library, and
`analogWrite()` on pins 9 and 10, no longer work. On the Mega, `ledcube::Timer<3>` to
`ledcube::Timer<5>` take its Timer3 to Timer5 as well, and so do the timers of the sections below
by the same numbers. The pins of the timer then lose `analogWrite()`: 11 and 12 for Timer1, 5, 2
and 3 for Timer3, 6, 7 and 8 for Timer4, 46, 45 and 44 for Timer5. The Servo library takes Timer5
first, then Timer1, Timer3 and Timer4, twelve servos each, so that a cube on Timer4 leaves it 36
servos and one on Timer3 24. A cube without a timer, `ledcube::LedCube<11, 13, 10>`, leaves the
calls of `Update()` to the sketch, at a steady pace, as on another board.

### On an STM32

The library is built for the Black Pill, an STM32F411CE, with the core
[STM32duino](https://github.com/stm32duino/Arduino_Core_STM32) 3.1.0: every effect, text and
transition, as on the AVR. It has not run on the board yet. A sketch is the same as on the Uno:
`ledcube::Timer<1>` is TIM1 there, calls `Update()` and dims the cube through `SetBrightness()`,
and `ledcube::Timer<2>` to `ledcube::Timer<5>` take TIM2 to TIM5, where the chip has them.
With the chain at the core's `MOSI`, `SCK` and `SS`, PA7, PA5 and PA4 on the Black Pill, the
examples run on either board without a change, but for `Demo`, `Levels` and `SelfCheck`, which
take what only an AVR has:

```cpp
ledcube::LedCube<MOSI, SCK, SS, ledcube::Timer<1>> cube;
```

The levels per voxel of `BamTimer`, the finer brightness of `OeTimer` and `LEDCUBE_USE_SPI` stay
the AVR's. The pins go through the core's `digitalWrite()`; how long `Update()` takes by it, and so
how dark the lowest levels get, is still to be measured. Leave the pins of the timer taken without
`analogWrite()`: it sets the timer to a frequency of its own, and the cube's pace and brightness
with it. `tone()` and the Servo library take other timers on the Black Pill, TIM10 and TIM11. But
`noTone(pin, true)`, which gives the timer of `tone()` back, turns off the interrupt that TIM10
shares with TIM1, and a cube on `Timer<1>` stands still: call `noTone(pin)`, or take another timer.

The 74HC595 at 5 V take more for HIGH than the 3.3 V of an STM32: SER, SRCLK and RCLK each
go through a buffer with TTL inputs at 5 V, as a 74AHCT125. The Arduino IDE warns that Utl names the
AVR alone as its architecture; it compiles all the same.

### Hardware SPI

By default `Update()` shifts the chain out bit by bit, on any three pins. With `LEDCUBE_USE_SPI` at
`1` the AVR's hardware SPI shifts it out instead, at 8 MHz on the Uno, and `Update()` takes a
third to a half of its time: some 540 to 1020 cycles rather than 1635 to 2120, 3 to 5% of the CPU
at 800 calls a second, derived from simavr, whose SPI is slower than the chip's, and still to be
measured on the board. SER is then at MOSI and SRCLK at SCK, D11 and D13 on the Uno and D51 and D52
on the Mega, as the examples wire them, and RCLK at any other pin but MISO, D12 and D50, which the
SPI makes an input; LedCube refuses other pins when compiling. SS, D10 and D53, is best for RCLK:
SS must stay an output, or the SPI stops being the master of its bus and `Update()` waits for
ever. The cube takes the bus for itself: no other device may share it. The Arduino IDE passes no
define to a library, so set the switch in `src/ledcube/config.h`; with arduino-cli,
`--build-property "compiler.cpp.extra_flags=-DLEDCUBE_USE_SPI=1"` sets it without a change.

### Brightness

A cube given a timer that dims, `ledcube::Timer<1>`, takes 16 levels of
brightness, from 0, dark, to `ledcube::kMaxBrightness`, 15, the full, which it starts at. Each level
lights a layer for a share of its 1.25 ms, by the lightness of CIE 1931, so that each step looks as
large as the one before: level 8 lights it a fifth of the time, level 1 for 9 µs. Below the full,
Timer1's second interrupt calls `Light()`, which lights each layer late:

```cpp
ledcube::LedCube<11, 13, 10, ledcube::Timer<1>> cube;

void setup() {
  // Begin() and Start() as above, then:
  ledcube::Discard(cube.SetBrightness(8));  // cannot fail after Begin(): 8 is a level
}
```

`Update()` darkens the layer before, shifts the next one out, and leaves it to `Light()`, which
latches it and shifts in the zeros for the next darkening. The board ties OE of its 74HC595 to
ground, so only such a latch of zeros darkens a layer, and the next `Update()` waits for the zeros
to be shifted: a layer is lit at least that long. Bit-banged, that is some 40 µs, measured by
SelfCheck in simavr, so that levels 1 to 3 light alike; through the hardware SPI some 19 µs,
estimated, so that levels 1 and 2 light alike. A sketch that never sets a level below the full has
no second interrupt. Before `Begin()`, `SetBrightness()` returns `ledcube::Error::kWrongState`, and
for a cube without a timer it does not compile. The example `Brightness` fades the cube up and
down.

With OE of the layers' 74HC595 at a pin, as the 2x board drawn in KiCad brings it out at pin 5 of
SV5 (see [The boards](#the-boards)), `ledcube::OeTimer` dims without that bound, in 256 levels, up to
`Timer::kMaxBrightness`, 255:

```cpp
using Timer = ledcube::OeTimer<1, 9>;  // Timer1, OE at D9 or any other free pin
ledcube::LedCube<11, 13, 10, Timer> cube;

// In setup(), after cube.Begin() and cube.Start():
ledcube::Discard(cube.SetBrightness(1));  // cannot fail: 1 is a level
```

Each 17th level is as bright as one of the 16: 136 is their 8. Level 1 lights a layer 0.7 µs, as
measured in simavr, where the latches of zeros alone come to 40 µs. Up to level 58 `Update()` lights
the layer by a pulse at OE and waits for its end, 48 µs at most; above, `Light()` lights it late, as
before. The brightest levels, from about 250, light alike, as the time to shift a layer is always
dark. Until `cube.Begin()` the pull-up at OE keeps the cube dark. With OE at SS, D10 on the Uno and D53
on the Mega, and the hardware SPI, which makes that pin an output, call `digitalWrite(SS, HIGH)` before `cube.Begin()`;
otherwise the cube shows what its 74HC595 held at power-on for a few microseconds.

### Levels per voxel

A cube given `ledcube::BamTimer<1>` lights each voxel at a level of its own, 11 of them from
0, dark, to `ledcube::kMaxLevel`, 10, each visibly brighter than the one below. It holds two
`ledcube::Picture` of 256 bytes in place of the two frames, and `Draw()` lends the sketch the next
picture; a `ledcube::Pen` sets a voxel at its level, and `Picture::Draw()` lays a shape, an effect or
a text drawn on a frame at a pen's level. Timer1's second interrupt shows the four bit planes of each
layer in turn, by bit angle modulation, and calls `Light()` at every level:

```cpp
ledcube::LedCube<11, 13, 10, ledcube::BamTimer<1>> cube;

void setup() {
  cube.Begin();
  ledcube::Discard(cube.Start());  // cannot fail after Begin()
  ledcube::Discard(cube.Draw([](ledcube::Picture& picture) {
    picture.SetVoxel(3, 4, 7, ledcube::Pen{2});  // a dim glow
    picture.Draw(ledcube::Pen{ledcube::kMaxLevel}, [](ledcube::Frame& frame) {
      frame.SetVoxelsX(0, 7, 0xFF);  // a row at the top, at the full
    });
  }));
  ledcube::Discard(cube.SetNextFrameReady());  // cannot fail: it runs
}
```

A drawing on a `ledcube::Frame` works as before, as an animation that a `ledcube::Player` plays: it
is given the voxels lit at any level, and what it leaves lit is shown at the full level, the rest
dark. That takes 128 bytes of the stack while it draws. An animation that also has
`Draw(ledcube::Picture&) const` draws at its levels instead, as `ledcube::Fire` and
`ledcube::DigitalRain` do. The four planes take some 30% of the CPU
bit-banged, measured in simavr, and an estimated 11% through the hardware SPI, against 9% and 3% of a
cube of frames. `SetBrightness()` dims the whole on top, but each plane's share of a layer must hold
the interrupt that shifts in the next, so it takes no level below 13 bit-banged, and none below 10
through the hardware SPI, and returns `ledcube::Error::kOutOfRange` there; 0 darkens the cube. The
example `Levels` sends a layer up through the cube with a trail that fades below it.

With OE at a pin, `ledcube::OeBamTimer<1, 9>` shows the levels per voxel just so and takes
every brightness of the 256 of `ledcube::OeTimer`: a plane whose share of the layer is too
short for the interrupt after it is lit by a pulse at OE within its own interrupt, which waits for
the pulse's end, some 52 µs at most. It takes 30% of the CPU at the full brightness, as
`ledcube::BamTimer`, and up to 47% at the dark levels, where each pulse shifts the zeros
as well, bit-banged and measured in simavr; through the hardware SPI an estimated 11 to 20%.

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
`Shuffle()` and `SetFavourite()` of a playlist. `ledcube::Discard()` drops one on purpose, with the reason in a comment,
and a Result gives its value or a fallback:

```cpp
ledcube::Discard(cube.Start());  // cannot fail after Begin()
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

### Animations

An animation is a class of its own with four functions, as Wordclock writes its own: `Step()` moves
it on by one step, `Draw(frame) const` draws it, `IsDone() const` says whether it has come to its
end, and `GetMillisecondsPerStep() const` how long a step takes. A `ledcube::Player` plays one of
the animations it is given at a time, holding it in place, so that it takes the RAM of the largest
alone; `Start<T>()` makes a new one, and `Update()`, called from `loop()`, steps it once a step is
due and draws it whenever the cube is ready for the next frame. That frame starts as a copy of the
one shown, so an animation that draws only what moves clears it first:

```cpp
class Blink {
 public:
  void Step() { lit_ = !lit_; }
  void Draw(ledcube::Frame& frame) const {
    if (lit_) {
      frame.SetVoxels();
    } else {
      frame.ClearVoxels();
    }
  }
  static bool IsDone() { return false; }  // blinks on and on
  static uint16_t GetMillisecondsPerStep() { return 500u; }

 private:
  bool lit_{false};
};

ledcube::Player<Blink> player;  // in setup(): player.Start<Blink>();

void loop() {
  // kWrongState while the frame drawn before waits to be shown: drawn at the next call.
  ledcube::Discard(player.Update(cube, millis()));
}
```

An animation of more than one phase is a state machine, as Wordclock's are: its phases in an `enum
class`, `Step()` going to the function of the phase it is in, each change of phase a function with
a name, and `IsDone()` true in its last; `ledcube::BouncingPlane` is one.

A `ledcube::Playlist` plays animations one after another from a table in flash, and from the first
again after the last; its animations are made by their default constructors. Each entry is an
animation's index among those it is given, the seconds it plays at most, and how often it runs to
its end: 0 s set no limit, and runs 0 start it anew at each end until its seconds. An entry takes 6
bytes of flash:

```cpp
constexpr utl::array<ledcube::PlaylistEntry, 2> kShow PROGMEM{
    {{0, 30, 0}, {1, 20, 0}}};  // the wave for 30 s, the blinking for 20 s
ledcube::Playlist<ledcube::SineWave, Blink> playlist{
    utl::flash_span<ledcube::PlaylistEntry>{kShow}};

void loop() { ledcube::Discard(playlist.Update(cube, millis())); }  // as the Player's
```

`Shuffle()` plays the entries in an order of chance instead, each once a round and in another order
each round, the first of a round never the last of the one before where there are two or more, for a
table of up to 64 entries.
The order comes from `ledcube::Xorshift32`, a small generator of pseudo-random numbers of the
library, seeded by the sketch, as from the noise of a pin that is not connected:

```cpp
void setup() {
  // ... cube.Begin() and cube.Start()
  // Cannot fail: kShow has fewer than 65 entries.
  ledcube::Discard(playlist.Shuffle(static_cast<uint32_t>(analogRead(A0))));
}
```

`PlayInOrder()` plays them in the order of the table again, from the entry after the one that
plays, and `Skip()` ends the entry that plays at the next `Update()`, which starts the next, as from
a button or a message.

Every entry is a favourite until `SetFavourite()` leaves it out, for a table of up to 64 entries:
the playlist plays the favourites alone, in order and shuffled, so that a sketch chooses its
entries while it runs, as from a button or a message, with the table in flash as it is. An entry
left out while it plays plays on to its end, and the last favourite cannot be left out, which
`kWrongState` says:

```cpp
// Cannot fail: kShow has an entry 1 and another favourite.
ledcube::Discard(playlist.SetFavourite(1, false));  // the blinking no more
```

An entry may say how the playlist passes into it, and in how many tenths of a second: the picture
shown before turns into the first picture of the entry's animation, which stands still until the
transition is over, and then starts to move, its seconds counted from there. A dissolve takes the
voxels over one by one in an order of chance, each exactly once, from a 9-bit LFSR; a wipe takes
them over plane by plane, down or up through the layers, or along x or y. An entry that names none
cuts, as before; the next run of an entry starts with none. A playlist plays them once
`UseTransitions()` is called, as `Shuffle()` is, which links their code, some 700 to 800 bytes of
flash; a sketch that never calls it cuts into every entry. After a transition the animation goes on
from its own picture on dark:

```cpp
constexpr utl::array<ledcube::PlaylistEntry, 2> kShow PROGMEM{
    {{0, 30, 0, ledcube::Transition::kDissolve, 10},    // into the wave in 1 s
     {1, 20, 0, ledcube::Transition::kWipeDown, 8}}};  // a curtain into the blinking

void setup() {
  // ... cube.Begin() and cube.Start()
  playlist.UseTransitions();
}
```

### Effects

The library brings animations of its own, in `ledcube/effect/`, each for a `Player`.
`ledcube::SineWave` is a wave that runs out from the cube's central axis, a crest each 4 voxels and
one passing each second, on and on; `examples/SineWave` plays it. The others:

| Effect | What it shows | Done after |
|---|---|---|
| `ledcube::CosineSurface` | a surface at the height of cos(x) + cos(y), a wave along each axis | never |
| `ledcube::BouncingPlane` | a plane that moves through the cube and back, along z, then x, then y | 2.6 s |
| `ledcube::PulsingCube` | the edges of a cube that grows from the center to the cube's edges and back | 0.6 s |
| `ledcube::PulsingSphere` | the shell of a sphere that grows from the center to the faces and back | 0.8 s |
| `ledcube::SpinningPlane` | an upright plane through the central axis that turns about it | never |
| `ledcube::Helix` | a double helix, a turn over the cube's height, that turns about the axis | never |
| `ledcube::PendulumWave` | eight pendulums of slightly different paces that fall in and out of step | 10.2 s |
| `ledcube::BouncingBall` | a small ball that falls and bounces off the bottom, each time lower | 2 s |
| `ledcube::Heartbeat` | the shell of a sphere that pulses in a double beat, "ba-dum" | 0.8 s |
| `ledcube::Rain` | twelve drops that fall through the cube, in columns of chance | never |
| `ledcube::RandomFill` | voxels lit at random until the cube is full, then darkened at random | 3.8 s |
| `ledcube::Lightning` | a zigzag bolt from the top to the bottom that flashes twice and goes out | 0.5 s |
| `ledcube::Splash` | a drop that falls down the axis and splashes a ring across the bottom | 0.66 s |
| `ledcube::DigitalRain` | the drops of the rain with a tail of two voxels, as in "The Matrix"; with levels a tail of four that fades | never |
| `ledcube::UpAndDown` | the voxels of the top layer dropping one by one to the bottom and rising again, in orders of chance | 8.65 s |
| `ledcube::Hourglass` | sand that trickles from the top half through the middle and piles up in the bottom half, then the hourglass turns over | 6.6 s |
| `ledcube::Equalizer` | sixteen bars that jump to heights of chance and spring back, as those of a spectrum | never |
| `ledcube::FallingBlocks` | flat blocks that fall and stack up, and a full layer that flashes and disappears: a game of falling blocks that plays itself | never |
| `ledcube::GrowingBox` | the edges of a box that grows from a corner to the cube's edges and shrinks into another corner | 1.5 s |
| `ledcube::BouncingBox` | the edges of a small box that flies through the cube at a speed of its own along each axis and bounces off the faces | 5 s |
| `ledcube::DiagonalPlane` | a plane across the diagonal, x + y + z the same, that moves from a corner to the opposite one and back | 2.1 s |
| `ledcube::NestedCubes` | the edges of four cubes one in another, lit from the inside out, a step behind each other, and put out again | 0.56 s |
| `ledcube::Tornado` | a funnel of four strands, a point at the bottom and the cube's width at the top, that twists upward and turns about the axis | never |
| `ledcube::Fire` | embers that flicker on the bottom, and six sparks that rise from them and go out the sooner the higher they get; with levels each ember glows at a level of chance and a spark dims as it rises | never |
| `ledcube::BitPatterns` | four patterns of bit operations on a voxel's coordinates and the time, 3.2 s each: bands of x ^ y ^ z that move along the diagonal, a Sierpinski tetrahedron that rises, a checkerboard of squares 1, 2 and 4 voxels wide, and planes across the diagonal that move toward a corner | 12.8 s |
| `ledcube::TurningWireframe` | the edges of a cube, then of an octahedron, each tumbling about its center for 10.24 s, twice about z and three times about x at once | 20.48 s |
| `ledcube::Fountain` | eight drops that shoot up from the middle of the bottom in directions of chance, fly outward on parabolas and fall back, each shot up anew once it lands | never |
| `ledcube::SettlingSnow` | sixteen flakes that drift down in a wind that turns now and then and pile up where they land, nothing falling through, until the cube is full; then the snow sinks away a layer each 320 ms | by chance, 22 to 30 s, mostly 23 to 27 s |
| `ledcube::Bubbles` | four small cubes of 2 x 2 x 2 voxels that come up through the bottom at places of chance, rise and wobble aside on the way, each coming up anew once it has risen out | never |
| `ledcube::SlidingCubes` | 24 small cubes of 2 x 2 x 2 voxels on a grid of 4 x 4 x 4 cells, of which one at a time slides a way of chance until it meets a wall or another cube, 200 slides | by chance, some 25 to 33 s, mostly 27 to 30 s |
| `ledcube::LifeHistory` | Conway's Game of Life on the 8 x 8 cells of the bottom layer, whose edges wrap around, a generation each 150 ms, the generations before it rising a layer a step, so that the height shows the time; it starts anew with cells of chance where life dies out or stands still | never |
| `ledcube::TurningSlices` | about a voxel in 4 lit by chance, of which a slice of 2 planes across an axis of chance turns a quarter in a direction of chance, step by step in 280 ms, the outer circle of each plane moving 7 voxels and the inner ones fewer, so that all arrive together; then a rest of 200 ms and the next slice, as the layers of a puzzle cube turn | never |
| `ledcube::Swarm` | ten points that fly together as a flock of birds does, each turning toward the heading and the center of the swarm and away from one that comes too near, drawn through the cube by a goal that moves to a place of chance every 3.2 s; each with a tail a voxel behind it at its top speed | never |
| `ledcube::SoundWave` | a wall of 1 to 8 layers, a height of chance, that spreads from an upright edge of chance as a quarter circle to the opposite edge, a voxel wider each 60 ms, and the next wave at once | never |
| `ledcube::Dice` | a die of the cube's size, its twelve edges and the pips of each face, that tumbles by quarter turns about x or y, 8 to 12 of them, ever slower, and rests 3 s with a number of chance on top | by chance, 5.25 to 7.55 s |
| `ledcube::Pong` | a ball of a voxel between two paddles of 3 x 3 voxels on the left and the right face, which follow it once it comes near and now and then miss it; the face of a miss flashes twice and the ball is served anew, until three are missed | by chance, mostly 8 to 53 s, now and then longer |
| `ledcube::SpinningSlab` | an upright slab about two voxels thick through the central axis, symmetric about it, reaching to the walls, that turns about it | never |
| `ledcube::TwistedPlane` | an upright plane through the central axis, twisted as a corkscrew, that turns about it | never |
| `ledcube::SpinningFrame` | the outline of an upright plane through the central axis that turns about it | never |
| `ledcube::WindingPlane` | an upright plane whose layers start to turn one after another and stop so too, then turn back | 5.46 s |
| `ledcube::TippingPlane` | a plane through the center that turns about a horizontal axis, tipping over and over | never |
| `ledcube::FoldingPlane` | an upright plane that folds as a door from one side face to the next, round the cube | 1.92 s |
| `ledcube::FillingPlanes` | the cube filled plane by plane and emptied again, along z, then x, then y | 3.84 s |
| `ledcube::FillingBox` | a solid box that grows from a corner, an edge or a side of chance until the cube is full, and shrinks into another | 1.5 s |
| `ledcube::UnfoldingVoxel` | a voxel drawn out to a line, the line to a plane and the plane to the whole cube, and back | 2.1 s |
| `ledcube::RisingPyramid` | a stepped pyramid that pushes up out of the bottom layer and sinks back into it | 1.2 s |
| `ledcube::Sparkle` | voxels of chance that flash up, two at first, then ever more, up to 20 at once, and fewer again | 3.04 s |
| `ledcube::TogglingPoint` | a point that wanders by chance and switches each voxel it passes, on or off | never |
| `ledcube::Eraser` | an eraser of 2 x 2 x 2 voxels that wanders through the full cube by chance and puts out what it touches | 12 s |
| `ledcube::PressedVoxels` | a voxel in each column, drawn apart from the bottom layer to heights of chance and pressed flat again | 1.4 s |
| `ledcube::DroppingLayer` | the top layer that drops to the bottom row by row and rises again from its middle outward | 2.1 s |
| `ledcube::SwingingBalls` | three balls of 2 x 2 x 2 voxels that swing through the center, one along each axis | never |
| `ledcube::WanderingSphere` | the shell of a sphere that circles about the central axis and grows and shrinks on its way | never |
| `ledcube::LoopingBall` | a ball of 2 x 2 x 2 voxels that falls, leaves at the bottom and comes back at the top at a place of chance | never |
| `ledcube::CornerCubes` | eight cubes of 2 x 2 x 2 voxels in the corners that slide along the edges and pass one another | 1.44 s |
| `ledcube::NewtonsCradle` | Newton's cradle: four balls in a row under a beam, of which the first and the last swing out in turn | 0.98 s |
| `ledcube::Atom` | a nucleus of 2 x 2 x 2 voxels and three electrons, each on a circle across an axis of its own | never |
| `ledcube::ChristmasTree` | a Christmas tree that turns, its lights blinking and a star at its top | never |
| `ledcube::SpinningSmiley` | a smiley on an upright plane through the central axis that turns about it | never |
| `ledcube::CirclingArrow` | an arrow that runs around the four side faces | never |
| `ledcube::WanderingLine` | a line of 20 voxels that runs around the four side faces, its height wandering by chance | never |
| `ledcube::Ripples` | three drops that fall at places of chance and spread as rings across the bottom | never |
| `ledcube::SidewaysWave` | an upright curtain across the cube that waves sideways | never |
| `ledcube::LissajousTrail` | a point that runs along a Lissajous curve through the cube, with a trail behind it | never |
| `ledcube::HilbertCurve` | a Hilbert curve, one path through all the voxels, that fills the cube and then draws itself in | 10.24 s |

Each effect steps at a pace of its own, on which the times above rest. Made with a time of a step
in milliseconds, it steps at that instead: `player.Start<ledcube::BouncingPlane>(uint16_t{30})`
bounces the plane at twice its pace, done after 1.3 s. A playlist makes its effects by their
default constructors, at their own pace.

The effects of chance draw from one generator, which a sketch seeds once in `setup()`, as from
the noise of a pin that is not connected: `ledcube::SeedEffects(analogRead(A0))`. Without it they
draw from a seed of 1, and show the same at each start.

`ledcube::ToCoordinate()` turns a value of `Sine()` or `Cosine()` into a coordinate of the cube, as
the effects place a voxel on a circle; `ledcube::ToCoordinateOnACircle()` does so on a smaller
circle about the middle, of a diameter of 0 to 7 voxels.

An effect that is done ends its playlist entry, or starts anew for the entry's next run.
`examples/Effects` plays those up to `SpinningSlab` in a playlist, `examples/MoreEffects` those from
`TwistedPlane` on, as all together do not fit into the Uno's flash; each after a transition.

`ledcube::AnalogClock` shows a time of day as an analog clock, upright on the front face, read
from the front: 12 at the top, a mark at 12, 3, 6 and 9, the minute hand to the edge and the hour
hand two voxels and a half from the middle, so that it points to each of the 12 hours apart. It
shows the time it is made with, a `TimeOfDay` as `CirclingTime` takes it, for 10 s and is then
done; a time beyond the day shows the marks alone. As it needs a time, it is not among the effects
of a playlist: the sketch starts it anew with the time of then.
`examples/AnalogClock` keeps a clock by `millis()` from a time set in the sketch:

```cpp
ledcube::Player<ledcube::AnalogClock> player;

void loop() {
  if (player.IsDone()) {  // at the start, and each 10 s
    player.Start<ledcube::AnalogClock>(ledcube::TimeOfDay{hours, minutes});
  }
  ledcube::Discard(player.Update(cube, millis()));
}
```

### Fonts

`ledcube::kFontPc8x8`, in `ledcube/font/FontPc8x8.h`, holds a glyph of 8x8 pixels for each
character code of the IBM PC, read with `pgm_read_byte()`. `ledcube::kFontSprite5x8`, in
`ledcube/font/FontSprite5x8.h`, is a proportional font of the ASCII characters, the umlauts and
the degree sign, 1 to 5 columns wide; `ledcube::ReadGlyph()` reads the glyph of a character, by
its code point: `0xE4` for ae, `0xB0` for the degree sign. Both lie in flash.

### Text

`ledcube::ScrollingText`, in `ledcube/text/`, is an animation that runs a text in flash once across
the front face from the right to the left, a column each step, and is done once it has left. The
front and the left are those the transformations name: `ShiftForward()` moves towards x = 0, the
front, and `ShiftLeft()` towards y = 0, the left, so the text comes in at y = 7. It draws in
`kFontSprite5x8`, a dark column after each glyph; the text is UTF-8, so the umlauts and the degree
sign are written as they are, and a character the font lacks is left out. A sketch plays it, again
each time it is done:

```cpp
ledcube::Player<ledcube::ScrollingText> player;

void loop() {
  if (player.IsDone()) {  // at the start, and once the text has left
    player.Start<ledcube::ScrollingText>(F("Hello, cube: 23\xC2\xB0" "C"), uint16_t{80u});
  }
  ledcube::Discard(player.Update(cube, millis()));
}
```

`ledcube::FlyingText`, beside it, flies the characters of a text one after another from the back of
the cube to its front: each appears in the middle of the back plane, flies a plane forward each
step, holds at the front for 8 steps, and the next appears at the back; once the last has held, it
is done. It draws in the same font, from the same UTF-8:

```cpp
ledcube::Player<ledcube::FlyingText> player;

void loop() {
  if (player.IsDone()) {  // at the start, and after the last character
    player.Start<ledcube::FlyingText>(F("LedCube"), uint16_t{60u});
  }
  ledcube::Discard(player.Update(cube, millis()));
}
```

`ledcube::CirclingText` runs a text once round the cube as a belt, across its four side faces: it
comes in at the right of the front face as `ScrollingText` does, runs on round the corner across
the left side, the back and the right side, so that it reads from outside on each face, and is done
once it has gone round and left where it came in. It draws in the same font, from the same UTF-8:

```cpp
ledcube::Player<ledcube::CirclingText> player;

void loop() {
  if (player.IsDone()) {  // at the start, and once the text has gone round
    player.Start<ledcube::CirclingText>(F("Round the LedCube"), uint16_t{80u});
  }
  ledcube::Discard(player.Update(cube, millis()));
}
```

`ledcube::CirclingTime` runs a time of day round the cube the same way, as "HH:MM" in 24 hours,
"09:05" with its leading zeros; a time beyond the day, as from a clock that is not set, runs as
"--:--". It shows the time it is given and does not count on: where the time comes from, a clock
chip, `millis()` or the network, is the sketch's, which starts it anew with the time of then once it
is done. `examples/CirclingTime` keeps a clock by `millis()` from a time set in the sketch:

```cpp
ledcube::Player<ledcube::CirclingTime> player;

void loop() {
  if (player.IsDone()) {  // at the start, and once the time has gone round
    player.Start<ledcube::CirclingTime>(ledcube::TimeOfDay{hours, minutes}, uint16_t{80u});
  }
  ledcube::Discard(player.Update(cube, millis()));
}
```

`ledcube::TurningCharacters` shows the characters of a text two at a time, the first in the middle
of the front face and the second in the middle of the back, each reading from outside, and turns
the pair about the cube's upright axis: it holds for 8 steps, then turns a quarter, a column each
step along the belt `CirclingText` runs on, so that in 7 steps each character has gone round a
corner onto the next side face. After four quarters the pair is back where it started, and the
next takes its place; the last character of an odd number turns alone. Once the last pair has gone
round, it is done. It draws in the same font, from the same UTF-8:

```cpp
ledcube::Player<ledcube::TurningCharacters> player;

void loop() {
  if (player.IsDone()) {  // at the start, and after the last pair
    player.Start<ledcube::TurningCharacters>(F("LedCube"), uint16_t{60u});
  }
  ledcube::Discard(player.Update(cube, millis()));
}
```

`ledcube::ArrivingText` brings the characters of a text in one after another: each comes in at the
corner of the front and the left face, runs a column each step along the left side and round the
corner onto the back, along the belt `CirclingText` runs on, until it stands in the middle of the
back, read from the front. From there it flies to the front as with `FlyingText`, and flashes
there three times, each a step dark and a step lit; then the next comes in. Once the last has
flashed, it is done. It draws in the same font, from the same UTF-8:

```cpp
ledcube::Player<ledcube::ArrivingText> player;

void loop() {
  if (player.IsDone()) {  // at the start, and after the last character
    player.Start<ledcube::ArrivingText>(F("LedCube"), uint16_t{60u});
  }
  ledcube::Discard(player.Update(cube, millis()));
}
```

`examples/Texts` plays the five that run a text, all but `CirclingTime`, one after another.

Each of these texts runs a text in RAM as well, as one a sketch writes or a message brings:
`ledcube::RamScrollingText`, `RamFlyingText`, `RamCirclingText`, `RamTurningCharacters` and
`RamArrivingText` take a `utl::string_view` where the others take `F()`. The text keeps a view of
it, not a copy, so it stays as it is, where it is, until the text is done:

```cpp
char message[] = "Hello";  // written by the sketch
ledcube::Player<ledcube::RamScrollingText> player;

void loop() {
  if (player.IsDone()) {
    player.Start<ledcube::RamScrollingText>(utl::string_view{message}, uint16_t{80u});
  }
  ledcube::Discard(player.Update(cube, millis()));
}
```

## Wiring

The chain is nine 74HC595: one for the layers and one per row of a layer. For each layer,
`Update()` shifts out nine bytes, the most significant bit first, and latches them with a pulse
on RCLK: first the layer, its bit z set for the layer z, then the rows y = 0 to 7 of that layer,
bit x for the voxel at x. So the byte of the layers ends in the 74HC595 farthest from SER, and
the row y = 7 in the first. Before it shifts the nine bytes, `Update()` latches zeros into the
whole chain, so that the transistor of the layer shown before has switched off when the rows of
the next layer latch: it would light them otherwise, a faint ghost one layer off. The cube is
dark while the nine bytes are shifted, about 5% of the time between two interrupts, or 1% through
the SPI.

### The boards

[hardware/](hardware) holds two boards, each with three 74HC595 chained on the board, as
KiCad files, in the board's folder `KiCad/`, imported from the Eagle files they were drawn in
(roadmap.md D-9). `595_3x2891` drives 24 columns, three rows of a layer, through three UDN2981 source
drivers. `595_2x2891` drives 16 columns, two rows, through two UDN2981, and the eight layers
through eight N-channel MOSFETs at the outputs of its third 74HC595, as the files of KiCad show
them, with the IRLML6344 as a proposal. A cube takes the 3x board twice and the 2x board once, in this order from SER:

| In the chain | Board | Its three 74HC595 hold |
|---|---|---|
| First | `595_3x2891` | the rows y = 7, 6 and 5 |
| Second | `595_3x2891` | the rows y = 4, 3 and 2 |
| Last | `595_2x2891` | the rows y = 1 and 0, and the layers |

Each board takes SRCLK, RCLK, GND and SER at pins 1 to 4 of its connector SV5, and its supply
at JP1. The schematic leaves the serial output of its last 74HC595 (QH', pin 9) open: a wire
from it to SER of the next board makes the chain. OE of every 74HC595 is tied to ground and
SRCLR to VCC on the boards as built, so the outputs are always on: the cube shows what the registers hold at power-on
until `Begin()` clears them, and only a latch of zeros darkens a layer, so that it is lit at least as long as the
zeros take to shift, the bound of the darkest levels under [Brightness](#brightness).
The files of `595_2x2891` in KiCad bring OE of its third 74HC595 out at pin 5 of SV5, with a
pull-up, and a resistor at the gate of each MOSFET, for the 256 levels of
`ledcube::OeTimer` (roadmap.md D-10). Pins 1 to 4 stay as they were.

**Not for building anew.** The files document this cube, they are no board to make: the 2x board
as KiCad shows it has never been made, and the design is not one to choose today. Its UDN2981 lose
1.5 to 2 V, so that an LED's current and brightness depend on the supply and on each part, and
dimming takes OE, the resistors at the gates and a latch of zeros at the end of each pulse. A cube
built anew is better served by shift registers whose outputs sink a constant current, as the
TLC5916, the STP16CP05 or the MAX6968: one resistor sets the current, and OE takes a PWM. As they
sink, the columns are the cathodes and the layers the anodes, switched by P-channel MOSFETs, so
such a cube is wired otherwise than this one (roadmap.md D-11).

## Flash and RAM

What the examples take on the Uno and the Mega:

<!-- sizes -->
| Example | Flash, uno/default | Flash, uno/spi | Flash, mega/default | Flash, mega/spi | RAM, uno/default | RAM, uno/spi | RAM, mega/default | RAM, mega/spi |
|---|---|---|---|---|---|---|---|---|
| AnalogClock | 3166 | 3128 | 3418 | 3380 | 172 | 172 | 172 | 172 |
| Brightness | 2204 | 2166 | 2454 | 2416 | 172 | 172 | 172 | 172 |
| CirclingTime | 4404 | 4366 | 4656 | 4618 | 191 | 191 | 191 | 191 |
| Demo | 4416 | 4378 | 4654 | 4616 | 155 | 155 | 155 | 155 |
| Effects | 24848 | 24864 | 25124 | 25140 | 294 | 294 | 294 | 294 |
| Levels | 2792 | 2730 | 3042 | 2980 | 564 | 564 | 564 | 564 |
| MoreEffects | 13022 | 13034 | 13286 | 13298 | 314 | 314 | 314 | 314 |
| SelfCheck | 18652 | 14002 | 22058 | 14402 | 519 | 504 | 549 | 504 |
| SineWave | 2234 | 2196 | 2482 | 2444 | 164 | 164 | 164 | 164 |
| Texts | 6618 | 6580 | 6868 | 6830 | 191 | 191 | 191 | 191 |
<!-- /sizes -->

## Developing

The dev container in [.devcontainer/](.devcontainer/README.md) carries every tool. `make` lists
every build and check, the same CI runs:

```bash
make setup    # the pinned Arduino core and Utl, once
make lint     # the checks of seconds; make fmt formats
make tests    # the tests on the host
make check    # all of it, warnings as errors, as CI
```

The dev container builds, and the host flashes. On Linux the variant **LedCube (Linux, with the
Arduino)** flashes as well: it hands `/dev/ttyUSB0` to the container, so it starts only with the
board plugged in. The host gives its user access to the board once, here for one with a CH340, whose
ids `lsusb` shows, and the board is then plugged in anew:

```bash
echo 'SUBSYSTEM=="tty", ATTRS{idVendor}=="1a86", ATTRS{idProduct}=="7523", TAG+="uaccess"' |
  sudo tee /etc/udev/rules.d/70-arduino-ch340.rules
sudo udevadm control --reload
```

In the container, with the pins of an example adapted to the cube:

```bash
arduino-cli compile --fqbn arduino:avr:uno --library . examples/Demo
arduino-cli upload --fqbn arduino:avr:uno --port /dev/ttyUSB0 examples/Demo
arduino-cli monitor --port /dev/ttyUSB0 --config baudrate=115200
```

The table of flash and RAM above is checked against the build: `make check` fails where it
differs from what `make examples` measures, and `make sizes FIX=1` writes the measured table in.
[examples/SelfCheck](examples/SelfCheck) runs in simavr what only the board shows. The plan lies
in [docs/roadmap.md](docs/roadmap.md).

`make sim` shows the cube without the board, in the terminal: the library on the host plays a sine
wave and a text, and [sim/](sim) reads back from its pins what the cube would light, each layer
from above, the front at the bottom, and the cube from the front. Ctrl+C ends it. The effects
of chance differ from one start to the next; the seed is shown below the cube, and
`build/host/ledcube_sim --seed N` plays the show of seed N again. `make web` shows
the same in the browser, in 3D, at http://localhost:8000; the page loads three.js from the
internet. The first run installs Emscripten into `build/emsdk-<version>`, about 1.8 GB.

`make control` opens the control program of [extras/control](extras/control) in a window: the
firmware of [extras/firmware](extras/firmware) runs on a simulated board, its cube is drawn in 3D
and turned by dragging; a panel sets by controls whatever the firmware's messages set, and a
console sends the messages as lines and reads each answer back into names. Connected to a serial
port, it controls the firmware on a real cube in the same way. It needs wxWidgets, which the dev
container has.

The checks, the CI and the dev container come from the
[template](https://github.com/theAndreas/embedded-cpp-template); `uv run copier update` brings
its newest version. What is the project's own for them lies in `tools/project.sh` and
`tools/project.mk`.

## Licence

GPL-3.0-or-later, see [LICENSE](LICENSE).

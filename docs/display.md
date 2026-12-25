# Driving the cube

What drives the cube beyond the first sketch of the [README](../README.md): an STM32, the
hardware SPI, and the timers that dim the whole cube or each voxel.

## On an STM32

The library is built for the Black Pill, an STM32F411CE, with the core
[STM32duino](https://github.com/stm32duino/Arduino_Core_STM32) 3.1.0: every effect, text and
transition, as on the AVR. It has not run on the board yet. A sketch is the same as on the Uno:
`ledcube::Timer<1>` is TIM1 there, calls `Update()` and dims the cube through `SetBrightness()`,
and `ledcube::Timer<2>` to `ledcube::Timer<5>` take TIM2 to TIM5, where the chip has them.
With the chain at the core's `MOSI`, `SCK` and `SS`, PA7, PA5 and PA4 on the Black Pill, the
examples run on either board without a change, but for `Demo` and `SelfCheck`, which take what only
an AVR has, and `Levels`, which needs `LEDCUBE_USE_SPI` there:

```cpp
ledcube::LedCube<MOSI, SCK, SS, ledcube::Timer<1>> cube;
```

The [levels per voxel](#levels-per-voxel) of `ledcube::BamTimer<1>` need `LEDCUBE_USE_SPI` on an
STM32; the finer brightness of `OeTimer` and `OeBamTimer` stays the AVR's. The pins go
through the core's `digitalWrite()`, or, with `LEDCUBE_USE_SPI`, the bytes through the
[hardware SPI](#hardware-spi), which should be quicker; how long `Update()` takes by either, and so how
dark the lowest levels get, is still to be measured. Leave the pins of the timer taken without
`analogWrite()`: it sets the timer to a frequency of its own, and the cube's pace and brightness
with it. `tone()` and the Servo library take other timers on the Black Pill, TIM10 and TIM11. But
`noTone(pin, true)`, which gives the timer of `tone()` back, turns off the interrupt that TIM10
shares with TIM1, and a cube on `Timer<1>` stands still: call `noTone(pin)`, or take another timer.

The 74HC595 at 5 V take more for HIGH than the 3.3 V of an STM32: SER, SRCLK and RCLK each
go through a buffer with TTL inputs at 5 V, as a 74AHCT125. The Arduino IDE warns that Utl names the
AVR alone as its architecture; it compiles all the same.

## Hardware SPI

By default `Update()` shifts the chain out bit by bit, on any three pins. With `LEDCUBE_USE_SPI` at
`1` the hardware SPI shifts it out instead, at 8 MHz on the Uno, and `Update()` takes a
third to a half of its time: some 540 to 1020 cycles rather than 1635 to 2120, 3 to 5% of the CPU
at 800 calls a second, derived from simavr, whose SPI is slower than the chip's, and still to be
measured on the board. SER is then at MOSI and SRCLK at SCK, D11 and D13 on the Uno and D51 and D52
on the Mega, as the examples wire them, and RCLK at any other pin but MISO, D12 and D50, which the
SPI makes an input; LedCube refuses other pins when compiling. SS, D10 and D53, is best for RCLK:
SS must stay an output, or the SPI stops being the master of its bus and `Update()` waits for
ever. On an STM32 it is the core's `SPI`, at 12 MHz at most, on the Black Pill with SER at PA7, SRCLK
at PA5 and RCLK at any pin but PA6, its MISO; SS, PA4, is free there, and the examples take it for
RCLK. The cube takes the bus for itself: no other device may share it. The Arduino IDE passes no
define to a library, so set the switch in `src/ledcube/config.h`; with arduino-cli,
`--build-property "compiler.cpp.extra_flags=-DLEDCUBE_USE_SPI=1"` sets it without a change.

## Brightness

A cube given a timer that dims, `ledcube::Timer<1>`, takes 16 levels of
brightness, from 0, dark, to `ledcube::kMaxBrightness`, 15, the full, which it starts at. Each level
lights a layer for a share of its 1.25 ms, by the lightness of CIE 1931, so that each step looks as
large as the one before: level 8 lights it a fifth of the time, level 1 for 9 µs. Below the full,
Timer1's second interrupt calls `Light()`, which lights each layer late:

```cpp
ledcube::LedCube<11, 13, 10, ledcube::Timer<1>> cube;

void setup() {
  // Begin() and Start() as in the README, then:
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
SV5 (see [The boards](wiring.md#the-boards)), `ledcube::OeTimer` dims without that bound, in 256 levels, up to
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

## Levels per voxel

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

On an STM32 the same sketch runs with `LEDCUBE_USE_SPI` at `1`, and does not compile without: the
core's `digitalWrite()` takes some 80 us to shift in the zeros, as long as the shortest plane lasts.
`SetBrightness()` takes no level below 11 there but 0. That bound is estimated, with a margin, and may
fall once the time of the interrupts is measured on the board. It is made for the 96 MHz of the Black
Pill. Below some 40 MHz the cube still starts at the full brightness, but the darkest levels of its
voxels merge, and `SetBrightness()` takes no level but 0; on a much faster chip they may merge at the
least brightness it takes.

With OE at a pin, `ledcube::OeBamTimer<1, 9>` shows the levels per voxel just so and takes
every brightness of the 256 of `ledcube::OeTimer`: a plane whose share of the layer is too
short for the interrupt after it is lit by a pulse at OE within its own interrupt, which waits for
the pulse's end, some 52 µs at most. It takes 30% of the CPU at the full brightness, as
`ledcube::BamTimer`, and up to 47% at the dark levels, where each pulse shifts the zeros
as well, bit-banged and measured in simavr; through the hardware SPI an estimated 11 to 20%.

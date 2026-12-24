# Changes

What changed in each version of LedCube, and what a user of the library has to do to take it.
What the next version brings is in `changelog.d/`, an entry for each change, until its release
gathers them here: `make changelog`, with `VERSION=` for the first one.

## v0.4.0

Against v0.3.0, two changes ask a sketch to change: the timers of a cube are renamed and come from
AtmegaTimer, which a sketch installs beside Utl and which owns their interrupts, and the time of a
step is asked of an effect rather than of its class. New are the Arduino Mega 2560 with its Timer3
to Timer5, a speed for each effect, texts from RAM, and a playlist that shuffles up to 64 entries,
skips one and goes back to the order of its table.

What a sketch changes:

- **AtmegaTimer 0.3.0:** a sketch installs it, as `library.properties` pins it. It owns the
  interrupts of the timer it runs: a sketch removes the `ISR(TIMER1_COMPA_vect)` and
  `ISR(TIMER1_COMPB_vect)` it wrote for the cube, as the second no longer links beside
  AtmegaTimer's.
- **The timers:** `ledcube::Atmega328pTimer1` is now `ledcube::Timer<1>`, `Atmega328pTimer1Oe<9>`
  `OeTimer<1, 9>`, `Atmega328pTimer1Bam` `BamTimer<1>` and `Atmega328pTimer1OeBam<9>`
  `OeBamTimer<1, 9>`. A sketch no longer calls their `Begin()`: `LedCube::Begin()` sets the timer
  up, stopped, `Start()` starts it and `Stop()` stops it. A cube that was given no timer and
  whose sketch called `Update()` from Timer1's interrupt is given `ledcube::Timer<1>` instead.
- **Begin() of a second cube:** a timer drives the cube `Begin()` was called on last; the one
  before keeps its state but is no longer updated.
- **SetBrightness():** before `Begin()` it returns `ledcube::Error::kWrongState`, as the timer takes
  the level only once it is set up.
- **Start():** it returns `ledcube::Error::kWrongState` as well where the timer runs already,
  started by another than the cube.
- **`GetMillisecondsPerStep()` of an effect** is a member function now, no longer `static` nor
  `constexpr`: a sketch that called it on the class, as `ledcube::Rain::GetMillisecondsPerStep()`,
  calls it on an effect.

What is new:

- **The Mega:** the library is built and checked for `arduino:avr:mega` as well as for the Uno, and
  its timers, `Timer`, `OeTimer`, `BamTimer` and `OeBamTimer`, are there as on the Uno. It writes
  the pins of the Mega through their port registers, as on the Uno, so that `Update()` keeps to its
  time.
- **Timer3 to Timer5:** on the Mega, `Timer<3>`, `Timer<4>` and `Timer<5>`, and the other timers
  by those numbers, take the timers the ATmega2560 alone has, so that a sketch keeps Timer1 for
  the Servo library or `analogWrite()` on pins 11 and 12.
- **The hardware SPI on the Mega:** with `LEDCUBE_USE_SPI`, SER and SRCLK are at D51 and D52, and
  RCLK at any other pin but D50, best at D53.
- **The examples:** they take the chain at the core's `MOSI`, `SCK` and `SS`, D11, D13 and D10 on
  the Uno as before and D51, D52 and D53 on the Mega.
- **The speed of an effect:** each effect takes the time of a step in milliseconds in its
  constructor, and keeps its own pace where it is made without one:
  `player.Start<ledcube::Rain>(uint16_t{30})` lets the rain fall at 30 ms a step rather than its
  60; 0 steps it at each `Update()`. A playlist makes its effects by their default constructors, at
  their own pace, as before.
- **A text in RAM:** `ledcube::RamScrollingText`, `RamFlyingText`, `RamCirclingText`,
  `RamTurningCharacters` and `RamArrivingText` take a `utl::string_view`, as of a text a sketch
  writes or a message brings. The text keeps a view of it, not a copy: it stays as it is until the
  text is done. `ledcube::ScrollingText` and the other four keep their names and read from flash,
  as `F()` gives it.
- **A playlist of 64 entries:** `Shuffle()` and `SetFavourite()` take a table of up to 64 entries,
  rather than 32, and refuse one only beyond that.
- **Skip:** `Playlist::Skip()` ends the entry that plays, or the transition into it, at the next
  `Update()`, which starts the next entry, in order or drawn.
- **Back in order:** `Playlist::PlayInOrder()` plays the entries in the order of the table again
  once `Shuffle()` played them in an order of chance, from the entry after the one that plays.

What it costs, on the Uno:

- **In all**, the examples take some 710 to 860 bytes more flash than at v0.3.0, `Effects`, which
  plays the most, some 1460, and 12 to 21 bytes more RAM: most of it is AtmegaTimer's setup of the
  timer and its two interrupts.
- **The timers:** Timer1 counts each cycle, 20000 a layer at 16 MHz, rather than 2500 at a prescaler
  of 8; the levels light as long as before. Level 1 of `Timer<1>` lights a layer some 40 µs
  bit-banged, not 38, as each interrupt takes some 25 cycles more for the call through
  AtmegaTimer.
- **An effect** keeps its time of a step in 2 bytes of RAM.
- **A playlist** takes 8 bytes more RAM for the entries played and those left out, while a sketch
  that shuffles takes some 300 bytes of flash less than before.
- **A text** takes flash only for the kind a sketch uses, from flash or from RAM.
- The README's table gives each example's flash and RAM, on the Uno and on the Mega.

## v0.3.0

Against v0.2.0, three changes ask a sketch to change: the functions of a frame that take
coordinates are renamed, Utl is installed at 0.13.3, and a timer of the sketch's own needs two
members more. New are levels per voxel, a dimming in 256 levels for a cube with OE at a pin, 38
effects, two text animations, favourites in a playlist, and the boards in KiCad.

What a sketch changes:

- **Names of a frame's functions:** those that take coordinates are named as those of a picture:
  the checked one ends in `At`, its unchecked twin has the plain name, as `at()` and `operator[]`
  of `std::array`. `SetVoxel()`, `ClearVoxel()`, `WriteVoxel()`, `GetVoxel()`, `GetVoxelsX()`,
  `SetVoxelsX()` and those along y and z are now `SetVoxelAt()` and so on, and check as they did;
  `SetVoxelFast()` and the other functions ending in `Fast` are now `SetVoxel()` and so on, and
  check nothing, as before. A sketch renames its calls in that order, first each checked call to
  its name with `At`, then each call ending in `Fast` to the name without it, so that no checked
  call turns into an unchecked one. A call of the old checked name now compiles to the unchecked
  twin where its Status is dropped, so rename before you build: one whose Status or Result is used
  fails to compile.
- **Utl 0.13.3:** a sketch installs Utl at 0.13.3 rather than 0.5.0, as `library.properties` pins
  it. LedCube uses nothing that changed since 0.5.0. A sketch that uses Utl itself meets what
  changed there: `from_chars()` of two pointers returns a `from_chars_result` rather than a
  `Result` (0.11.0), `to_chars()` and `from_chars()` of an unscoped enum no longer compile (0.9.0),
  and `utl::byte` is new (0.6.0), so that a sketch that writes `using namespace utl;` writes
  `::byte` for Arduino's.
- **Tests on the host:** `<Utl.h>` includes Utl's reader of commands since 0.12.0, which takes the
  core's `Stream`; a sketch that tests against a mock of the core of its own gives it one.
- **A timer of your own:** one written after `ledcube::Atmega328pTimer1` and given to a `LedCube`
  now needs a `kMaxBrightness` and a `Show()` as well, as `Atmega328pTimer1` has them.

What is new:

- **Levels per voxel:** `ledcube::Picture` holds the 512 voxels at 11 levels each, 0 for dark to
  `ledcube::kMaxLevel`, in four bit planes of 256 bytes in all. A `ledcube::Pen` sets a voxel at
  its level, and `Picture::Draw()` lays what is drawn on a `Frame`, a shape, an effect or a text,
  at a pen's level. The levels are spaced as the eye sees them, so that each looks brighter than
  the one below. `LedCube<11, 13, 10, ledcube::Atmega328pTimer1Bam>` holds two pictures and shows
  them by bit angle modulation through both interrupts of Timer1; the sketch calls `Light()` from
  the second at every level. `Draw()` lends a `Picture`, or a `Frame` as before, whose voxels it
  shows at the full level, so that the Player, the Playlist and the effects play on such a cube
  unchanged. `SetBrightness()` of such a cube dims the whole, down to level 13 bit-banged and 10
  through the hardware SPI; below, it returns `ledcube::Error::kOutOfRange`, and 0 darkens the
  cube. The example `Levels` sends a layer up through the cube with a trail that fades below it.
- **Dimming by OE:** `ledcube::Atmega328pTimer1Oe<9>`, given to a `LedCube` as its timer, takes
  256 levels of brightness for a cube with OE of its layers at a pin, as the 2x board in KiCad
  brings it out, at any pin the chain does not take. The darkest lights a layer for 0.7 us, where
  the 16 levels of `Atmega328pTimer1` come to 38 us at the least. `Timer::kMaxBrightness`, 255, is
  the full, and 17 times a level of the 16 is the same brightness. Cubes without OE at a pin
  change nothing.
- **Levels per voxel with OE:** `LedCube<11, 13, 10, ledcube::Atmega328pTimer1OeBam<9>>` shows
  pictures as `Atmega328pTimer1Bam` does, and `SetBrightness()` takes every level from 1 to 255,
  without the bound of that timer: a plane too short for its interrupt is lit by a pulse at OE.
- **Animations with levels:** an animation may have a second `Draw()`, of a `Picture`, which a
  `ledcube::Player` and a `ledcube::Playlist` call where the cube is given `Atmega328pTimer1Bam`
  or `Atmega328pTimer1OeBam`; on a cube of frames, and for an animation without one, nothing
  changes. A transition of a Playlist still draws in one bit, at the full level, so the levels
  show once it is over. Fire and DigitalRain are the first effects with levels.
- **Effects:** 38, in `ledcube/effect/`, each for a `Player` or a `Playlist`; the example
  `Effects` plays them all in a playlist, each after a transition. Where one ends, it is done
  after the time below, which an entry's runs repeat; the others are never done, and an entry
  bounds them by its seconds.
  - `AnalogClock`: the time a sketch gives it as an hour and a minute hand on the front face, 12
    at the top, with a mark at 12, 3, 6 and 9, so that no clock chip is needed; it shows the time
    for 10 s and is then done, for the sketch to start it anew with the time of then. A time beyond
    the day shows the marks alone. The new example `AnalogClock` keeps the time by `millis()`.
    3 bytes of RAM.
  - `BitPatterns`: bands of x ^ y ^ z along the diagonal, a Sierpinski tetrahedron that rises
    through the cube, a checkerboard of squares 1, 2 and 4 voxels wide in turn, and planes across
    the diagonal toward a corner; 3.2 s each, done after 12.8 s.
  - `BouncingBall`: a ball that falls and bounces, each time lower, until it rests; done after 2 s.
  - `BouncingBox`: a small box that bounces off the faces of the cube; done after 5 s.
  - `BouncingPlane`: a plane that bounces through the cube along each axis; done after a round.
  - `Bubbles`: four bubbles of 2 x 2 x 2 voxels that come up through the bottom at places of
    chance, rise a layer each 100 ms and wobble a voxel aside at one step in three. 9 bytes of RAM.
  - `CosineSurface`: a surface that undulates as cos(x) + cos(y).
  - `DiagonalPlane`: a plane across the diagonal from corner to corner and back; done after 2.1 s.
  - `Dice`: a die of the cube's twelve edges and the pips of each face, 2 x 2 voxels each, that
    turns a quarter about x or y 8 to 12 times, each pause longer than the one before, then rests
    3 s with its number on top; done after 5.25 to 7.55 s. 68 bytes of RAM.
  - `DigitalRain`: the drops of the rain with a tail, as in "The Matrix"; with levels, each tail of
    four voxels fades below its head.
  - `Equalizer`: sixteen bars that jump and spring back as those of a spectrum.
  - `FallingBlocks`: a game of falling blocks that plays itself; a full layer flashes and
    disappears.
  - `Fire`: embers on the bottom layer, each lit anew by chance each 80 ms, and six sparks that
    rise a layer a step, most of which go out in the lower half; with levels, each ember glows at
    a level of chance and a spark dims a level for each layer it rises. 50 bytes of RAM.
  - `Fountain`: eight drops shot up from the middle of the bottom on parabolas, each to layer 4 to
    7 and landing 1.2 to 3.4 voxels from the middle, and shot up anew once it lands. 32 bytes of
    RAM.
  - `GrowingBox`: a box that grows from a corner and shrinks into another; done after 1.5 s.
  - `Heartbeat`: a sphere that pulses in a double beat; done after a beat of 0.8 s.
  - `Helix`: a turning double helix.
  - `Hourglass`: sand that trickles from the top half through the middle into the bottom half,
    then the glass turns over; done after 6.6 s.
  - `LifeHistory`: Conway's Game of Life on 8 x 8 cells whose edges wrap around, a generation each
    150 ms in the bottom layer and the seven before it above it; it starts anew from cells of
    chance where life dies out or stands still. 65 bytes of RAM.
  - `Lightning`: a zigzag bolt that flashes and goes out, new at each run; done after 0.5 s.
  - `NestedCubes`: four cubes one in another that light up from the inside out; done after
    0.56 s.
  - `PendulumWave`: eight pendulums that fall in and out of step; done after a round of 10.2 s.
  - `Pong`: a ball between two paddles of 3 x 3 voxels on the left and the right face that play by
    themselves and now and then miss; the face of a miss flashes twice. Done after the third miss,
    mostly after 8 to 53 s, by chance; a game may last longer, so an entry should bound it by its
    seconds. 14 bytes of RAM.
  - `PulsingCube` and `PulsingSphere`: a cube and a sphere that pulse from the center; done after
    a round.
  - `Rain`: twelve drops that fall through the cube in columns of chance.
  - `RandomFill`: lights the cube voxel by voxel in an order of chance and darkens it in another;
    done once dark again after 3.8 s.
  - `SettlingSnow`: sixteen flakes that fall a layer each 80 ms, drifted by a wind that turns now
    and then, and pile up on the bottom or on the snow below them; once the cube is full, the snow
    sinks away, and it is done once dark, after 22 to 30 s by chance. 67 bytes of RAM.
  - `SlidingCubes`: 24 cubes of 2 x 2 x 2 voxels on a grid of 4 x 4 x 4 cells, of which one at a
    time slides a voxel each 40 ms until a wall or another cube is in its way; done after 200
    slides, some 25 to 33 s. 14 bytes of RAM.
  - `SoundWave`: a wall of 1 to 8 layers that spreads as a quarter circle from an upright edge of
    chance to the opposite one, a voxel wider each 60 ms. 4 bytes of RAM.
  - `SpinningPlane`: a plane that spins about the central axis.
  - `SpinningSlab`: an upright slab two voxels thick, symmetric about the central axis as the
    spinning plane cannot be, that turns once each 1.9 s. A byte of RAM.
  - `Splash`: a drop that falls down the axis and spreads a ring across the bottom; done after
    0.66 s.
  - `Swarm`: ten points that fly together as a flock of birds does, all in integers, drawn through
    the cube by a goal of chance that moves every 3.2 s; each shows a tail at its top speed.
    65 bytes of RAM.
  - `Tornado`: a funnel of four strands, from a point at the bottom to the cube's width at the
    top, that twist half a turn over the height and turn once each 0.96 s.
  - `TurningSlices`: about a voxel in four lit by chance, of which a slice of two planes turns a
    quarter, as the layers of a puzzle cube turn, in 280 ms, then rests 200 ms before the next.
    69 bytes of RAM.
  - `TurningWireframe`: the edges of a cube and then of an octahedron, each turning about two axes
    at once for 10.24 s, within the cube however it lies; done after 20.48 s.
  - `UpAndDown`: the voxels of the top layer drop one by one to the bottom and rise again; done
    after 8.65 s.
- **Chance:** a sketch seeds the effects of chance once, with `ledcube::SeedEffects()`; without it
  they draw from a seed of 1. The example `Effects` seeds them from the noise of a free pin.
- **Text:** `ledcube::ArrivingText`, in `ledcube/text/`: each character of a text comes in at the
  corner of the front and the left face, runs a column each step along the left side and round
  its corner into the middle of the back, flies a plane each step to the front and flashes there
  three times; then the next comes in. 18 bytes of RAM. `ledcube::TurningCharacters`: the
  characters in pairs, the first in the middle of the front face and the second in the middle of
  the back, each reading from outside; a pair holds for 8 steps, then turns a quarter along the
  belt `CirclingText` runs on, and after four quarters the next pair takes its place. 23 bytes of
  RAM. Both are done after the last character; the examples `ArrivingText` and
  `TurningCharacters` play them.
- **Favourites:** `SetFavourite()` and `IsFavourite()` of a `Playlist`, for a table of up to 32
  entries, so that a playlist plays its favourites alone, with the table in flash as it is. Every
  entry is a favourite until it is left out; in order and shuffled, the playlist skips the others.
  An entry left out while it plays plays on to its end, and the last favourite cannot be left out.
- **Transformations:** `Rotate()` and `ShiftCircle()` of `ledcube/graphics/transform.h` take a
  `Plane` as well as an axis, and turn that plane alone, so that a slice turns while the rest of
  the cube stands still.
- **Integer math:** `ledcube::ToCoordinate()` turns a value of `Sine()` or `Cosine()` into a
  coordinate of the cube, 0 to 7, rounded; `ledcube::ToCoordinateOnACircle()` places it on a
  circle of a diameter of 0 to 7 voxels about the middle.
- **Boards:** both boards are in KiCad 10 rather than Eagle, in which they were drawn and which is
  no longer supported; each board's folder in `hardware/` holds the import, with the nets of the
  Eagle files, which are removed. The files pass ERC and DRC without an error, but for the wire
  bridges of the 3x board, and a bill of materials from them names the parts. The 2x board shows
  N-channel MOSFETs with their source at GND for Q1 to Q8, the IRLML6344 as a proposal, rather
  than the BSS84 at VCC of its schematic, which light no LED, and has OE of its third 74HC595 at a
  fifth pin of SV5; it documents how the cube dims by OE, not a board to build anew, and the
  README says why and what a cube built anew takes instead.

What it costs, on the Uno:

- **Utl 0.13.3** leaves LedCube's code, flash and RAM as they were.
- **Levels per voxel** take 512 bytes of RAM for the two pictures, and some 30% of the CPU
  bit-banged and 11% through the hardware SPI; with OE, 30% at the full brightness and up to 47%
  at the dark levels, bit-banged.
- **A playlist** takes 8 bytes more RAM, 2 as its dissolve shares the order of the random fill and
  6 for the favourites, and some 30 to 100 bytes more flash; a sketch that calls `SetFavourite()`
  some 330 more.
- **Effects of chance** take 4 bytes of RAM for their generator in a sketch that plays one.
- **Rotate():** a quarter turn of the whole frame no longer copies it, 64 bytes less of the stack,
  and takes 5.9 ms rather than 8.8 ms at 16 MHz.
- The README's table gives each example's flash and RAM.

## v0.2.0

The first release. Against the library as it stood before, three changes ask a sketch to change,
and three are new: the hardware SPI, a brightness of 16 levels, and transitions in a playlist. A
sketch installs Utl at 0.5.0, as the README shows.

What a sketch changes:

- **Errors through Utl:** a call that can fail returns a `utl::Status`, and one that reads a value
  a `utl::Result`. `ledcube::Error` is now the group `ledcube` of Utl's errors, with the codes
  `kOutOfRange` and `kWrongState`, which compare with a Status as they are,
  `drawn == ledcube::Error::kWrongState`; there is no `kNone` any more, ask `IsOk()` instead.
- **Getters:** `GetVoxel()`, `GetVoxelsX()`, `GetVoxelsY()` and `GetVoxelsZ()` of a frame return a
  `utl::Result` of the voxel or the voxels and take no pointer any more:
  `frame.GetVoxel(3, 4, 7).ValueOr(false)`. `ReadGlyph()` keeps its pointer, as a glyph in a
  Result costs more flash.
- **Dropping a Status:** as in Utl, the Status of a call that draws on a frame may be dropped
  without `ledcube::Discard()`: setting voxels and planes, the shapes and the transformations.
  Starting and stopping the cube, `Draw()`, `SetNextFrameReady()`, `ReadGlyph()` and what a player
  or a playlist returns still warn when dropped.
- **Entries of a playlist** name at least their animation and their seconds: `{0}` no longer
  compiles and is written `{0, 0}`. An entry takes 6 bytes of flash rather than 4.
- **Wiring of the examples:** SER at D11 (MOSI), SRCLK at D13 (SCK) and RCLK at D10 (SS), where
  they took D13, D11 and D12, so that the same wiring serves the hardware SPI. A cube wired the old
  way takes the old pins in the three constants at the top of an example; the library takes any
  pins, as before.

What is new:

- **Hardware SPI:** `LEDCUBE_USE_SPI` at `1`, in `src/ledcube/config.h` or as
  `-DLEDCUBE_USE_SPI=1`, shifts the chain out through the AVR's SPI at 8 MHz, so that `Update()`
  takes a third to a half of its time. SER at MOSI and SRCLK at SCK, D11 and D13 on the Uno, and
  RCLK at any other pin but MISO, which LedCube checks when compiling; D10 is best, as SS must stay
  an output. The cube takes the bus for itself. The default stays bit-banging on any pins.
- **Brightness:** `LedCube<11, 13, 10, Atmega328pTimer1>` takes `SetBrightness(level)`, 0 to
  `kMaxBrightness`, 15, by the lightness of CIE 1931, so that each step looks as large as the one
  before. Below the full the sketch calls `Light()` from `ISR(TIMER1_COMPB_vect)`, and
  `SetBrightness()` after `Atmega328pTimer1::Begin()`. The board ties OE to ground, so a layer is
  lit at least as long as 72 zeros take to shift: some 38 µs bit-banged, where levels 1 to 3 light
  alike, some 19 µs with the SPI, estimated, where levels 1 and 2 do. The example `Brightness`
  fades the cube up and down. A sketch that does not dim takes no RAM for it.
- **Transitions:** an entry of a playlist may name how the playlist passes into it, and in how
  many tenths of a second: a dissolve, voxel by voxel in an order of chance, or a wipe, plane by
  plane down, up, or along x or y, `{0, 30, 0, ledcube::Transition::kDissolve, 10}`. The picture
  before turns into the first picture of the entry's animation, which starts to move once the
  transition is over; its seconds count from there. `playlist.UseTransitions()` turns them on;
  without it every entry cuts.
- **Player:** `Draw(frame)` draws the animation it plays on a frame of the sketch's, with no step.

What it costs, on the Uno:

- **Without the new features**, the examples take about as much flash and RAM as before: a few
  bytes more for the errors of Utl and the brightness, a few less with the SPI.
- **A playlist** takes some 460 to 490 bytes more flash and 13 bytes more RAM, with or without
  transitions; `UseTransitions()` some 700 to 800 bytes more.
- The README's table gives each example's flash and RAM, with and without the SPI.

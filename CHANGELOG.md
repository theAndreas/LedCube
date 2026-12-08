# Changes

What changed in each version of LedCube, and what a user of the library has to do to take it.
What the next version brings is in `changelog.d/`, an entry for each change, until its release
gathers them here: `make changelog`, with `VERSION=` for the first one.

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

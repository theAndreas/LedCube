# Roadmap

Where LedCube is going: what is done, what comes next, and the ideas not yet decided. Every
open item has an id, so that a commit, a pull request or a discussion can name it. The
milestones are listed in the order in which they will be tackled; what is only "nice to have"
is under the ideas. A finished item stays in its milestone's list, with the commit or PR that
finished it.

Sources refer to the repo [AndreasBur/MaxMatrix](https://github.com/AndreasBur/MaxMatrix),
folder `LED/LED Cube/`, unless stated otherwise; what each is worth is under
[Reference projects](#reference-projects). Which other projects and techniques exist, and which
of them went into the roadmap, is in [docs/Research.md](docs/Research.md).

## Milestones

### M1 – On the template (in progress)

LedCube on [embedded-cpp-template](https://github.com/theAndreas/embedded-cpp-template), the way
Utl got there (its M2): first the files, then what the new checks find. Until M1 is done,
`make check` fails.

| Id | Item | Status |
|---|---|---|
| T-1 | Arduino library layout: `src/LedCube.h` as the header a sketch includes, the modules in `src/ledcube/`, the sketch as `examples/Demo`, the Eagle files in `hardware/`. Atmel Studio project, copied Arduino core and build artifacts (`.o`, `.a`, `.eep`, `.exe`) removed | done |
| T-2 | `copier copy --overwrite`, template v0.5.0, `skeleton=false`; `test/mock` taken over from the skeleton; `tools/project.sh`: `DATABASE_EXAMPLE=Demo`, simavr off until T-8 | done |
| T-3 | The repo and the folder were named `LED-Cube`, but cpplint takes the header guards from the folder name, and the template requires the project name `LedCube`. The repo is now `theAndreas/LedCube`; what remains is a clone in a folder still named `LED-Cube`, as this dev container's workspace, in which `make lint` reported every header guard. The folder is renamed to `LedCube`; `make lint` passes without a change to the code | done |
| T-4 | The dev container does not build behind the company proxy: the arduino-cli download aborts with curl 60 (TLS). A site variant under `.devcontainer/vector/` on the internal base image, as `.devcontainer/README.md` describes it. It exists and builds; it stays local and untracked, as it names the internal image | done |
| T-5 | `make fmt` once over `src/` and `examples/`: Google style, `const` on the right, Doxygen blocks instead of the header and separator comments. Plus copyright and SPDX (GPL-3.0-or-later) instead of "All rights reserved"; `digitalWriteFast.h` and the font tables only formatted, without a header of their own | done |
| T-6 | CodingStyle.md: the classes into the namespace `ledcube` (F-9); `typedef enum` with the prefix `LEDCUBE_` to `enum class`; `byte`/`boolean` to `uint8_t`/`bool`; replace `StandardTypes.h` (`stdReturnType`, `E_OK`); macros like `B(...)` and `LEDCUBE_*` constants to `constexpr`. Plus `ledcube::Error` (`kNone`, `kOutOfRange`, `kWrongState`) with `LEDCUBE_NODISCARD`, and Google names: `Begin()`, `Update()`, `SetVoxel()`, … | done |
| T-7 | Host build: `digitalWriteFast.h` accesses AVR registers directly and does not compile against `test/mock`. The pins behind a small interface, so that `LedCube` can be tested on the host; a first GoogleTest in `test/` (without a test, CMake aborts). The pins as template parameters, `LedCube<13, 11, 12>`; on the AVR still `digitalWriteFast`, on the host the core that the mock records | done |
| T-8 | Write `examples/SelfCheck` for simavr, then set `SIMAVR_MCU` and `SELF_CHECK_EXAMPLE` in `tools/project.sh` again. It checks what the host cannot: the fonts read from flash, the port registers of the ATmega328P, and a frame and a circle as avr-gcc computes them in an int of 16 bits; read from RAM instead, the font fails it | done |
| T-9 | What the new warnings (`-Wconversion`, `-Wsign-conversion`, `-Wshadow`), clang-tidy and cppcheck find: fix each, or NOLINT with a reason. `make tidy` and cppcheck pass; of `make lint` only the header guards of T-3 are left. No NOLINT: the analyzer's `EnumCastOutOfRange`, which reported the casts T-15 asks of a test, is off in `test/.clang-tidy`, as template v0.18.4 has it | done |
| T-10 | `make docs`: everything a sketch can use is documented. Each block says which frame a function reads or writes, the shown or the next, and which bit is which voxel; `Stop()` notes that the layer shown last stays lit (D-5) | done |
| T-11 | README: hardware (board variants 2x/3x 2891), pinout, build instructions, pictures, flash/RAM table (`make sizes`). Written: installing with Utl, a first sketch, the two frames, transformations, fonts, the order in which `Update()` fills the chain, the table that `make sizes` checks, and the boards: what each drives, their order in the chain, the connector SV5 and the wire from QH' that chains them. Left: pictures and how to build the cube | open |
| T-12 | For a template, `make coverage` counts only the functions a test instantiates: `Transformation` and every untested function of `LedCube` are missing from the report instead of showing up as a gap. An explicit instantiation in the test, such as `template class LedCube<13, 11, 12>;`, so that every line counts. After that, `LedCube.h` counts 176 lines instead of 81 (43% reached), `Transformation.h` 114 (0%) | done |
| T-13 | `copier update` from template v0.5.0 to v0.18.1, with what its update notes ask of the project's own files: the standards of the compile-fail tests in `CMakeLists.txt`, the mock's `NOLINT`s, and `COVERAGE_MINIMUM` in `tools/project.sh` at what the tests reach (Testing.md TS-4), raised as M2 to M4 add tests. Its new clang-tidy checks add to T-9 | done |
| T-14 | `font/Sprite.h` and `font/8x8_horizontal_LSB_1.h` do not compile on their own: they use `PROGMEM` without including what defines it, so `make headers` and cppcheck fail on them, and `make tidy` reads them, since v0.10.1, with an error. Each includes what it uses and has a guard; both tables are `uint8_t`, as their values above 0x7F narrow in a `char`; `Sprite.h`, which never compiled, has the commas between its rows and its values in hex, as the core's `B00000000` macros are not there on the host | done |
| T-15 | `digitalWriteFast.h` does not compile on the host (`#error Non-AVR device`), so `make headers` and cppcheck fail on it. Only the AVR includes it since T-7, and an Arduino library has no folder the host leaves out: its content stands under `#if defined(__AVR__)`, so that it is empty on any other target | done |
| T-16 | `digitalWriteFast.h` replaced: of its 500 lines of macros for the pins of many boards, `OutputPin` needed two, for the Uno. Now a class of its own writes the port registers of an ATmega328P through `Bit` (H-9), tested on the host against a mock of `avr/io.h`; on any other board `OutputPin` calls the core. The Demo compiles to the same `sbi`/`cbi` as before, 4020 B of flash, and T-9 loses the findings in the macros and the `NOLINT`s in `OutputPin`. Another board, as the Mega for D-2, gets its class and a target in `tools/project.sh` when it is needed | done |
| T-17 | Utl instead of the ETL: of the ETL the library used `array` alone, which Utl has as well, and Utl brings what the ETL lacks for avr-gcc in C++11, as a `reference_wrapper` made when compiling (FN-15, M-5). One dependency instead of two: `depends=Utl (=0.1.0)`; `prepare()` installs it from its repository at its tag until the Library Manager lists it, which arduino-lint warns of (LP048), and the tests fetch the same tag | done |

### M2 – Bugs in the existing code

Each one first as a failing test (needs T-7).

| Id | Item | Status |
|---|---|---|
| B-1 | `start()`: `State == READY \|\| LEDCUBE_STATE_STOPPED` is always true; what is meant is `\|\| State == LEDCUBE_STATE_STOPPED` | done |
| B-2 | Reading and writing on different buffers: the getters read the shown frame, the setters wrote the next, and after a swap the next held the frame before last, so that drawing on the frame before lost what was drawn into the last. Decided and done: the next frame starts as a copy of the one shown, and every getter and transformation works on the next frame, so that a sketch reads what it drew and two transformations add up. `CopyCurrentFrameToNextFrame()` is gone; Transformation works in place | done |
| B-3 | `Transformation::rotate()`, `mirror()`, `rotateWithShift()` declared but not implemented: a linker error when called. Removed, with `RotationAngle`, which only `rotate()` took; G-4 and G-5 bring rotation and mirroring as features of their own | done |
| B-4 | `Begin()` cleared the cube before the pins were outputs. On the AVR, a write to an input only switches its pull-up: the clearing did not reach the shift registers, which kept what they held at power-on until the first layer. The pins now become outputs first; the mock records each write with the mode of its pin, so that a test sees a write to an input | done |
| B-5 | `Transformation::ShiftDownward()`: the bounds of its two loops were swapped, so the row y = 7 never moved, and at z = 7 it read one voxel past the row, the first of the next | done |

### M3 – Driver

| Id | Item | Source | Status |
|---|---|---|---|
| D-1 | Multiplexing by a timer ISR: `Update()` from the timer ISR instead of from `loop()`, a constant layer frequency, no flicker during long animations. At least 100 Hz per frame, that is 800 Hz per layer: Timer1 CTC, prescaler 8, `OCR1A = 2499` (Timer1 is then no longer free for `Servo`; that belongs in the docs). Buffer swap by a `volatile` flag only at the transition from layer 7 to 0, where `Update()` already copies the new frame into the next (B-2); the API reports "swap pending" instead of waiting (H-1). Measure the ISR's cost in simavr before the frequency is fixed. Done: the sketch owns the interrupt, `ISR(TIMER1_COMPA_vect) { cube.Update(); }`, and `Atmega328pTimer1::Begin()` sets Timer1 to 800 Hz, which SelfCheck counts in simavr; Update() takes 6 to 9% of the CPU there (D-7). What `Update()` shares with the sketch is volatile, the frames handed over by `next_frame_ready()` with `__atomic_signal_fence()`, as Utl's spsc_queue does; while it is true, every checked function that draws or reads returns `kWrongState`, and `ClearVoxels()`, `SetVoxels()` and the shifts return an `Error` for it | Led_Cube_MK2 (`ISR(TIMER1_OVF_vect)`), led_cube_1.2, Kevin Darrah (via Bradnam, GPL3+), [avr-libc atomic](https://avrdudes.github.io/avr-libc/avr-libc-user-manual/group__util__atomic.html) | done |
| D-2 | Hardware SPI: `SendData()` over SPI instead of bit-banging, by the switch `LEDCUBE_USE_SPI` (a variant in `tools/project.sh`). Check the pins: Uno MOSI 11 / SCK 13, Mega 51 / 52. At f_cpu/2, 1.125 µs per byte, about 10 µs for 9 bytes, an estimated 1–2% CPU instead of up to 37% with bit-banging. Poll SPIF in the ISR instead of one interrupt per byte; D10 (SS, which must be an output anyway) as the latch pin | MaxMatrix (`MAXMATRIX_USE_SPI`), [Nick Gammon: SPI](http://www.gammon.com.au/spi), itsharryle/LED_CUBE | open |
| D-3 | Avoid ghosting: layer and column bytes latch on the same edge, and the layer transistor switches off with a delay. With OE (D-6): blank, shift, latch, enable. Without OE: a double latch, first layer byte 0, then the data (+10 µs per ISR). The shift time is dead time enough, no `nop`s | led_cube_1.2 (`nop`s), xythobuz, Kevin Darrah, [chris-labs](https://hackaday.io/project/2167/log/13782) | open |
| D-4 | Frame timing: replace `SetNextFrameTimeElapsed()` by an internal frame timer (ms/frame); an animation only sets the frame duration, with speed and pause kept separate. Done in refreshes rather than milliseconds, as decided: `SetFrameDuration()` takes the refreshes a frame is shown at least, each the 8 calls of `Update()` of a frame, 10 ms from Timer1 (D-1), up to 255; `Update()` counts them, held at 255, and shows a frame marked ready once the shown one has had them. No clock, and a byte the interrupt reads at once. `SetNextFrameTimeElapsed()` is gone. Speed and pause of an animation belong to A-1 | RGBCubeMK4, Led_Cube_MK2 (`lat` flag), MD_Parola (`setSpeed`, `setPause`) | done |
| D-5 | Protection: `Stop()`, every error path and a hanging refresh blank the cube, otherwise a layer stays on at 100% instead of a 1/8 duty cycle. Done for `Stop()`, which clears the shift registers after it stops `Update()`; no other error path leaves the cube lit. The watchdog and the budget of lit LEDs change what a sketch sees, a reset or a dimmer layer, so they are ideas of their own, I-15 and I-16 | [TI SN74HC595](https://www.ti.com/document-viewer/SN74HC595/datasheet/GUID-0D3ADCDD-E940-48DD-AE9D-3DAC1D42CB5E), FastLED `power_mgt` | done |
| D-6 | A hardware question before D-3 and I-2: does the board break out OE (and Q7S of the last 595)? Answered from the schematics of both boards: OE of every 74HC595 is tied to ground and SRCLR to VCC, and QH' of the last is open on the board, a wire to the next board makes the chain. So no OE without a new board: D-3 takes the double latch, I-2 software BAM, and a check of the chain through Q7S needs a wire of its own. The schematic's BSS84 would switch a layer on at LOW; the cube as built and tested lights a layer at HIGH, as the code drives it, so the board differs from its schematic there | Kevin Darrah, [Research](docs/Research.md), hardware/ | done |
| D-7 | Shift faster, before D-1: measured in simavr, an `Update()` took 2770 to 3250 cycles, 14 to 16% of the CPU at 800 Hz per layer, as `SendData()` read each bit by its number, which the AVR shifts a mask for in a loop. It now reads the top bit and moves the byte up, and `ShowLayer()` takes the frame once: 1250 to 1720 cycles, 6 to 9%. SelfCheck holds `Update()` to 2000 cycles, a tenth of the 20000 between two interrupts at 800 Hz, with a full frame swapped in and copied. D-3's double latch shifts the chain twice and takes about as much again; D-2 brings it lower | own measurement | done |

### M4 – Graphics and transformations

| Id | Item | Source | Status |
|---|---|---|---|
| G-1 | Primitives: 3D Bresenham line (at most 8 steps), circle, rectangle, box (filled/edges) as `Box(start, end, style)`, sphere. Row by row as a bit mask, since an X row is one byte: cuboid `(0xFF << x0) & (0xFF >> (7 − x1))`, sphere one x interval per (y, z), 64 byte operations instead of 512 voxel tests | ledcube8x8x8 (`line`, `cirp`, MIT), cube.cpp (`sphere`), Freetronics Cube4 (box styles), MD_Cubo | open |
| G-2 | Planes: `SetPlane(axis, index)`, `ClearPlane()`. Done: both light or darken the plane across an axis at an index of the next frame, across Y and Z whole bytes, across X a bit of each; an index beyond the cube or an axis no enumerator names is `kOutOfRange`, and while a frame waits to be shown `kWrongState`. Whether an enumerator names an axis is one function now, which Transformation takes as well | LEDcubeSoftware, Led_Cube_MK2 (`bouncePlane`), MD_Cubo (`fillPlane`, `copyPlane`) | done |
| G-3 | Integer math without `float`: 8-bit angles (256 steps per revolution) with a sine LUT in PROGMEM, 256 B as `int8_t` Q1.7 or 65 B as a quarter wave, `cos(a) = sin(a + 64)`. Instead of a square-root LUT, the squared distance to the center in half voxels (3 to 147, fits into `uint8_t`): sphere `d2 <= r²`. Check ETL and Utl first (M-3) | own optimization for the cube.cpp effects, FastLED lib8tion (convention; check the license) | open |
| G-4 | Rotation by 90/180/270°: `Rotate(axis, degrees)` (B-3). About x a byte permutation `frame[y][z] → frame[z][7−y]`, about y or z an 8x8 bit transposition. Done as `Rotate(axis, direction)`, a quarter turn each call, as decided, in the direction `ShiftCircle()` turns: each voxel moves by an edge of its circle. One loop over the plane's coordinates for every axis, through a copy of the frame of 64 bytes, rather than the transposition. Measured in simavr at 16 MHz: a quarter turn takes about 10 ms, a mirror 8 ms, a turn of a circle by `ShiftCircle()` 8 ms, enough for an animation of frames of 100 ms or more; `ToCube()` no longer divides, which took a mirror 21 ms and a circle 13 ms. Faster, by rows instead of voxels, as the transposition would be, once an effect needs it | Hacker's Delight (transposition) | done |
| G-5 | Mirroring: `Mirror(axis)` (B-3). In x reverse the bits of each byte, in y or z swap bytes. Done as `Mirror(axis)`, in place: each voxel of the near half changes places with its mirror image, the same loop for every axis | – | done |
| G-6 | `ShiftCircle()` about every axis: it turned the circles about Z alone, and for X and Y did nothing and returned `kNone`. One loop walks a circle of a plane, which follows the axis in the order x, y, z; an axis or a direction no enum value names is `kOutOfRange` | – | done |
| G-7 | One shift along x: `ShiftForward()` and `ShiftForwardFast()`, as `ShiftBackward()` and its twin, gave the same frame, the one by columns bit by bit, the other by shifting each row, a byte. The rows' way is left, under the plain names; the `Fast` ones are gone (a break for a sketch that calls them) | – | done |

### M5 – Animation framework

| Id | Item | Source | Status |
|---|---|---|---|
| A-1 | A base `Animation` with `Begin()`, `Update()` → done, optional fade-in/-out; non-blocking. Time (tick) separate from drawing (paint), so that effects can be tested on the host with a fake clock; the states `stopped`, `running`, `stopping` for a clean finish | RGBCubeMK4 (`Animation::animate`), [led-cube-engine](https://github.com/LimpSquid/led-cube-engine) (GPL-3.0, architecture only), MD_Parola (`displayAnimate()`) | open |
| A-2 | Sequencer/playlist: animations one after another, a duration or a number of repetitions per animation, a random mode. Effects as a PROGMEM table `{Name, Init, Tick}`, the playlist as `{Effect, Duration, Parameters}`, the state of the active effect only, in a shared slot. Transitions by a 9-bit LFSR dissolve (every voxel exactly once, 2 B of state) and mask blending `(a & m) \| (b & ~m)` | RGBCubeMK4, Led_Cube_MK2 (`switch(a)`), led-cube-engine (registry, playlists) | open |

### M6 – Effects

| Id | Effect | Short description | Source | Status |
|---|---|---|---|---|
| E-1 | 3D sine wave | `z = sin(phase + √(x²+y²))`, a wave from the center; the first effect on A-1 | cube.cpp `sine`, RGBCubeMK4 `SineWave` | open |
| E-2 | Cosine surface | `cos(x) + cos(y)`, an undulating surface | cube.cpp `wave` | open |
| E-3 | Rain | random drops fall down | cube.cpp `rain`, RGBCubeMK4 `Raindrops`, LEDcubeSoftware `rainfall` | open |
| E-4 | Growing/bouncing box | a box grows from a corner, bounces around | LEDcubeSoftware `growingBox`, `bouncingBox`, `outline_shrink` | open |
| E-5 | Bouncing plane | a plane moves back and forth along X/Y/Z | Led_Cube_MK2 `bouncePlane` | open |
| E-6 | Pulsing cube | a cube grows and shrinks from the center | Led_Cube_MK2 `cubePulse` | open |
| E-7 | Helix/spiral | a rotating double helix | Led_Cube_MK2 `helix`, cube.cpp `spiral`, RGBCubeMK4 `Spiral` | open |
| E-8 | Random fill/clear | voxels randomly on/off until full/empty | LEDcubeSoftware `randomFill`, cube.cpp `random_expand` | open |

### M7 – Text

| Id | Item | Source | Status |
|---|---|---|---|
| X-1 | Text task, non-blocking: `setText()` and a task that brings in the text character by character | MaxMatrix `setTextWithShift`, `stringShiftTask` | open |
| X-2 | Proportional font: `SpriteTable` (width and columns, PROGMEM, umlauts) | MaxMatrix | open |
| X-3 | Text flies to the front: a character appears at the back and is pushed to the front | LEDcubeSoftware `textToFront`, led_cube_1.2 `cube_string_to_front` | open |
| X-4 | A belt around the cube: text runs across all four side faces (`shiftCircle`) | LEDcubeSoftware `textBelt`, led_cube_1.2 `cube_string_belt` | open |

## Ideas, not yet decided

| Id | Idea | Source |
|---|---|---|
| I-1 | Mounting orientation: a mapping of logical to physical coordinates when the cube is built in rotated or mirrored. 48 variants (6 axis permutations times 8 mirrorings) as a template parameter like the pins, without runtime cost, with named aliases for common builds | MaxMatrix (`setModuleOrientation`), MD_MAX72XX (hardware flags, `FC16_HW`), AlexGyver/LEDcube (`INVERT_X`, `INVERT_Y`) |
| I-2 | Brightness: first globally through PWM on the 595s' OE (0% CPU, needs OE on a PWM pin, D-6), then software BAM with a variable interval. 4 bits (16 levels) cost 512 B of RAM double-buffered and an estimated 5.6% CPU; 6 bits are the ISR's limit. Check the bit weights in a host test (Darrah's V7 weights them wrongly) | RGBCubeMK4 (BAM), LED_Cube_MAX6966, Kevin Darrah (via Bradnam, GPL3+), [batsocks: BCM](http://www.batsocks.co.uk/readme/art_bcm_1.htm) |
| I-3 | Rotation in 15° steps, for a smooth rotation about Z. For geometry, rotate the model (corners with the sine of G-3, redraw the edges); for voxel content, Paeth's three-shear method, bijective without holes, with the offsets for 24 angles in about 576 B of PROGMEM instead of a 1.5 KiB lookup | led_cube_1.2 (`rotate_15..75_deg`), [Paeth: Rotation by Shearing](https://ocf.berkeley.edu/~fricke/projects/israel/paeth/rotation_by_shearing.html) |
| I-4 | Input abstraction: six directions and two buttons, from debounced buttons, a joystick with a dead zone, or serial/Bluetooth (TPM2 commands, I-7). With it, switch to the next animation and control games (I-5) | Led_Cube_MK2 (`sw`), Adafruit 3D Snake, Cornell ECE4760 |
| I-5 | More effects: a sideways sine wave (`side_sine`), plate modes (`plate_mode`), Snake (also as a game), fireworks/explosion, atom, Space Invaders/walking cube, stars/twinkle. 3D Game of Life with Bays' rules 4555 (survive at 4–5, born at 5) or 5766 (check the range against the paper), the next generation in the second buffer, a restart on standstill. New from the demoscene: metaballs, plasma, water surface (256 B), Lissajous and torus-knot trails, 3D pipes, maze, Langton's ant, warp starfield. Games: 3D Tetris (an estimated 2–4 KB of flash), tanks, tunnel | cube.cpp, RGBCubeMK4, led_cube_1.2, xythobuz, [Bays](https://www.complex-systems.com/?p=1882), AlexGyver/LEDcube (MIT), itsharryle/LED_CUBE (MIT) |
| I-6 | A clock with a DS1307 RTC | Led_Cube_MK2_ClOCK |
| I-7 | Frame streaming over the UART with TPM2 instead of a protocol of our own: `0xC9`, type `0xDA` (data) or `0xC0` (command), 16-bit length, payload, `0x36`, an optional acknowledgement `0xAC`. A payload of 64 bytes (own bit format, ~167 fps at 115200) or 512 bytes (one channel per LED, turned into bits by a threshold, the buffer stays 64 B). Jinx!, Glediator and PixelController send TPM2 already; 512 LEDs are one DMX universe, Art-Net only through a PC bridge. Control commands with the same verbs as the API. Open: does the UART lose bytes at 1 MBaud next to the ISR? | cube.cpp (`sendChars`), CubeApp, xythobuz, [TPM2](https://www.ledstyles.de/index.php/Thread/18969-tpm2-Protokoll-zur-Matrix-Lichtsteuerung/), [Jinx!](https://live-leds.de/?p=20), Freetronics Cube4 (commands like the API) |
| I-8 | PC simulator: the same animation classes on the host, against the mock instead of the hardware, as the template's `HOST_CODE` (`tools/project.sh`); replaces `extras/CodeBlocksSim`. In the browser through Emscripten with an exported `step(ms)`, called from `requestAnimationFrame`: since nothing blocks (H-1), no Asyncify is needed. A 3D view from the Wokwi part or ledcube-webgl; evaluate Quadrum as an editor | own `LedCube_Cb`, xythobuz CubeControl, [fastled-wasm](https://github.com/jandelgado/fastled-wasm) (MIT), [wokwi/led-3d-cube](https://github.com/wokwi/led-3d-cube) (MIT), [ledcube-webgl](https://github.com/ultrafez/ledcube-webgl) (GPL-3.0), [Quadrum](https://github.com/geckoanton/Quadrum) (GPL-3.0) |
| I-9 | Store and play back precomputed animations: as 64-byte frames in PROGMEM, optionally as an XOR delta to the previous frame with run-length encoding of zeros (compression not measured), or as a recorded TPM2 stream (one parser with I-7). The internal EEPROM (1 KiB, ~16 frames) only for settings, an external I²C EEPROM for more | xythobuz (`mem`, `memLayer`), [DMX4ALL App-Note](https://www.dmx4all.de/download/appnotes/appnote_importieren_von_jinx_scenen_mit_dmx_configurator_english.pdf) |
| I-10 | Audio visualizer with an MSGEQ7: a spectrum or VU display. Read the MSGEQ7 as a state machine over several ticks (72 µs strobe, 36 µs settling) instead of with `delayMicroseconds` (H-1). Without an extra chip, ArduinoFHT (128 points in 1.3 ms, 256 B of RAM; license unclear, needs sampling that does not disable interrupts); arduinoFFT is too slow with floating point | xythobuz AudioFirmware, [ArduinoFHT](https://www.openmusiclabs.com/wiki/ArduinoFHT) |
| I-11 | A self-test animation for the solder joints: layers, columns and planes per axis one at a time, one LED running through all positions, and at the end voxel (0,0,0) and the +X axis, so that the orientation (I-1) is visible at once. Complements T-8, which checks the firmware | MD_MAX72XX (`control(TEST, ON)`), [Hackster 5x5x5](https://www.hackster.io/doug-domke/5x5x5-led-cube-3c2d5f) |
| I-12 | Digital 3D sand with an accelerometer: grains fall where gravity points, computed from raw acceleration values without `atan2`. The number of grains as a template parameter (64 grains an estimated 384 B of RAM). Plus shaking to switch to the next animation, a spirit level, a marble maze | [Adafruit_PixelDust](https://github.com/adafruit/Adafruit_PixelDust) (BSD, 2D), [3D Digital Sand](https://jpralves.net/post/2018/06/26/3d-digital-sand.html) |
| I-13 | Power saving: `Sleep()` blanks the cube, stops the multiplexing timer and puts the ATmega328P into power-down (~355 nA with the ADC off), waking up on a pin change. A night mode with the clock (I-6), automatic brightness with an LDR (I-2) | [Nick Gammon: Power saving](https://www.gammon.com.au/power) |
| I-14 | `Shift(axis, dir)` with wrap-around and a callback that supplies the new plane: rain, belt (X-4), starfield and Tetris fall from one function | MD_MAX72XX (shift callbacks) |
| I-15 | A watchdog for a hanging refresh: `Update()` resets the AVR's watchdog, so that a sketch that stops the interrupts or hangs in one is reset before a layer stays lit for good, and `Begin()` darkens the cube again. The sketch turns it on, as a reset is its decision (from D-5) | FastLED `power_mgt`, [Research](docs/Research.md) |
| I-16 | A budget of lit LEDs per layer, counted by popcount: a 74HC595 takes about 70 mA through VCC or GND, so at most 8.75 mA per LED with 8 lit. Open what a layer over it does: left out, dimmed, or reported (from D-5) | [TI SN74HC595](https://www.ti.com/document-viewer/SN74HC595/datasheet/GUID-0D3ADCDD-E940-48DD-AE9D-3DAC1D42CB5E), FastLED `power_mgt` |

## Decisions

- **On the template**: build with arduino-cli and CMake, checks and CI from
  embedded-cpp-template, kept up to date with `copier update`. The Atmel Studio project lives
  on only in the git history.
- **License GPL-3.0-or-later**, the template's default. It allows code from the GPL sources
  (LEDcubeSoftware, led_cube_1.2, xythobuz) to be taken over too, with attribution; code from
  ledcube8x8x8 (MIT) as well.
- **Driver**: our own `LedCube` stays; the ISR concept comes from Led_Cube_MK2.
- **Animations**: the architecture of RGBCubeMK4, the math of cube.cpp, effect ideas from
  LEDcubeSoftware and led_cube_1.2.
- **Text**: from MaxMatrix (task and proportional font).
- **PC connection**, later: ideas from xythobuz.

## Reference projects

| Project | Platform | License | What is it good for as a model? |
|---|---|---|---|
| **MaxMatrix** (`MaxMatrix/async/orientation`) | Arduino, MAX7219 | own | Coding style, non-blocking shift task (state machine), proportional font `SpriteTable`, `USE_SPI` switch. **Model for the API style and for text.** |
| **Led_Cube_MK2_all_arduino / _ClOCK** (Nick Schulze) | Arduino (ATmega328), shift registers | none (asks for attribution) | Almost identical hardware: layer byte and 8 data bytes by bit-banging, **multiplexing in a Timer1 ISR** at a constant frequency. The ClOCK variant with a DS1307 RTC. **Model for the driver/ISR.** |
| **RGBCubeMK4** (Nick Schulze) | chipKIT/PIC32, RGB, BAM | none | The best **animation architecture**: every animation a class with `animate()` → done, fade-in/-out, sequencer. Effects: SineWave, Raindrops, Snake, Spiral, Spin, Atom, Explosion, Flip, Arrows, Wisps, GameOfLife. RGB/BAM not directly transferable. **Model for `Animation`.** |
| **cube / cubeflow** (Nick Schulze) | PC (Code::Blocks), sends over serial | none | The largest set of **mathematical effects**: `sine`, `side_sine`, `wave`, `plate_mode`, `sphere`, `fireworks`, `spiral`, `spin`, `spin_image`, `grow`, `rain`, `random_swap`, `snake`, `spell`, `atom`, `fade`, `random_expand`, `arrow`, BMP→array. Float math, to be converted into LUTs for the AVR (G-3). **Model for the effect math.** |
| **CubeApp** (Nick Schulze) | Windows app, serial | none | PC control with sound. Only as an idea for PC streaming. |
| **LEDcubeSoftware_v1.0** | AVR, single-color 8x8x8 | GPL | Many classic effects (rainfall, wave3D, growingBox, bouncingBox, outline_shrink, randomFill, snake, laser, textBelt, textToFront, diagonalFill, dimmingCube), character set, transformations. Blocking. |
| **led_cube_1.2** (fornax, leyanda.de) | AVR (avr-gcc), single-color 8x8x8 | GPL | Rotation in 15° steps, translation, `cube_invaders`, `cube_walking`, `cube_belt`/`string_belt`, `cube_explosion`, `cube_sonic`, `cube_stars`. ISR multiplexing. |
| **xythobuz-LED-Cube** | ATmega32 + ATmega8, single-color 8x8x8 | GPL v3 | A complete system: **serial upload protocol**, animations in an external I²C EEPROM, **audio visualizer** (MSGEQ7), Snake game, text, self-test, the Java3D editor *CubeControl*. |
| **ledcube8x8x8-master** | STC 8051 (Chinese kit) | MIT | Drawing primitives `point`, `line`, `cirp` (circle), `print`. Code can be taken over with the license notice. |
| **LED_Cube_MAX6966** | Eagle files only | – | Alternative hardware with a MAX6966 (PWM driver) for brightness levels. Relevant only for a hardware redesign. |
| **font/** | Font headers/ASM | – | Many font sizes and orientations; `8x8_horizontal_LSB_1` is already in the project. |
| **MD_Cubo** (MajicDesigns) | Arduino, various cubes | LGPL-2.1 | The only cube library in the Arduino Library Manager (dormant since 2022): the shape of an Arduino library, Doxygen docs, plane primitives. Expensive on the 328P (virtual `setVoxel` with 32-bit color, `delay()` in `animate()`). **Competitor, and model for the form.** |
| **itsharryle/LED_CUBE**, fork **AlexGyver/LEDcube** | Arduino, 8x8x8 over SPI | MIT | **Exactly the same topology** (layer byte, then 8 row bytes over SPI), non-blocking effects with tick counters; AlexGyver adds Snake, Tanks, Tunnel and `INVERT_X/Y`. Refresh from `loop()`. **Model for effects and games, code can be taken over.** |
| **LimpSquid/led-cube-engine** | PC/embedded Linux, C++17 | GPL-3.0 | The best modern **effect architecture**: tick separate from paint, a `stopping` state, registry, playlists with parameters, a mock display. Needs heap, STL, exceptions: take over only the design. |
| **Freetronics Cube4** | Arduino Leonardo, 4x4x4 RGB | GPLv3 (file headers) | Every API call has a serial text command as its twin, box styles, a hidden staging plane, `suspend()`/`resume()`. **Model for commands (I-7).** |
| **Kevin Darrah 8x8x8** (via John Bradnam's Hackster copy) | Arduino, 595, BAM | GPL3+ (copy; original not checked) | The best-known model for **BAM in a Timer1 ISR** and for blanking before the latch. Its style is no model; V7 has a weighting error and a latch bug (`PORTD &= 0<<latch_pin`). |
| **CHR, Instructables 8x8x8** | AVR | reportedly CC BY-NC-SA | The most-copied vocabulary of drawing functions and about 30 effects. **Only as a source of ideas**, the license is not compatible. |
| **MD_MAX72XX / MD_Parola** (MajicDesigns) | Arduino, MAX7219 | LGPL-2.1 | API ideas: hardware variants as flags with aliases (I-1), shift with callbacks (I-14), batched updates, "call often, `true` when done" with speed and pause (A-1, D-4). |

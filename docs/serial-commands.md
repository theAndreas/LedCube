# The messages of the firmware

The firmware of `extras/firmware/` reads messages from the serial port, at 115200 baud, one a
line, and answers each with a line. A line ends with LF or CR LF and holds at most 50 characters.
It names the message by its number, then its options, each a `-`, a letter and its value:

```text
2 -B100
```

The answer repeats the number and then gives each value the message is about, as it is after the
message: `2 B=100`. A message without an option changes nothing and so asks for the values: `2`
answers `2 B=100` as well. The options of a line are carried out in the order they stand in.

Send a message only once the one before is answered, as the control program does. The board keeps
63 bytes that it has not read yet, which 5.5 ms fill, and an effect may take longer to draw: some
25 ms for the effects 65 and 78. What comes in beyond them is lost, and of two messages cut so one may be left
that is read as another.

## Errors

An option that cannot be carried out is answered by `Error=<code>:<option>` before the values,
and changes nothing; the options after it are still carried out: `3 -E99 -S40` answers
`3 Error=4:E E=0 S=40`, the speed set for effect 0, the one chosen before. A line that names no
message is answered by `Error=<code>` alone.

| Code | Meaning |
|---|---|
| 1 | The line is longer than 50 characters. |
| 2 | The line names no message, by a number from 1 to 8. |
| 3 | The message has no option of this letter. |
| 4 | The value lies beyond the range of the option. |
| 5 | The option of a number has no digit. |

## 1: Action

| Option | Values |
|---|---|
| `-A` | 1 start: the cube lights again and goes on with what it showed. 2 stop: the cube goes dark, and what it shows stands still. 3 next: the playlist plays its next entry, and is shown again where an effect, a text or the voxels were. 4 clear: every voxel goes dark, and the cube shows the voxels. 5 save: the settings are written at once, as before the cube is unplugged, rather than bit by bit within some seconds; it answers once they are written, about 1 s later on the Mega, and the cube shows the same picture meanwhile. On the Black Pill it takes a moment, but 1 to 2 s with the cube dark once in some 400 changes, as [below](#what-the-firmware-keeps). |

Answers `R`, 1 while the cube runs, 0 once stopped: `1 -A2` answers `1 R=0`.

## 2: Brightness

| Option | Values |
|---|---|
| `-B` | 0, dark, to 255, the full brightness, at which the firmware starts. The Black Pill shows it in 16 levels: 0 alone is dark, and each of the 15 others takes 17 values. |

Answers `B`.

## 3: Effect

| Option | Values |
|---|---|
| `-E` | 0 to 167: the effect plays alone, anew at each end, and is the one `-S` and the answer are about. Effect 0 until one is chosen. The numbers are the order of `examples/Effects`. |
| `-S` | 0 to 65535: the milliseconds of a step of the effect, in the playlist as alone, from its next start; at once where it plays alone. 0 steps it as often as it is drawn. |

Answers `E` and `S`: `3 -E5 -S40` answers `3 E=5 S=40`.

## 4: Playlist

| Option | Values |
|---|---|
| `-A` | 1: the cube shows the playlist; 0: it shows the effect of message 3 alone instead. |
| `-M` | 0: the playlist plays its entries in order; 1: in an order of chance, each once a round. |

Answers `A` and `M`. The firmware starts with the playlist, in order.

## 5: Text

| Option | Values |
|---|---|
| `-K` | 0 scrolling, 1 flying, 2 circling, 3 turning, 4 arriving: the text plays alone in this kind, anew at each end, and the kind is the one `-S` and the answer are about. Scrolling until one is chosen. |
| `-S` | 0 to 65535: the milliseconds of a step of the kind, as `-S` of message 3. |
| `-T` | The text, up to the next `-` or the end of the line, without the spaces before them; so it holds no `-`. A text that plays runs on with the text it began with, and shows the new one from its next start; one alone starts anew at once. |

Answers `K`, `S` and `T`: `5 -K2 -THello` answers `5 K=2 S=80 T=Hello`. The texts of the playlist
run the same text, `LedCube` until one is sent.

## 6: Voxel

| Option | Values |
|---|---|
| `-X`, `-Y`, `-Z` | 0 to 7: the voxel `-L` and the answer are about. The voxel at 0, 0, 0 until one is chosen. |
| `-L` | 1 lights the voxel, 0 darkens it; the cube then shows the voxels, until `-E` of message 3, `-K` of message 5, `-A` of message 4, or the action next shows something else. |

Answers `X`, `Y`, `Z` and `L`, whether the voxel is lit: `6 -X1 -Y2 -Z3 -L1` answers
`6 X=1 Y=2 Z=3 L=1`. The voxels stay as they are while something else is shown.

## 7: Time

| Option | Values |
|---|---|
| `-H` | 0 to 23: the hour of the time of day. |
| `-M` | 0 to 59: the minute. |

Answers `H` and `M`, the time of day, which the firmware keeps on from `millis()` and the
clocks of the playlist show. It starts at midnight.

## 8: Status

No option. Answers `V`, the version of the firmware, `U`, the seconds since the start, and `F`,
the bytes of RAM free between the variables and the stack: `8 V=0.3.0 U=3600 F=7200`.

## What the firmware keeps

The firmware keeps across a reset, in the EEPROM of the Mega or the flash of the Black Pill, the
brightness, whether it shows the playlist or the effect of message 3 alone, which effect that is,
whether the playlist is shuffled, the speed of each effect and each kind of text, and the text. It
begins to write them within 2 s after a message changed them, so that a burst of messages is one
write, and goes on bit by bit while the cube plays. A new board, or one that holds what another
sketch or version wrote, starts as the sections above give it.

- **The Mega** writes only the bytes that differ, as each write wears the EEPROM. That takes a
  moment, and some seconds for all of them, as on a new board while an effect draws for long. Where
  it loses its power meanwhile, it starts as a new board does; so send the action save before the
  cube is unplugged.
- **The Black Pill** writes all of them, behind those of before. Where it loses its power meanwhile,
  it starts on those of before. Once in some 400 changes it erases old ones first: the cube is dark
  for 1 to 2 s then, the time of day falls behind by as much, and a message sent meanwhile is
  answered after that. A program that waits no longer than 2 s for an answer, as the control program
  does, may take the answer for missing where the erase takes that long.

It does not keep the time of day, which it would write each minute; whether it runs, as a cube
that comes back dark would look broken; what message 5 or 6 shows, which comes back as the effect
alone; nor the voxels.

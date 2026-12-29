# The control program

A program for the PC, in a window of wxWidgets, that controls the firmware of
[extras/firmware](../firmware) by the messages of
[docs/serial-commands.md](../../docs/serial-commands.md): the firmware on a simulated board, which
it runs itself, or that on a real cube, through a serial port.

```bash
make control
```

It needs wxWidgets 3.2, which the dev container installs from
[.devcontainer/apt-packages.txt](../../.devcontainer/apt-packages.txt); on another host
`sudo apt install libwxgtk3.2-dev`. Without it the tests' build leaves the program out.

## The window

On the left the cube, its 512 LEDs as the last look saw them, at the brightness of message 2;
dragging turns it, as the simulator in the browser does. Its sides are those the library names:
the front at x = 0, the left at y = 0, the top layer at z = 7.

On the right, above, the panel: a group for each message, with a control for each of its options,
so that everything the firmware takes is set without typing. The actions are buttons, what is one
of several, as the effects, a list of names, the brightness a slider; a number is typed or stepped,
and the text is sent by Enter. **Now** sets the time of day to the PC's. Each control sends its
message at once, which the console below prints as if it were typed. The panel shows what the
firmware answers, asked anew after each message and each second, so it follows a line typed in the
console as well; only what somebody is setting is left as it is, a slider or a number with the
focus, and a text until it is sent, or given up by Escape.

**Set** beside a list sends the name it shows, as that may not be what the cube does: after the
start the playlist plays, and **Set** beside the effect plays the one shown alone. A text goes
without each `-`, which would begin another option of the message, and cut to the 46 bytes the line
has for it; the field then shows what the firmware took.

Below it the console. A line typed and sent with Enter or **Send** goes to the board as
through its serial port; below it stands the answer as it came, and below that the answer read
back into names:

```text
> 3 -E99 -S40
3 Error=4:E E=0 S=40
   Effect
      Error = Out of range (4)
      Option = E
      Effect = Sine wave (0)
      Milliseconds per step = 40
```

The raw answer stays, as it is what went over the line. **Create** opens a dialog that puts a
message together: the message chosen by its name, a box for each option it is sent with, and the
values that are one of several, as the effects, the kinds of text and the actions, chosen by name.
**Insert** writes the line into the console's input, where it can still be changed before it is
sent.

## A real cube

**Board**, above the panel, chooses what the messages go to: the simulated board, with which the
program starts, or a serial port. The list shows the ports at USB, `/dev/ttyACM0` or
`/dev/ttyUSB0` on Linux, `/dev/cu.usbmodem...` or `/dev/cu.usbserial...` on macOS; the path of
another can be typed. **Connect** opens the port shown, and the status bar says whether the board
answers.

Opening the port resets an Arduino, so the cube starts anew, with the settings its EEPROM keeps, but
not a Black Pill at its USB port, which plays on. The first message goes 2 s later on either. The panel and the console then work as with the simulated
board, which stands still meanwhile; its cube is hidden, as the firmware does not send what the
real one shows, and the panel is grey until the board answers first. A message the board does not
answer within two seconds is printed with `(no answer)`. Where the cable is pulled, the program says
so and goes back to the simulated board, which goes on from where it stood.

- **Permission denied:** on Linux the user has to be in the group of the port, `dialout` on
  Debian and Ubuntu.
- **One program at a time:** close the Serial Monitor, or the two take each other's answers.
- **In the dev container** a port is there only where the container was given it, as the variant
  "LedCube (Linux, with the Arduino)" does with `/dev/ttyUSB0`.

## How it works

- [board/](board) runs the firmware's show, messages and settings, the same code as on the Mega,
  on a `LedCube` whose pins go through the mock of the core into the model of the 74HC595 chain
  of [sim/](../../sim), from which a look reads what the cube lit. It dims through a timer of the
  simulator that takes the 256 levels of `OeTimer` and shows each layer at once; the window draws
  the level instead. The board runs in a time of its own, which the window moves on by the time
  that passed on the host, in whole refreshes of 10 ms.
- [messages/](messages) holds the catalog of the messages, their names, options and values, which
  the panel and the dialog are built from and the answers are read back through; the numbers of the messages and
  the counts of the effects and of the kinds of text are the firmware's own, the names are
  written beside them, and the tests hold them to the firmware.
- [serial/](serial) talks to a real board: the port by the terminals of POSIX, and the messages one
  after another, each once the one before is answered or given up, as the board's port holds 63
  bytes and the firmware reads none while an effect draws or the action save writes. The tests reach it through a
  pseudo-terminal of the host in place of a board.
- [view/](view) computes where each voxel lies in the window and its colour.
- [window/](window) is the window of wxWidgets, the one part the tests do not reach.

The tests lie in [test/unit/control/](../../test/unit/control), and those that hold the catalog to
the firmware in [test/multi_unit/control/](../../test/multi_unit/control).

## What it cannot show

With the simulated board:

- **No real time.** The board runs as fast as the host computes it, paced by a timer of the
  window, which a desktop keeps to as it can; what happens within a layer, as the pulse at OE,
  belongs to the board and a scope.
- **The brightness is drawn, not lit.** The model of the chain sees no OE, so the window draws a
  lit voxel the brighter the higher the level of message 2.
- **Message 8 answers no free memory**, `F=0`: the host has no gap between the variables and the
  stack to measure.
- **The settings are gone when the program ends**, as the EEPROM of the mock lies in RAM.

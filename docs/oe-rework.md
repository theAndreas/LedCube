# OE rework: the 2x board dims in hardware

The boards tie /OE (pin 13) of every 74HC595 to ground, so the library darkens a layer only by a
latch of zeros, which bounds the darkest levels of `SetBrightness()` (roadmap.md D-8). This
rework brings /OE of one 74HC595 out to the controller, so that a timer can dim the cube in
hardware, without that bound (D-10). It changes the board `595_2x2891` alone and adds no SMD part:
every new part sits at the pins of a 74HC595 in DIP.

The library does not drive /OE yet (D-10). Until it does, a sketch holds the pin low, or the
cube stays dark.

## Why one 74HC595 is enough

IC3 of `595_2x2891` drives the gates of the eight layer transistors, QA that of Q1 up to QH that
of Q8, with no part between. The current of every LED of the cube flows through one of them, so
with these eight off the whole cube is dark, whatever the column drivers of all three boards
hold. The two `595_3x2891` keep /OE at ground.

## Why the gates need resistors

/OE high puts the outputs of the 74HC595 into high impedance: they let go of the gates rather
than pull them to the level that switches a transistor off. A MOSFET's gate keeps its charge, so
a transistor that was on would stay on. A resistor from each gate to its transistor's source
switches it off. 10 kOhm and a gate of some tens of pF take well under a microsecond; check it
against the datasheet of the part fitted. While /OE is low, an output that drives a gate against
its resistor gives 0.5 mA at 5 V.

The level the resistors go to depends on the transistors fitted, which are not the ones of the
schematic (D-6):

| Transistor | Its source at | The resistors to |
|---|---|---|
| N-channel, a layer lit at HIGH, as the library drives it | GND | GND, pin 8 of IC3 |
| P-channel, as the BSS84 of the schematic | VCC | VCC, pin 16 of IC3 |

## The pins of IC3

| Pin | Signal | Goes to |
|---|---|---|
| 1 to 7 | QB to QH | the gates of Q2 to Q8 |
| 8 | GND | |
| 13 | /OE | GND now; after the rework D9 and the pull-up |
| 15 | QA | the gate of Q1 |
| 16 | VCC | |

## Steps

1. **Free pin 13 of IC3 from ground.** In a socket: bend the pin outwards, so that it stays
   outside the socket. Soldered in: cut its track on the solder side, next to the pad.
2. **A pull-up from pin 13 to pin 16**, 10 kOhm, three pins apart on the same side. From power-on
   until the sketch drives the pin, /OE is high and the cube dark, rather than showing what the
   74HC595 happen to hold.
3. **Eight resistors from the outputs to the source level**, 10 kOhm each, at pins 1 to 7 and 15.
   Easiest as one bussed SIP-9 network, 8 x 10 kOhm with a common pin 1, at the 2.54 mm pitch of
   the DIP:
   - Source at GND: the common pin on pin 8, its pins 2 to 8 on pins 7 to 1 of IC3, and its pin 9,
     one past pin 1, by a short wire to pin 15.
   - Source at VCC: its pins 2 to 8 on pins 7 to 1 as well, its pin 9 to pin 15, but its common pin
     bent away from pin 8, which is GND, and wired to pin 16.

   Eight single leaded resistors at the same pins do the same.
4. **A wire from pin 13 to the controller**, beside the cable at SV5: on the Uno to D9, OC1A,
   which Timer1 can switch by itself (D-10). The examples have RCLK at D10, SER at D11 and SRCLK
   at D13.
5. **In the sketch, until the library drives /OE:** D9 an output and low, after `cube.Begin()`
   has cleared the chain.

   ```cpp
   pinMode(9, OUTPUT);
   digitalWrite(9, LOW);
   ```

## Check

With D9 high, or not connected, the cube stays dark; with D9 low it shows what it showed before.

## Open

Which transistors the board has and where their source connects (D-6) decides the level of
step 3.

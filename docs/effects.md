# Animations, effects and texts

How a sketch plays an animation, its own or one of the library's, one after another from a
playlist, and which effects, fonts and texts the library brings. The [README](../README.md) shows
the cube and the frames they draw on.

## Animations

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
  utl::Discard(player.Update(cube, millis()));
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

void loop() { utl::Discard(playlist.Update(cube, millis())); }  // as the Player's
```

`Shuffle()` plays the entries in an order of chance instead, each once a round and in another order
each round, the first of a round never the last of the one before where there are two or more, for a
table of up to 256 entries.
The order comes from `ledcube::Xorshift32`, a small generator of pseudo-random numbers of the
library, seeded by the sketch, as from the noise of a pin that is not connected:

```cpp
void setup() {
  // ... cube.Begin() and cube.Start()
  // Cannot fail: kShow has fewer than 257 entries.
  utl::Discard(playlist.Shuffle(static_cast<uint32_t>(analogRead(A0))));
}
```

`PlayInOrder()` plays them in the order of the table again, from the entry after the one that
plays, and `Skip()` ends the entry that plays at the next `Update()`, which starts the next, as from
a button or a message.

Every entry is a favourite until `SetFavourite()` leaves it out, for a table of up to 256 entries:
the playlist plays the favourites alone, in order and shuffled, so that a sketch chooses its
entries while it runs, as from a button or a message, with the table in flash as it is. An entry
left out while it plays plays on to its end, and the last favourite cannot be left out, which
`kWrongState` says:

```cpp
// Cannot fail: kShow has an entry 1 and another favourite.
utl::Discard(playlist.SetFavourite(1, false));  // the blinking no more
```

An entry may say how the playlist passes into it, and in how many tenths of a second: the picture
shown before turns into the first picture of the entry's animation, which stands still until the
transition is over, and then starts to move, its seconds counted from there. A dissolve takes the
voxels over one by one in an order of chance, each exactly once, from a 9-bit LFSR; a wipe takes
them over plane by plane, down or up through the layers, along x or y, or aslant from corner to
corner. A ball of the new picture grows from the center, or what is left of the old one shrinks to
it; a hand sweeps it in once about the central axis; it comes in blocks of 2 x 2 x 2 voxels, here
and there; or it pours down, some columns sooner than others. An entry that names none
cuts, as before; the next run of an entry starts with none. A playlist plays them once
`UseTransitions()` is called, as `Shuffle()` is, which links their code, some 1400 to 1500 bytes of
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

## Effects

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
| `ledcube::Fireworks` | a rocket that rises from a place of chance and bursts into 20 sparks, which fly apart as a sphere, slow down, sink and go out one after another | 1.44 s |
| `ledcube::Snake` | a snake of eight voxels that wanders by itself, turns by chance and away from the walls and its own body, and draws in where it has curled up around its head | never |
| `ledcube::Metaballs` | three balls that fly through the cube, flow into one another where they come close and part again | never |
| `ledcube::Starfield` | twelve stars that come out of the middle of the back and fly to the front, ever faster outward; seen from the front | never |
| `ledcube::OrbitingBalls` | three balls of 2 x 2 x 2 voxels that circle about one another round the middle, on a circle whose tilt turns | never |
| `ledcube::TwistingSurface` | a surface of lines across the cube whose ends on the left and the right swing up and down apart, so that it twists as it waves | never |
| `ledcube::SortedColumns` | the 64 columns, filled up to heights of chance, that change places with their neighbors until they stand as a staircase | 5.04 s |
| `ledcube::Radar` | an upright beam that turns about the central axis, and ten targets at places of chance that glow for a while once it has hit them | never |
| `ledcube::Bird` | a bird that beats its wings and circles in the middle of the cube | never |
| `ledcube::Crystal` | a crystal that grows from a seed in the middle: points wander in from the faces and stick where they touch it | by chance, 4 to 16 s, mostly some 8 s |
| `ledcube::Jellyfish` | a jellyfish whose bell pulses, so that it swims up through the cube, its tentacles trailing behind | 8.32 s |
| `ledcube::Pipes` | pipes that grow through the cube one after another, with bends and without touching, until no room is left | by chance, 11 to 15 s |
| `ledcube::LifeInSpace` | the Game of Life in three dimensions, by the rule 4555 of Carter Bays; it starts anew where life has died out or stands still, and after 60 generations at the latest | never |
| `ledcube::Plasma` | the plasma of the demoscene in three dimensions: a surface that billows, bends and tears where four waves cancel | never |
| `ledcube::Gyroid` | a gyroid, a surface of two winding channels, that wanders through the cube | never |
| `ledcube::Flower` | a flower that grows out of the ground, opens its blossom and sheds its petals one after another | 10.8 s |
| `ledcube::Sandpile` | grains that fall onto a pile of sand, where a column of four topples onto those beside it, so that avalanches run outward | never |
| `ledcube::TorusKnot` | a point that runs along a trefoil knot about a torus, with a trail behind it, while the knot turns | never |
| `ledcube::WaterSurface` | a surface of water on which drops set off waves, which turn back at the walls and cross one another | never |
| `ledcube::Maze` | a maze that grows through the cube and is then searched for the way from one corner to the opposite one: what is searched in vain goes out, until the way through alone is lit | by chance, some 10 to 25 s |
| `ledcube::Snakes` | three snakes that wander through the cube and keep out of each other's way | never |
| `ledcube::Tesseract` | a tesseract, a cube within a cube, that turns through itself in the fourth dimension, along one axis after the other | never |
| `ledcube::BlackHole` | a black hole that draws a leaning disc of matter in, the faster the further in, and shoots it out in two jets | never |
| `ledcube::Volcano` | a volcano that smokes, quakes and erupts, with bombs that fly out of its crater and lava that runs down its slopes, and cools down | 9.5 s |
| `ledcube::Aquarium` | an aquarium: two fish above plants that sway, while bubbles rise | never |
| `ledcube::MorphingSolids` | a sphere, a cube, an octahedron and a ring, hollow, that flow into one another | never |
| `ledcube::MarbleRun` | a marble run: four marbles that roll down a track which winds twice round the cube, and are lifted to its top again | never |
| `ledcube::RollerCoaster` | a roller coaster: a train that is drawn up a hill, races down, through a loop and over a hump, the faster the lower it is | never |
| `ledcube::Dominoes` | a row of dominoes round the cube, of which each knocks the next one over, and which stand up again in the reverse order | 4.4 s |
| `ledcube::BeatingHeart` | a heart that beats in a double beat and turns about the central axis | never |
| `ledcube::Tunnel` | a flight through a tunnel that winds: rings that come from the back and grow on the way; seen from the front | never |
| `ledcube::SpaceInvaders` | eight invaders that sink toward a cannon, which shoots them, a game that plays itself: the cannon flashes where it wins, all that is left where they land | by chance, some 4 to 7 s |
| `ledcube::LangtonsAnt` | Langton's ant on the six faces of the cube: on a dark voxel it turns right, on a lit one left, switches it and crawls on, from small patterns to ever wilder ones | 30 s |
| `ledcube::Butterfly` | a butterfly that flutters over three flowers and settles on one after another | never |
| `ledcube::Galaxy` | a galaxy: two spiral arms that turn about a bright core, and lean | never |
| `ledcube::LorenzAttractor` | a point that runs along the Lorenz attractor, round one wing and then the other, with a trail | never |
| `ledcube::SloshingWater` | a cube half full of water that is tilted to one side after another, so that the water sloshes | never |
| `ledcube::Fireflies` | fireflies that flash each in its own time at first and follow one another, until all flash at once; then they lose the beat | never |
| `ledcube::DoublePendulum` | a pendulum that hangs on another one and tumbles over, its tip with a trail | never |
| `ledcube::RocketLaunch` | a rocket that is counted down by three rings, lifts off in smoke and flies past the stars, until it leaves through the top | 10.8 s |
| `ledcube::SpinningTop` | a top that spins on its tip, begins to wobble, falls over, and is spun again | never |
| `ledcube::ForestFire` | a forest that grows until lightning sets it on fire; the fire eats its way from tree to tree, and the forest grows again | never |
| `ledcube::Dandelion` | a dandelion whose seeds the wind carries off one by one; seen from the front, to the right | 11.5 s |
| `ledcube::FerrisWheel` | a Ferris wheel of six cabins that stay upright as it turns; seen from the front | never |
| `ledcube::MoebiusStrip` | a ribbon that runs along a Moebius strip: it turns over by half a turn on its way round, upright on one side of the cube and flat on the other | never |
| `ledcube::IsingModel` | the Ising model: a fog of voxels that condenses to islands, which merge to a drop, and evaporates again when heated | never |
| `ledcube::RollingCube` | a cube that rolls over its edges from one quarter of the floor to another, by chance | never |
| `ledcube::VibratingPlate` | a plate that vibrates as those of Chladni, in five figures one after another | never |
| `ledcube::Inchworm` | an inchworm that loops along the edge of the floor: it arches its back, then reaches out | never |
| `ledcube::Dna` | a strand of DNA: a double helix with rungs that turns, opens from the top as a zip does and closes again | never |
| `ledcube::WindTurbine` | a wind turbine that turns into the wind and runs as fast as it blows, by chance | never |
| `ledcube::Carousel` | a carousel: four horses that circle about a mast under a roof, rising and sinking in turn | never |
| `ledcube::Spring` | a coil spring that is squeezed and let go, and swings up and down ever less | never |
| `ledcube::Umbrella` | an umbrella that opens, turns on its stick and closes again | never |
| `ledcube::Sailboat` | a sailboat that rises and pitches on the waves that pass under it; seen from the side | never |
| `ledcube::HotAirBalloon` | a hot-air balloon that rises and sinks while hills pass under it, its burner flaring as it rises | never |
| `ledcube::Lighthouse` | a lighthouse in the sea whose beam turns about it | never |
| `ledcube::Flag` | a flag on its pole that flies in the wind; seen from the side | never |
| `ledcube::Crane` | a tower crane that lifts a load, turns, and sets it down at another place | never |
| `ledcube::Candle` | a candle whose flame flickers by chance, and which burns down until a new one stands there | never |
| `ledcube::Saturn` | a planet with a tilted ring that wobbles about it | never |
| `ledcube::Spider` | a spider that lets itself down on its thread, waits, and climbs up again | never |
| `ledcube::Trampoline` | a ball that jumps on a trampoline, whose sheet gives way under it | never |
| `ledcube::Seasons` | a tree whose leaves come out in spring, fall in autumn, and lie on the ground in winter | never |
| `ledcube::Gyroscope` | two rings that turn within each other about a core | never |
| `ledcube::Pumpjack` | a pump that nods over its oil well | never |
| `ledcube::Staircase` | two balls that hop down a flight of stairs by turns | never |
| `ledcube::Kite` | a kite on its string that flies a figure of eight, with a waving tail | never |
| `ledcube::WaterWheel` | a wheel that the water running over it turns | never |
| `ledcube::Slinky` | a spring that walks down a winding stair, end over end | never |
| `ledcube::HanoiTowers` | the puzzle of three discs that move from tower to tower by themselves | never |
| `ledcube::MoonPhases` | a moon that waxes and wanes among twinkling stars | never |
| `ledcube::Helicopter` | a helicopter that takes off, turns about itself and lands again | never |
| `ledcube::NorthernLights` | two curtains of light that fold and drift across the sky | never |
| `ledcube::YoYo` | a yo-yo that runs down its string, sleeps and climbs back | never |
| `ledcube::Metronome` | a metronome that beats faster as its weight sinks | never |
| `ledcube::Submarine` | a submarine that dives, looks round by its periscope and surfaces | never |
| `ledcube::Well` | a bucket that is wound down a well, comes up full and is poured out | never |
| `ledcube::Frog` | a frog that leaps round a pond from leaf to leaf and catches a fly | never |
| `ledcube::MengerSponge` | a cube out of which smaller and smaller tunnels are cut, then the tunnels alone | never |
| `ledcube::Drawbridge` | a drawbridge that is let down for a rider and drawn up again | never |
| `ledcube::SolarEclipse` | the moon that covers the sun until only the corona is left | never |
| `ledcube::Whale` | a whale that comes up, blows and dives with its fluke last | never |
| `ledcube::LavaLamp` | three blobs of wax that rise and sink in a lamp | never |
| `ledcube::Octopus` | an octopus that waves its eight arms | never |
| `ledcube::Lift` | a cabin that goes from floor to floor, where passengers walk in and out | never |
| `ledcube::Popcorn` | grains that pop in a pan until it is full | never |
| `ledcube::Parachutist` | a parachutist who falls, opens the parachute and sways down | never |
| `ledcube::Seesaw` | two weights that throw each other up by turns | never |
| `ledcube::Chick` | an egg that wobbles and cracks, and a chick that lifts its lid off and hops about | never |
| `ledcube::Mushroom` | a mushroom that grows, opens its cap and sheds its spores | never |
| `ledcube::Snail` | a snail that creeps, and draws itself into its shell | never |
| `ledcube::ConveyorBelt` | boxes that ride along a belt and drop off its end | never |
| `ledcube::DripstoneCave` | drops that let stones grow from the floor and the ceiling until they meet | never |
| `ledcube::KnightsTour` | a chess knight that visits each field of the board once | never |
| `ledcube::EightQueens` | the search for places for eight chess queens where none threatens another | never |
| `ledcube::Percolation` | voxels that open by chance until water from above finds a way to the floor | never |
| `ledcube::Caterpillar` | a caterpillar that spins itself a cocoon, out of which a butterfly comes and flies away | never |
| `ledcube::ShadowLetters` | a solid that shows a C, a U or a B, by the side it is seen from | never |
| `ledcube::MeltingCrystal` | a crystal that melts and boils away as it is heated, and freezes again | never |
| `ledcube::PlasmaBall` | bolts that crackle from the core of a plasma ball and wander along its hull | never |
| `ledcube::CellDivision` | a cell that divides into two, four and eight, which drift apart | never |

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
`examples/Effects` plays them all in a playlist, each after a transition, on the Mega and the Black
Pill, as together they do not fit into the Uno's flash; `examples/FewEffects` plays eight of them on
the Uno, and shows how a sketch makes a choice of its own.

`ledcube::WiringCheck` is an animation as the effects are, but no show: it lights each part of the
cube in turn to find a broken joint, as [wiring.md](wiring.md#checking-the-wiring) says.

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
  utl::Discard(player.Update(cube, millis()));
}
```

## Fonts

`ledcube::kFontPc8x8`, in `ledcube/font/FontPc8x8.h`, holds a glyph of 8x8 pixels for each
character code of the IBM PC, read with `pgm_read_byte()`. `ledcube::kFontSprite5x8`, in
`ledcube/font/FontSprite5x8.h`, is a proportional font of the ASCII characters, the umlauts and
the degree sign, 1 to 5 columns wide; `ledcube::ReadGlyph()` reads the glyph of a character, by
its code point: `0xE4` for ae, `0xB0` for the degree sign. Both lie in flash.

## Text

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
  utl::Discard(player.Update(cube, millis()));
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
  utl::Discard(player.Update(cube, millis()));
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
  utl::Discard(player.Update(cube, millis()));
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
  utl::Discard(player.Update(cube, millis()));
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
  utl::Discard(player.Update(cube, millis()));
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
  utl::Discard(player.Update(cube, millis()));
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
  utl::Discard(player.Update(cube, millis()));
}
```

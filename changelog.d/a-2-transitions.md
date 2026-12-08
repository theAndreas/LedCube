minor

A playlist can pass from one entry into the next by a transition instead of a cut: a dissolve,
voxel by voxel in an order of chance, or a wipe, plane by plane down, up, or along x or y, in the
tenths of a second the entry gives, once the sketch calls `UseTransitions()`. The picture before
turns into the first picture of the next animation, which starts to move once the transition is
over. A table of entries as before still cuts, as long as each entry names its seconds: `{0}`, an
entry of no limit written without them, no longer compiles and is written `{0, 0}`.

- **Transitions:** `PlaylistEntry` takes `Transition` and its time in tenths after its runs,
  `{0, 30, 0, ledcube::Transition::kDissolve, 10}`; an entry's seconds count from the end of its
  transition. `playlist.UseTransitions()` turns them on, some 700 to 800 bytes of flash; without
  it every entry cuts.
- **Size:** an entry takes 6 bytes of flash rather than 4, and a playlist some 460 to 490 bytes
  more flash and 13 bytes more RAM, with or without transitions.
- **Player:** `Draw(frame)` draws the animation it plays on a frame of the sketch's, with no step.

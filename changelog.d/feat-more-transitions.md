minor

Six more transitions between the entries of a playlist, which the shows of `examples/Effects`, the
firmware and the simulator play.

- **`Transition::kWipeAslant`:** plane by plane from a corner to the one opposite.
- **`Transition::kGrow`, `Transition::kShrink`:** a ball that grows from the center, and what is
  left of the picture before that shrinks to it.
- **`Transition::kSweep`:** a hand that turns once about the central axis.
- **`Transition::kBlocks`:** in blocks of 2 x 2 x 2 voxels, here and there.
- **`Transition::kPour`:** down each column from the top, some sooner than others.
- **Flash:** a sketch that calls `UseTransitions()` takes some 500 bytes more than before; its RAM
  stays as it was.

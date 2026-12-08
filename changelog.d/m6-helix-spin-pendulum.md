minor

Three effects more: a plane that spins about the central axis, a turning double helix, and a
pendulum wave of eight pendulums that fall in and out of step. The example `Effects` plays them as
well.

- **Effects:** `ledcube::SpinningPlane`, `ledcube::Helix` and `ledcube::PendulumWave`, in
  `ledcube/effect/`; the pendulums are done after a round of 10.2 s, the other two never.
- **ToCoordinate():** turns a value of `Sine()` or `Cosine()` into a coordinate of the cube, 0 to
  7, rounded.

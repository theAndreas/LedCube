minor

Four effects more: a surface that undulates as cos(x) + cos(y), a plane that bounces through the
cube along each axis, and a cube and a sphere that pulse from the center. The example `Effects`
plays all of the library's effects in a playlist, each after a transition.

- **Effects:** `ledcube::CosineSurface`, `ledcube::BouncingPlane`, `ledcube::PulsingCube` and
  `ledcube::PulsingSphere`, in `ledcube/effect/`, each for a `Player` or a `Playlist`; the three
  that end are done after one round, which an entry's runs repeat.

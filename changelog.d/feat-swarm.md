minor

One effect more: a swarm, ten points that fly together as a flock of birds does. The example
`Effects` plays it as well.

- **Effects:** `ledcube::Swarm`, in `ledcube/effect/`: each point turns toward the heading and
  the center of the swarm and away from one that comes less than a voxel near, all in integers;
  a goal of chance draws the swarm through the cube and moves every 3.2 s. Each point shows with
  a tail a voxel behind it at its top speed. Never done. 65 bytes of RAM.

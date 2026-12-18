minor

A picture of the cube at a level per voxel, the first step of the brightness per voxel; no cube
shows it yet.

- **Picture and Pen:** `ledcube::Picture` holds the 512 voxels at 11 levels each, 0 for dark to
  `ledcube::kMaxLevel`, in four bit planes of 256 bytes in all. A `ledcube::Pen` sets a voxel at
  its level, and `Picture::Draw()` lays what is drawn on a `Frame`, a shape, an effect or a text,
  at a pen's level. The levels are spaced as the eye sees them, so that each looks brighter than
  the one below. A driver that shows a picture follows.

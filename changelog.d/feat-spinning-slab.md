minor

One effect more: a spinning slab, an upright slab two voxels thick that turns about the cube's
central axis, symmetric about it as the spinning plane cannot be. The example `Effects` plays it
as well.

- **Effects:** `ledcube::SpinningSlab`, in `ledcube/effect/`: each voxel whose middle lies at most
  a voxel from the upright plane through the axis is lit, across the cube to its walls, the same
  in each layer; it turns once each 1.9 s and is never done. A byte of RAM.

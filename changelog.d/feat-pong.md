minor

One effect more: pong, a ball between two paddles that play by themselves. The example `Effects`
plays it as well.

- **Effects:** `ledcube::Pong`, in `ledcube/effect/`: a ball of a voxel flies between two paddles
  of 3 x 3 voxels on the left and the right face, which follow it once it comes near and now and
  then miss it; the face of a miss flashes twice and the ball is served anew from the middle.
  After the third miss it is done, mostly after 8 to 53 s, by chance; a game may last longer, so
  a playlist entry should bound it by its seconds. 14 bytes of RAM.

minor

A single plane of the cube can turn, a quarter at once or a circle by a voxel, so that a slice
turns while the rest of the cube stands still; a turn of the whole frame takes less time.

- **Transformations:** `Rotate()` and `ShiftCircle()` of `ledcube/graphics/transform.h` take a
  `Plane` as well as an axis, and turn that plane alone.
- **Rotate():** a quarter turn of the whole frame no longer copies it, 64 bytes less of the
  stack, and takes 5.9 ms rather than 8.8 ms on an ATmega328P at 16 MHz.

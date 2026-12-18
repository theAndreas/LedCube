major

The functions of a frame that take coordinates are named as those of a picture: the checked one
ends in `At`, its unchecked twin has the plain name, as `at()` and `operator[]` of `std::array`. A
sketch renames its calls: first each checked call to its name with `At`, then each call ending in
`Fast` to the name without it, in that order, so that no checked call turns into an unchecked one.

- **Frame:** `SetVoxel()`, `ClearVoxel()`, `WriteVoxel()`, `GetVoxel()`, `GetVoxelsX()`,
  `SetVoxelsX()` and those along y and z are now `SetVoxelAt()` and so on, and check as they did;
  `SetVoxelFast()` and the other functions ending in `Fast` are now `SetVoxel()` and so on, and
  check nothing, as before. A call of the old checked name now compiles to the unchecked twin
  where its Status is dropped, so rename before you build: one whose Status or Result is used fails
  to compile.

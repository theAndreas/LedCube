minor

Four new effects, which `examples/Effects` plays.

- **`MoebiusStrip`:** a ribbon that runs along a Moebius strip and turns over on its way round.
- **`IsingModel`:** a fog of voxels that condenses to a drop and evaporates again when heated.
- **`RollingCube`:** a cube that rolls over its edges across the floor.
- **`VibratingPlate`:** a plate that vibrates in one figure after another, as those of Chladni.
- **The firmware and the control program:** play the new effects, by the numbers 110 to 113 of
  message 3. Settings the firmware saved before are not read any more: it starts on its own once,
  until they are saved again.
- **The control program:** waits two seconds for the answer of a board, no longer one, as the Mega
  takes up to a second to save its settings.

major

Each effect takes the time of a step in milliseconds in its constructor, and keeps its own pace
where it is made without one, so that a sketch, or a firmware, sets the speed of each effect.

- **The time of a step:** `player.Start<ledcube::Rain>(uint16_t{30})` lets the rain fall at 30 ms a
  step rather than its 60; 0 steps it at each `Update()`. A playlist makes its effects by their
  default constructors, at their own pace, as before.
- **`GetMillisecondsPerStep()` of an effect** is a member function now, no longer `static` nor
  `constexpr`: a sketch that called it on the class, as `ledcube::Rain::GetMillisecondsPerStep()`,
  calls it on an effect.
- **RAM:** each effect keeps its time in 2 bytes more.

minor

A sketch with `ledcube::Timer` runs on the Uno, the Mega and an STM32 without a change.

- **The timer on an STM32:** `ledcube::Timer<1>` to `Timer<5>` take TIM1 to TIM5 there, call
  `Update()` 800 times a second and dim the cube through `SetBrightness()`, as on the AVR. The
  examples that take `Timer` are built for the Black Pill as they are.

minor

LedCube is built against Utl 0.13.3 rather than 0.5.0. A sketch installs Utl at that version,
which `library.properties` pins.

- **Utl 0.13.3:** LedCube uses nothing that changed since 0.5.0, so its code, its flash and its
  RAM stay as they are. A sketch that uses Utl itself meets what changed there: `from_chars()` of
  two pointers returns a `from_chars_result` rather than a `Result` (0.11.0), `to_chars()` and
  `from_chars()` of an unscoped enum no longer compile (0.9.0), and `utl::byte` is new (0.6.0),
  so that a sketch that writes `using namespace utl;` writes `::byte` for Arduino's.
- **Tests on the host:** `<Utl.h>` includes Utl's reader of commands since 0.12.0, which takes the
  core's `Stream`; a sketch that tests against a mock of the core of its own gives it one.

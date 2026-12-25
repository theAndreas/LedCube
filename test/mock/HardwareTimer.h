// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

/*
 * What the library uses of STM32duino's HardwareTimer, core 3.1.0, on timers
 * that count only as a test sets them: their registers and interrupts are kept
 * in mock_timers, where a test reads them and fires them.
 */

#ifndef LEDCUBE_TEST_MOCK_HARDWARETIMER_H_
#define LEDCUBE_TEST_MOCK_HARDWARETIMER_H_

#include <stdint.h>

#include <array>
#include <functional>

/*
 * A timer of the chip: the registers the library writes, by ST's names, and
 * its two interrupts, the update at the overflow and that of compare 1, each
 * whether it is on, its flag and what it calls. A flag raised while its
 * interrupt is off stays, and calls once the interrupt is turned on.
 */
// NOLINTNEXTLINE(readability-identifier-naming)
struct TIM_TypeDef {
  // NOLINTNEXTLINE(readability-identifier-naming)
  uint32_t ARR{0xFFFFu};
  // NOLINTNEXTLINE(readability-identifier-naming)
  uint32_t CNT{0u};
  // NOLINTNEXTLINE(readability-identifier-naming)
  uint32_t CCR1{0u};
  bool counts{false};
  bool update_interrupts{false};
  bool compare_interrupts{false};
  bool update_flag{false};
  bool compare_flag{false};
  std::function<void()> on_update;
  std::function<void()> on_compare;
};

// TIM1 to TIM5; a global, as test/.clang-tidy allows.
extern std::array<TIM_TypeDef, 5> mock_timers;

// The macros of ST's header, of the timers the STM32F411CE has.
// NOLINTNEXTLINE(cppcoreguidelines-macro-usage)
#define TIM1 (&std::get<0>(mock_timers))
// NOLINTNEXTLINE(cppcoreguidelines-macro-usage)
#define TIM2 (&std::get<1>(mock_timers))
// NOLINTNEXTLINE(cppcoreguidelines-macro-usage)
#define TIM3 (&std::get<2>(mock_timers))
// NOLINTNEXTLINE(cppcoreguidelines-macro-usage)
#define TIM4 (&std::get<3>(mock_timers))
// NOLINTNEXTLINE(cppcoreguidelines-macro-usage)
#define TIM5 (&std::get<4>(mock_timers))

// The clock of the CPU, in Hz, by CMSIS' name: 96 MHz, as the Black Pill's.
// NOLINTNEXTLINE(readability-identifier-naming)
extern uint32_t SystemCoreClock;

/*
 * The mask of the interrupts and what reads and sets it, by CMSIS' names, which
 * HardwareTimer.h brings as the core's does: 1 holds every interrupt off. A
 * test reads it; a flag raised meanwhile still calls at once here.
 */
extern uint32_t mock_primask;
// NOLINTNEXTLINE(bugprone-reserved-identifier,readability-identifier-naming)
inline uint32_t __get_PRIMASK() { return mock_primask; }
// NOLINTNEXTLINE(bugprone-reserved-identifier,readability-identifier-naming)
inline void __set_PRIMASK(uint32_t mask) { mock_primask = mask; }
// NOLINTNEXTLINE(bugprone-reserved-identifier,readability-identifier-naming)
inline void __disable_irq() { mock_primask = 1u; }

// The overflow and the match of compare 1, as a timer that counts comes to
// them: each raises its flag, and calls where its interrupt is on.
void FireUpdate(TIM_TypeDef& timer);
void FireCompare(TIM_TypeDef& timer);

// The core's names, of which the library uses these alone.
// NOLINTNEXTLINE(cppcoreguidelines-use-enum-class,readability-identifier-naming)
enum TimerFormat_t : uint8_t { TICK_FORMAT, MICROSEC_FORMAT, HERTZ_FORMAT };
// NOLINTNEXTLINE(cppcoreguidelines-use-enum-class,readability-identifier-naming)
enum ChannelITConfig_t : uint8_t { DISABLE_IT, ENABLE_IT, CLEAR_IT };
using callback_function_t = std::function<void()>;

/*
 * As the core's: setup() once, or the program ends, as its Error_Handler()
 * does; pause() turns every interrupt off, and resume() turns that of the
 * update alone on again; a first callback turns its interrupt on, a later one
 * leaves it as it is, and neither resume() nor the first callback of a compare
 * clears the flag. A new overflow or compare of a timer that stands makes an
 * update, which raises the flag of the update, and that of a compare at 0. The
 * channel is 1, the one the library takes.
 */
class HardwareTimer {
 public:
  void setup(TIM_TypeDef* instance);
  void pause();
  void resume();
  // Only in hertz: the timer's clock is 96 MHz, as the Black Pill's.
  // NOLINTNEXTLINE(readability-identifier-naming)
  void setOverflow(uint32_t overflow, TimerFormat_t format);
  // NOLINTNEXTLINE(readability-identifier-naming)
  uint32_t getOverflow();
  // NOLINTNEXTLINE(readability-identifier-naming)
  void setCount(uint32_t counter);
  // NOLINTNEXTLINE(readability-identifier-naming)
  void setCaptureCompare(uint32_t channel, uint32_t compare);
  // NOLINTNEXTLINE(readability-identifier-naming)
  uint32_t getCaptureCompare(uint32_t channel);
  // NOLINTNEXTLINE(readability-identifier-naming)
  void attachInterrupt(callback_function_t callback);
  // NOLINTNEXTLINE(readability-identifier-naming)
  void attachInterrupt(uint32_t channel, callback_function_t callback);
  // NOLINTNEXTLINE(readability-identifier-naming)
  void detachInterrupt();
  // NOLINTNEXTLINE(readability-identifier-naming)
  bool manageIT(uint32_t channel, ChannelITConfig_t config);
  // NOLINTNEXTLINE(readability-identifier-naming)
  bool isRunning();

 private:
  // As the core's refresh() where the timer stands.
  void RefreshIfNotRunning();

  TIM_TypeDef* timer_{nullptr};
};

#endif  // LEDCUBE_TEST_MOCK_HARDWARETIMER_H_

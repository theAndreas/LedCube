// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "HardwareTimer.h"

#include <stdint.h>

#include <array>
#include <cstdlib>
#include <utility>

std::array<TIM_TypeDef, 5> mock_timers{};
uint32_t SystemCoreClock{96000000u};
uint32_t mock_primask{0u};

namespace {

constexpr uint32_t kTimerClock{96000000u};
constexpr uint32_t kCountsOf16Bits{0x10000u};

// As the core's Error_Handler(), which never returns.
void Require(bool holds) {
  if (!holds) {
    // NOLINTNEXTLINE(bugprone-unsafe-functions): 18.5.2, a test has to fail
    std::abort();
  }
}

// Calls for each flag whose interrupt is on, and clears it, as the chip does
// once either comes.
void Serve(TIM_TypeDef& timer) {
  if (timer.compare_flag && timer.compare_interrupts) {
    timer.compare_flag = false;
    timer.on_compare();
  }
  if (timer.update_flag && timer.update_interrupts) {
    timer.update_flag = false;
    timer.on_update();
  }
}

}  // namespace

void FireUpdate(TIM_TypeDef& timer) {
  if (timer.counts) {
    timer.update_flag = true;
    Serve(timer);
  }
}

void FireCompare(TIM_TypeDef& timer) {
  if (timer.counts) {
    timer.compare_flag = true;
    Serve(timer);
  }
}

void HardwareTimer::setup(TIM_TypeDef* instance) {
  Require(timer_ == nullptr);
  timer_ = instance;
  RefreshIfNotRunning();
}

void HardwareTimer::pause() {
  timer_->counts = false;
  timer_->update_interrupts = false;
  timer_->compare_interrupts = false;
}

void HardwareTimer::resume() {
  timer_->update_interrupts = static_cast<bool>(timer_->on_update);
  timer_->counts = true;
  Serve(*timer_);
}

// The smallest prescaler whose count holds the period, as the core takes it.
void HardwareTimer::setOverflow(uint32_t overflow, TimerFormat_t format) {
  Require(format == HERTZ_FORMAT);
  uint32_t const cycles{kTimerClock / overflow};
  uint32_t const prescaler{(cycles / kCountsOf16Bits) + 1u};
  timer_->ARR = (cycles / prescaler) - 1u;
  RefreshIfNotRunning();
}

uint32_t HardwareTimer::getOverflow() { return timer_->ARR + 1u; }

void HardwareTimer::setCount(uint32_t counter) { timer_->CNT = counter; }

void HardwareTimer::setCaptureCompare(uint32_t channel, uint32_t compare) {
  Require(channel == 1u);
  timer_->CCR1 = compare;
  RefreshIfNotRunning();
}

uint32_t HardwareTimer::getCaptureCompare(uint32_t channel) {
  Require(channel == 1u);
  return timer_->CCR1;
}

void HardwareTimer::attachInterrupt(callback_function_t callback) {
  bool const is_first{!timer_->on_update};
  timer_->on_update = std::move(callback);
  if (is_first) {
    timer_->update_flag = false;
    timer_->update_interrupts = true;
  }
}

void HardwareTimer::attachInterrupt(uint32_t channel,
                                    callback_function_t callback) {
  Require(channel == 1u);
  bool const is_first{!timer_->on_compare};
  timer_->on_compare = std::move(callback);
  if (is_first) {
    timer_->compare_interrupts = true;
    Serve(*timer_);
  }
}

void HardwareTimer::detachInterrupt() {
  timer_->update_interrupts = false;
  timer_->on_update = nullptr;
}

bool HardwareTimer::manageIT(uint32_t channel, ChannelITConfig_t config) {
  Require(channel == 1u);
  if (config == CLEAR_IT) {
    timer_->compare_flag = false;
  } else {
    timer_->compare_interrupts = (config == ENABLE_IT);
    Serve(*timer_);
  }
  return timer_->compare_interrupts;
}

bool HardwareTimer::isRunning() { return timer_->counts; }

void HardwareTimer::RefreshIfNotRunning() {
  if (timer_->counts) {
    return;
  }
  timer_->CNT = 0u;
  timer_->compare_flag = timer_->compare_flag || (timer_->CCR1 == 0u);
  // The core keeps the update quiet where its interrupt is on.
  timer_->update_flag = !timer_->update_interrupts;
  Serve(*timer_);
}

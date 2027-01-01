// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "test/support/TestShow.h"

#include <stdint.h>
#include <utl/status.h>
#include <utl/string_view.h>

#include <memory>

#include "extras/firmware/src/Show.h"
#include "ledcube/text/TimeOfDay.h"
#include "test/support/fakes/DimmingCubeFake.h"

namespace firmware {

TestShow::TestShow(DimmingCubeFake& cube)
    : show_{std::make_unique<Show<DimmingCubeFake>>(cube)} {}

TestShow::~TestShow() = default;

utl::Status TestShow::Update(uint32_t now) { return show_->Update(now); }

bool TestShow::IsRunning() const { return show_->IsRunning(); }

utl::Status TestShow::Run() { return show_->Run(); }

utl::Status TestShow::Halt() { return show_->Halt(); }

void TestShow::Next() { show_->Next(); }

void TestShow::Clear() { show_->Clear(); }

uint8_t TestShow::brightness() const { return show_->brightness(); }

utl::Status TestShow::SetBrightness(uint8_t level) {
  return show_->SetBrightness(level);
}

void TestShow::PlayEffect(uint8_t effect) { show_->PlayEffect(effect); }

uint8_t TestShow::effect() const { return show_->effect(); }

void TestShow::SetEffectSpeed(uint8_t effect, uint16_t milliseconds) {
  show_->SetEffectSpeed(effect, milliseconds);
}

bool TestShow::IsPlaylistShown() const { return show_->IsPlaylistShown(); }

void TestShow::ShowPlaylist() { show_->ShowPlaylist(); }

void TestShow::ShowEffect() { show_->ShowEffect(); }

bool TestShow::IsShuffled() const { return show_->IsShuffled(); }

void TestShow::Shuffle(uint32_t seed) { show_->Shuffle(seed); }

void TestShow::PlayInOrder() { show_->PlayInOrder(); }

void TestShow::PlayText(uint8_t kind) { show_->PlayText(kind); }

void TestShow::SetTextSpeed(uint8_t kind, uint16_t milliseconds) {
  show_->SetTextSpeed(kind, milliseconds);
}

void TestShow::SetText(utl::string_view text) { show_->SetText(text); }

bool TestShow::GetVoxel(uint8_t x, uint8_t y, uint8_t z) const {
  return show_->GetVoxel(x, y, z);
}

void TestShow::SetVoxel(uint8_t x, uint8_t y, uint8_t z, bool lit) {
  show_->SetVoxel(x, y, z, lit);
}

ledcube::TimeOfDay TestShow::time() const { return show_->time(); }

void TestShow::SetTime(ledcube::TimeOfDay time, uint32_t now) {
  show_->SetTime(time, now);
}

}  // namespace firmware

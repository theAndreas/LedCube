// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later

#include "Settings.h"

#include <Utl.h>
#include <utl/array.h>

#include "LedCube.h"

namespace firmware {

Settings DefaultSettings() {
  Settings defaults{
      {{ledcube::internal::SineWaveSettings::kMillisecondsPerStep,
        ledcube::internal::BouncingPlaneSettings::kMillisecondsPerStep,
        ledcube::internal::PulsingCubeSettings::kMillisecondsPerStep,
        ledcube::internal::PulsingSphereSettings::kMillisecondsPerStep,
        ledcube::internal::CosineSurfaceSettings::kMillisecondsPerStep,
        ledcube::internal::SpinningPlaneSettings::kMillisecondsPerStep,
        ledcube::internal::HelixSettings::kMillisecondsPerStep,
        ledcube::internal::PendulumWaveSettings::kMillisecondsPerStep,
        ledcube::internal::BouncingBallSettings::kMillisecondsPerStep,
        ledcube::internal::HeartbeatSettings::kMillisecondsPerStep,
        ledcube::internal::RainSettings::kMillisecondsPerStep,
        ledcube::internal::RandomFillSettings::kMillisecondsPerStep,
        ledcube::internal::LightningSettings::kMillisecondsPerStep,
        ledcube::internal::SplashSettings::kMillisecondsPerStep,
        ledcube::internal::DigitalRainSettings::kMillisecondsPerStep,
        ledcube::internal::UpAndDownSettings::kMillisecondsPerStep,
        ledcube::internal::HourglassSettings::kMillisecondsPerStep,
        ledcube::internal::EqualizerSettings::kMillisecondsPerStep,
        ledcube::internal::FallingBlocksSettings::kMillisecondsPerStep,
        ledcube::internal::GrowingBoxSettings::kMillisecondsPerStep,
        ledcube::internal::BouncingBoxSettings::kMillisecondsPerStep,
        ledcube::internal::DiagonalPlaneSettings::kMillisecondsPerStep,
        ledcube::internal::NestedCubesSettings::kMillisecondsPerStep,
        ledcube::internal::TornadoSettings::kMillisecondsPerStep,
        ledcube::internal::FireSettings::kMillisecondsPerStep,
        ledcube::internal::BitPatternsSettings::kMillisecondsPerStep,
        ledcube::internal::TurningWireframeSettings::kMillisecondsPerStep,
        ledcube::internal::FountainSettings::kMillisecondsPerStep,
        ledcube::internal::SettlingSnowSettings::kMillisecondsPerStep,
        ledcube::internal::BubblesSettings::kMillisecondsPerStep,
        ledcube::internal::SlidingCubesSettings::kMillisecondsPerStep,
        ledcube::internal::LifeHistorySettings::kMillisecondsPerStep,
        ledcube::internal::TurningSlicesSettings::kMillisecondsPerStep,
        ledcube::internal::SwarmSettings::kMillisecondsPerStep,
        ledcube::internal::SoundWaveSettings::kMillisecondsPerStep,
        ledcube::internal::DiceSettings::kMillisecondsPerStep,
        ledcube::internal::PongSettings::kMillisecondsPerStep,
        ledcube::internal::SpinningSlabSettings::kMillisecondsPerStep}},
      // As examples/ScrollingText and its like run them.
      {{80u, 60u, 80u, 60u, 60u}},
      {},
      0u,
      ledcube::TimeOfDay{0u, 0u}};
  utl::string_view const text{"LedCube"};
  for (size_t index{0u}; index < text.size(); index++) {
    defaults.text[index] = text[index];
  }
  defaults.text_length = static_cast<uint8_t>(text.size());
  return defaults;
}

Settings settings{DefaultSettings()};

}  // namespace firmware

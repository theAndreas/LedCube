// Copyright 2026 Andreas Burnickl
// SPDX-License-Identifier: GPL-3.0-or-later
//
// What the messages change of the animations, which a Playlist and a Player
// make by their default constructors, so that they read it here.

#ifndef LEDCUBE_EXTRAS_FIRMWARE_SRC_SETTINGS_H_
#define LEDCUBE_EXTRAS_FIRMWARE_SRC_SETTINGS_H_

#include <Utl.h>
#include <stddef.h>
#include <stdint.h>
#include <utl/array.h>
#include <utl/attributes.h>
#include <utl/string_view.h>

#include "LedCube.h"
#include "ledcube/text/TimeOfDay.h"

namespace firmware {

// The effects of the show, by their number in a message, 0 to 167.
inline constexpr uint8_t kEffects{168u};
// The kinds a text runs in, by their number in a message: scrolling, flying,
// circling, turning and arriving.
inline constexpr uint8_t kTextKinds{5u};
// The longest line of a message, as W-1 measured the parser with.
inline constexpr size_t kLineLength{50u};
// "5 -T" stands in front of the text in the shortest line that sets it, so a
// text is never longer than the rest of the line.
inline constexpr size_t kTextCapacity{kLineLength - 4u};

/*
 * The time of a step of each effect and each kind of text, the text, and the
 * time of day the clocks show. A message writes it; an animation reads it when
 * it is made, so that it shows a change from its next start on.
 */
struct Settings {
  utl::array<uint16_t, kEffects> effect_speeds;
  utl::array<uint16_t, kTextKinds> text_speeds;
  utl::array<char, kTextCapacity> text;
  uint8_t text_length;
  ledcube::TimeOfDay time;

  // The text, as the texts run it.
  UTL_NODISCARD utl::string_view Text() const {
    return utl::string_view{text.data(), text_length};
  }
};

// The times of a step of the kinds of text, as examples/Texts runs them.
inline constexpr uint16_t kMillisecondsPerScrollingColumn{80u};
inline constexpr uint16_t kMillisecondsPerFlyingStep{60u};
inline constexpr uint16_t kMillisecondsPerCirclingColumn{80u};
inline constexpr uint16_t kMillisecondsPerTurningStep{60u};
inline constexpr uint16_t kMillisecondsPerArrivingStep{60u};

/*
 * What the firmware starts with: each effect at its own time of a step, in the
 * order of the animations, the texts as examples/Texts runs them, "LedCube",
 * and midnight.
 */
inline constexpr Settings kDefaultSettings{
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
      ledcube::internal::SpinningSlabSettings::kMillisecondsPerStep,
      ledcube::internal::TwistedPlaneSettings::kMillisecondsPerStep,
      ledcube::internal::SpinningFrameSettings::kMillisecondsPerStep,
      ledcube::internal::WindingPlaneSettings::kMillisecondsPerStep,
      ledcube::internal::TippingPlaneSettings::kMillisecondsPerStep,
      ledcube::internal::FoldingPlaneSettings::kMillisecondsPerStep,
      ledcube::internal::FillingPlanesSettings::kMillisecondsPerStep,
      ledcube::internal::FillingBoxSettings::kMillisecondsPerStep,
      ledcube::internal::UnfoldingVoxelSettings::kMillisecondsPerStep,
      ledcube::internal::RisingPyramidSettings::kMillisecondsPerStep,
      ledcube::internal::SparkleSettings::kMillisecondsPerStep,
      ledcube::internal::TogglingPointSettings::kMillisecondsPerStep,
      ledcube::internal::EraserSettings::kMillisecondsPerStep,
      ledcube::internal::PressedVoxelsSettings::kMillisecondsPerStep,
      ledcube::internal::DroppingLayerSettings::kMillisecondsPerStep,
      ledcube::internal::SwingingBallsSettings::kMillisecondsPerStep,
      ledcube::internal::WanderingSphereSettings::kMillisecondsPerStep,
      ledcube::internal::LoopingBallSettings::kMillisecondsPerStep,
      ledcube::internal::CornerCubesSettings::kMillisecondsPerStep,
      ledcube::internal::NewtonsCradleSettings::kMillisecondsPerStep,
      ledcube::internal::AtomSettings::kMillisecondsPerStep,
      ledcube::internal::ChristmasTreeSettings::kMillisecondsPerStep,
      ledcube::internal::SpinningSmileySettings::kMillisecondsPerStep,
      ledcube::internal::CirclingArrowSettings::kMillisecondsPerStep,
      ledcube::internal::WanderingLineSettings::kMillisecondsPerStep,
      ledcube::internal::RipplesSettings::kMillisecondsPerStep,
      ledcube::internal::SidewaysWaveSettings::kMillisecondsPerStep,
      ledcube::internal::LissajousTrailSettings::kMillisecondsPerStep,
      ledcube::internal::HilbertCurveSettings::kMillisecondsPerStep,
      ledcube::internal::FireworksSettings::kMillisecondsPerStep,
      ledcube::internal::SnakeSettings::kMillisecondsPerStep,
      ledcube::internal::MetaballsSettings::kMillisecondsPerStep,
      ledcube::internal::StarfieldSettings::kMillisecondsPerStep,
      ledcube::internal::OrbitingBallsSettings::kMillisecondsPerStep,
      ledcube::internal::TwistingSurfaceSettings::kMillisecondsPerStep,
      ledcube::internal::SortedColumnsSettings::kMillisecondsPerStep,
      ledcube::internal::RadarSettings::kMillisecondsPerStep,
      ledcube::internal::BirdSettings::kMillisecondsPerStep,
      ledcube::internal::CrystalSettings::kMillisecondsPerStep,
      ledcube::internal::JellyfishSettings::kMillisecondsPerStep,
      ledcube::internal::PipesSettings::kMillisecondsPerStep,
      ledcube::internal::LifeInSpaceSettings::kMillisecondsPerStep,
      ledcube::internal::PlasmaSettings::kMillisecondsPerStep,
      ledcube::internal::GyroidSettings::kMillisecondsPerStep,
      ledcube::internal::FlowerSettings::kMillisecondsPerStep,
      ledcube::internal::SandpileSettings::kMillisecondsPerStep,
      ledcube::internal::TorusKnotSettings::kMillisecondsPerStep,
      ledcube::internal::WaterSurfaceSettings::kMillisecondsPerStep,
      ledcube::internal::MazeSettings::kMillisecondsPerStep,
      ledcube::internal::SnakesSettings::kMillisecondsPerStep,
      ledcube::internal::TesseractSettings::kMillisecondsPerStep,
      ledcube::internal::BlackHoleSettings::kMillisecondsPerStep,
      ledcube::internal::VolcanoSettings::kMillisecondsPerStep,
      ledcube::internal::AquariumSettings::kMillisecondsPerStep,
      ledcube::internal::MorphingSolidsSettings::kMillisecondsPerStep,
      ledcube::internal::MarbleRunSettings::kMillisecondsPerStep,
      ledcube::internal::RollerCoasterSettings::kMillisecondsPerStep,
      ledcube::internal::DominoesSettings::kMillisecondsPerStep,
      ledcube::internal::BeatingHeartSettings::kMillisecondsPerStep,
      ledcube::internal::TunnelSettings::kMillisecondsPerStep,
      ledcube::internal::SpaceInvadersSettings::kMillisecondsPerStep,
      ledcube::internal::LangtonsAntSettings::kMillisecondsPerStep,
      ledcube::internal::ButterflySettings::kMillisecondsPerStep,
      ledcube::internal::GalaxySettings::kMillisecondsPerStep,
      ledcube::internal::LorenzAttractorSettings::kMillisecondsPerStep,
      ledcube::internal::SloshingWaterSettings::kMillisecondsPerStep,
      ledcube::internal::FirefliesSettings::kMillisecondsPerStep,
      ledcube::internal::DoublePendulumSettings::kMillisecondsPerStep,
      ledcube::internal::RocketLaunchSettings::kMillisecondsPerStep,
      ledcube::internal::SpinningTopSettings::kMillisecondsPerStep,
      ledcube::internal::ForestFireSettings::kMillisecondsPerStep,
      ledcube::internal::DandelionSettings::kMillisecondsPerStep,
      ledcube::internal::FerrisWheelSettings::kMillisecondsPerStep,
      ledcube::internal::MoebiusStripSettings::kMillisecondsPerStep,
      ledcube::internal::IsingModelSettings::kMillisecondsPerStep,
      ledcube::internal::RollingCubeSettings::kMillisecondsPerStep,
      ledcube::internal::VibratingPlateSettings::kMillisecondsPerStep,
      ledcube::internal::InchwormSettings::kMillisecondsPerStep,
      ledcube::internal::DnaSettings::kMillisecondsPerStep,
      ledcube::internal::WindTurbineSettings::kMillisecondsPerStep,
      ledcube::internal::CarouselSettings::kMillisecondsPerStep,
      ledcube::internal::SpringSettings::kMillisecondsPerStep,
      ledcube::internal::UmbrellaSettings::kMillisecondsPerStep,
      ledcube::internal::SailboatSettings::kMillisecondsPerStep,
      ledcube::internal::HotAirBalloonSettings::kMillisecondsPerStep,
      ledcube::internal::LighthouseSettings::kMillisecondsPerStep,
      ledcube::internal::FlagSettings::kMillisecondsPerStep,
      ledcube::internal::CraneSettings::kMillisecondsPerStep,
      ledcube::internal::CandleSettings::kMillisecondsPerStep,
      ledcube::internal::SaturnSettings::kMillisecondsPerStep,
      ledcube::internal::SpiderSettings::kMillisecondsPerStep,
      ledcube::internal::TrampolineSettings::kMillisecondsPerStep,
      ledcube::internal::SeasonsSettings::kMillisecondsPerStep,
      ledcube::internal::GyroscopeSettings::kMillisecondsPerStep,
      ledcube::internal::PumpjackSettings::kMillisecondsPerStep,
      ledcube::internal::StaircaseSettings::kMillisecondsPerStep,
      ledcube::internal::KiteSettings::kMillisecondsPerStep,
      ledcube::internal::WaterWheelSettings::kMillisecondsPerStep,
      ledcube::internal::SlinkySettings::kMillisecondsPerStep,
      ledcube::internal::HanoiTowersSettings::kMillisecondsPerStep,
      ledcube::internal::MoonPhasesSettings::kMillisecondsPerStep,
      ledcube::internal::HelicopterSettings::kMillisecondsPerStep,
      ledcube::internal::NorthernLightsSettings::kMillisecondsPerStep,
      ledcube::internal::YoYoSettings::kMillisecondsPerStep,
      ledcube::internal::MetronomeSettings::kMillisecondsPerStep,
      ledcube::internal::SubmarineSettings::kMillisecondsPerStep,
      ledcube::internal::WellSettings::kMillisecondsPerStep,
      ledcube::internal::FrogSettings::kMillisecondsPerStep,
      ledcube::internal::MengerSpongeSettings::kMillisecondsPerStep,
      ledcube::internal::DrawbridgeSettings::kMillisecondsPerStep,
      ledcube::internal::SolarEclipseSettings::kMillisecondsPerStep,
      ledcube::internal::WhaleSettings::kMillisecondsPerStep,
      ledcube::internal::LavaLampSettings::kMillisecondsPerStep,
      ledcube::internal::OctopusSettings::kMillisecondsPerStep,
      ledcube::internal::LiftSettings::kMillisecondsPerStep,
      ledcube::internal::PopcornSettings::kMillisecondsPerStep,
      ledcube::internal::ParachutistSettings::kMillisecondsPerStep,
      ledcube::internal::SeesawSettings::kMillisecondsPerStep,
      ledcube::internal::ChickSettings::kMillisecondsPerStep,
      ledcube::internal::MushroomSettings::kMillisecondsPerStep,
      ledcube::internal::SnailSettings::kMillisecondsPerStep,
      ledcube::internal::ConveyorBeltSettings::kMillisecondsPerStep,
      ledcube::internal::DripstoneCaveSettings::kMillisecondsPerStep,
      ledcube::internal::KnightsTourSettings::kMillisecondsPerStep,
      ledcube::internal::EightQueensSettings::kMillisecondsPerStep,
      ledcube::internal::PercolationSettings::kMillisecondsPerStep,
      ledcube::internal::CaterpillarSettings::kMillisecondsPerStep,
      ledcube::internal::ShadowLettersSettings::kMillisecondsPerStep,
      ledcube::internal::MeltingCrystalSettings::kMillisecondsPerStep,
      ledcube::internal::PlasmaBallSettings::kMillisecondsPerStep,
      ledcube::internal::CellDivisionSettings::kMillisecondsPerStep}},
    {{kMillisecondsPerScrollingColumn, kMillisecondsPerFlyingStep,
      kMillisecondsPerCirclingColumn, kMillisecondsPerTurningStep,
      kMillisecondsPerArrivingStep}},
    {{'L', 'e', 'd', 'C', 'u', 'b', 'e'}},
    uint8_t{sizeof("LedCube") - 1u},
    ledcube::TimeOfDay{0u, 0u}};

/*
 * The settings the animations read, one for the firmware: a Playlist and a
 * Player make each by its default constructor, which reaches them only so.
 * Initialized when compiling (M-5), with kDefaultSettings.
 */
Settings& TheSettings();

}  // namespace firmware

#endif  // LEDCUBE_EXTRAS_FIRMWARE_SRC_SETTINGS_H_

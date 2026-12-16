#include "hyperion.hpp"
#include "common/distributeAndMonitor.hpp"
#include "common/patterns/patterns-test.hpp"
#include "common/patterns/patterns-led.hpp"
#include "common/patterns/patterns-mapped-2d.hpp"
#include "common/patterns/patterns-trigger.hpp"
#include "patterns-ledster.hpp"
#include "patterns-memento.hpp"
#include "patterns-freak.hpp"
#include "mapping/ledster-map.hpp"

void addPaletteColumn();

LUT *pixelLut = new ColorCorrectionLUT(2.27, 255, 255, 255, 230);

Hyperion hyp;

auto ledsterMap = ledsterMapData.getPtr();
auto pLedsterMap = ledsterMap->toPolar()->rotate(90);

//timing for ws2801 500kHz
NeoPixels::Timing timing = {
    .bit0_high = 1000,
    .bit0_low = 1000,
    .bit1_high = 1000,
    .bit1_low = 1000,
    .reset = 2000000
};

enum Column
{
    PALETTE = 0,
    FULL = 1,
    STER = 2,
    LETTER = 3,
    SWEEP = 4,
    SPARSE = 5,
    MASK = 6,
    TRIGGER = 7,
    FLASH = 8,
    MEMENTO = 9,
    DEBUG = 10
};

int main()
{

    int nleds = ledsterMap->size();

    Distribution distribution =
    {
        {"hyperslave5.local", 9621, 271},
        {"hyperslave6.local", 9622, 481-271},
    };

    auto input = new ControlHubInput<RGBA>(
        nleds,
        &hyp.hub,
        {
            {.column = FULL, .slot = 0, .pattern = new LedPatterns::PalettePattern(0, "Primary")},
            {.column = FULL, .slot = 1, .pattern = new LedPatterns::PalettePattern(1, "Secondary")},
            {.column = FULL, .slot = 2, .pattern = new Mapped2dPatterns::HorizontalSaw(pLedsterMap)},
            {.column = FULL, .slot = 3, .pattern = new RadialGradient(pLedsterMap)},
            {.column = FULL, .slot = 4, .pattern = new LinearGradient(ledsterMap)},
            {.column = FULL, .slot = 5, .pattern = new PulseRing(ledsterMap)},
            {.column = FULL, .slot = 6, .pattern = new RotatingTriangle(ledsterMap)},
            {.column = FULL, .slot = 7, .pattern = new TriangleBurst(ledsterMap)},
            {.column = FULL, .slot = 8, .pattern = new ExpandingTriangle(ledsterMap)},
            {.column = FULL, .slot = 9, .pattern = new ExpandingTriangle2(ledsterMap)},
            {.column = FULL, .slot = 10, .pattern = new TrianglePulse(ledsterMap)},
            {.column = FULL, .slot = 11, .pattern = new TriangleOutlineGrow(pLedsterMap)},
            {.column = FULL, .slot = 12, .pattern = new LetterStrobeFlash()},
            {.column = FULL, .slot = 13, .pattern = new CosmicJellyfish(pLedsterMap)},

            {.column = STER, .slot = 0, .pattern = new Ledster::RadarPattern(ledsterMap)},
            {.column = STER, .slot = 1, .pattern = new Ledster::PetalChasePattern()},
            {.column = STER, .slot = 2, .pattern = new Ledster::PetalGlitchPattern()},
            {.column = STER, .slot = 3, .pattern = new Ledster::ConcentricChaserPattern()},
            {.column = STER, .slot = 4, .pattern = new Ledster::HexBeatPattern()},
            {.column = STER, .slot = 5, .pattern = new Ledster::SnakePattern()},
            {.column = STER, .slot = 6, .pattern = new Ledster::RadialFadePattern(ledsterMap)},
            {.column = STER, .slot = 7, .pattern = new Ledster::RibbenClivePattern<Glow>(1000, 1, 0.025)},
            {.column = STER, .slot = 8, .pattern = new Ledster::AdidasPattern()},
            {.column = STER, .slot = 9, .pattern = new Ledster::ChevronsPattern(ledsterMap)},
            {.column = STER, .slot = 10, .pattern = new Ledster::SnowflakePattern()},
            {.column = STER, .slot = 11, .pattern = new Ledster::PetalRotatePattern()},
            {.column = STER, .slot = 12, .pattern = new Ledster::MandalaPattern()},
            {.column = STER, .slot = 13, .pattern = new Ledster::RadialGlitterFadePattern(ledsterMap)},
            {.column = STER, .slot = 14, .pattern = new Ledster::PixelGlitchPattern()},
            {.column = STER, .slot = 15, .pattern = new Ledster::SquareGlitchPattern(ledsterMap)},
            {.column = STER, .slot = 16, .pattern = new Ledster::ClivePattern<Glow>(10, 1000, 1, 1)},
            {.column = STER, .slot = 17, .pattern = new Ledster::KonamiFadePattern(ledsterMap)},
            {.column = STER, .slot = 18, .pattern = new Ledster::RadialRainbowPattern(ledsterMap)},
            {.column = STER, .slot = 19, .pattern = new Ledster::StrobePattern()},
            {.column = STER, .slot = 20, .pattern = new Ledster::FlashesPattern()},
            {.column = STER, .slot = 21, .pattern = new Ledster::RibbenFlashPattern()},
            {.column = STER, .slot = 22, .pattern = new Ledster::DoorPattern(ledsterMap)},
            {.column = STER, .slot = 23, .pattern = new Ledster::RadialFadePattern2(ledsterMap)},


            {.column = LETTER, .slot = 0, .pattern = new LedPatterns::RibbenFlashPattern(50)},
            {.column = LETTER, .slot = 1, .pattern = new LedPatterns::RibbenClivePattern<Glow>(1000, 1, 0.25, 50)},
            {.column = LETTER, .slot = 2, .pattern = new OnLetterChaseUpPattern(ledsterMap)},
            {.column = LETTER, .slot = 3, .pattern = new OnLetterChaseCenterPattern(ledsterMap)},

            {.column = SWEEP, .slot = 0, .pattern = new Mapped2dPatterns::Lighthouse(pLedsterMap)},
            {.column = SWEEP, .slot = 1, .pattern = new Mapped2dPatterns::HorizontalSin(pLedsterMap)},
            {.column = SWEEP, .slot = 2, .pattern = new Mapped2dPatterns::RadialFadePattern(pLedsterMap)},
            {.column = SWEEP, .slot = 3, .pattern = new Mapped2dPatterns::RadialGlitterFadePattern(pLedsterMap)},
            {.column = SWEEP, .slot = 4, .pattern = new Mapped2dPatterns::RadialSaw(pLedsterMap)},

            {.column = SPARSE, .slot = 0, .pattern = new LedPatterns::GlowPulsePattern()},
            {.column = SPARSE, .slot = 1, .pattern = new Mapped2dPatterns::GrowingCirclesPattern(ledsterMap)},
            {.column = SPARSE, .slot = 2, .pattern = new Mapped2dPatterns::LineLaunch(ledsterMap)},
            {.column = SPARSE, .slot = 3, .pattern = new Mapped2dPatterns::DotBeatPattern(pLedsterMap)},
            {.column = SPARSE, .slot = 4, .pattern = new SinChase()},
            {.column = SPARSE, .slot = 5, .pattern = new SawChasePattern()},

            {.column = MEMENTO, .slot = 0, .pattern = new Patterns::SnakePattern()},
            {.column = MEMENTO, .slot = 1, .pattern = new Patterns::XY(ledsterMap)},
            {.column = MEMENTO, .slot = 2, .pattern = new Patterns::PetalRotatePattern()},
            {.column = MEMENTO, .slot = 3, .pattern = new Patterns::Lighthouse(pLedsterMap)},
            {.column = MEMENTO, .slot = 4, .pattern = new Patterns::SnowflakePatternLedster()},
            {.column = MEMENTO, .slot = 5, .pattern = new Patterns::PetalChase(pLedsterMap)},
            {.column = MEMENTO, .slot = 6, .pattern = new Patterns::RibbenClivePattern<Glow>()},
            {.column = MEMENTO, .slot = 7, .pattern = new Patterns::SegmentChasePattern()},
            {.column = MEMENTO, .slot = 8, .pattern = new Patterns::GrowingCirclesPattern(ledsterMap)},
            {.column = MEMENTO, .slot = 9, .pattern = new Patterns::GlowPulsePattern()},
            {.column = MEMENTO, .slot = 10, .pattern = new Patterns::SpiralPattern(pLedsterMap)},

            {.column = TRIGGER, .slot = 0, .pattern = new TriggerPatterns::FadingNoisePattern()},
            {.column = TRIGGER, .slot = 1, .pattern = new TriggerPatterns::PulsePattern()},
            {.column = TRIGGER, .slot = 2, .pattern = new TriggerPatterns::SlowPulsePattern()},
            {.column = TRIGGER, .slot = 3, .pattern = new TriggerPatterns::GrowingCirclePattern(pLedsterMap)},
            {.column = TRIGGER, .slot = 4, .pattern = new TriggerPatterns::LineLaunch(ledsterMap)},

            {.column = FLASH, .slot = 0, .pattern = new LedPatterns::FlashesPattern()},
            {.column = FLASH, .slot = 1, .pattern = new LedPatterns::StrobePattern()},
            {.column = FLASH, .slot = 2, .pattern = new LedPatterns::StrobeHighlightPattern()},
            {.column = FLASH, .slot = 3, .pattern = new LedPatterns::PixelGlitchPattern()},
            {.column = FLASH, .slot = 4, .pattern = new LedPatterns::SegmentGlitchPattern()},
            {.column = FLASH, .slot = 5, .pattern = new LedPatterns::FadeFromRandom()},

            {.column = DEBUG, .slot = 0, .pattern = new TestPatterns::DistributionPattern(distribution)},
            {.column = DEBUG, .slot = 1, .pattern = new TestPatterns::OneColor(RGB(255, 0, 0), "Red")},
            {.column = DEBUG, .slot = 2, .pattern = new TestPatterns::OneColor(RGB(0, 255, 0), "Green")},
            {.column = DEBUG, .slot = 3, .pattern = new TestPatterns::OneColor(RGB(0, 0, 255), "Blue")},
            {.column = DEBUG, .slot = 4, .pattern = new TestPatterns::OneColor(RGB(255, 255, 255), "White")},
            {.column = DEBUG, .slot = 5, .pattern = new TestPatterns::OneColor(RGB(127, 127, 127), "White 50%")},
            {.column = DEBUG, .slot = 6, .pattern = new TestPatterns::Palette(10, 1)},
            {.column = DEBUG, .slot = 7, .pattern = new TestPatterns::Gamma(50)},
        });

    distributeAndMonitor<RGB, RGBA>(&hyp,input,ledsterMap,distribution,pixelLut,0.01,timing);

    addPaletteColumn();

    hyp.hub.setColumnName(PALETTE, "Kleur");
    hyp.hub.setColumnName(FULL, "Full");
    hyp.hub.setColumnName(STER, "Ster");
    hyp.hub.setColumnName(LETTER, "Letter");
    hyp.hub.setColumnName(SWEEP, "Sweep");
    hyp.hub.setColumnName(SPARSE, "Sparse");
    hyp.hub.setColumnName(MASK, "Mask");
    hyp.hub.setColumnName(TRIGGER, "Trigger");
    hyp.hub.setColumnName(FLASH, "Flash");
    hyp.hub.setColumnName(MEMENTO, "Memento");
    hyp.hub.setColumnName(DEBUG, "Debug");

    hyp.hub.buttonPressed(PALETTE, 0);
    hyp.hub.setForcedSelection(PALETTE);
    hyp.hub.setFlashColumn(PALETTE, false, true);
    hyp.hub.setFlashColumn(TRIGGER, true);
    hyp.hub.setFlashColumn(FLASH, true);

    // hyp.hub.buttonPressed(1, 0);
    // hyp.hub.buttonPressed(2, 0);

    hyp.start();

    Tempo::AddSource(new ConstantTempo(120));

    while (1)
        Thread::sleep(1000);
}

void addPaletteColumn()
{
    auto paletteColumn = new PaletteColumn(
        &hyp.hub,
        PALETTE,
        0,
        {
            &pinkSunset,
            &heatmap,
            &campfire,
            &retro,
            &sunset4,
            &tunnel,
            &blueOrange,
            &purpleGreen,

            &sunset2,
            &sunset8,
            &heatmap2,
            &sunset3,
            &sunset6,
            &sunset7,
            &coralTeal,
            &deepBlueOcean,
            &redSalvation,
            &plumBath,
            &sunset1,
            &candy,
            &greatBarrierReef,
            &peach,
            &denseWater,
            &sunset5,
            &salmonOnIce,
        });
    hyp.hub.subscribe(paletteColumn);
}

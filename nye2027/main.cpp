#include "hyperion.hpp"
#include "common/distributeAndMonitor.hpp"
#include "common/dmxAndMonitor.hpp"
#include "common/patterns/patterns-monochrome.hpp"
#include "common/patterns/patterns-mapped-2d-monochrome.hpp"
#include "common/patterns/patterns-led.hpp"
#include "common/patterns/patterns-test.hpp"
#include "common/patterns/patterns-mask.hpp"
#include "common/patterns/patterns-mapped-2d.hpp"
#include "common/patterns/patterns-trigger.hpp"
#include "clock-patterns.hpp"
#include "freak-patterns.hpp"
#include "ledster-patterns.hpp"
#include "mapping/clock-map.hpp"
#include "mapping/freak-map.hpp"
#include "mapping/colander-map.hpp"
#include "mapping/ledster-map.hpp"

static const char LOGTAG[] = "nye2027";

enum Columns
{
    PALETTE = 0,
    CLOCK = 1,
    LEDPAR = 2,
    BULBS = 3,
    COLANDER = 4,
    SPARKS = 5,

    FREAK_FULL = 6,
    FREAK_LETTER =7,
    FREAK_SWEEP = 8,
    FREAK_SPARSE = 9,
    FREAK_TRIGGER = 10,
    FREAK_FLASH = 11,

    LEDSTER_FULL = 12,
    LEDSTER_STER = 13,
    LEDSTER_SWEEP = 14,
    LEDSTER_TRIGGER = 15,
    LEDSTER_FLASH = 16,
    LEDSTER_MEMENTO = 17,

    SPECIAL = 18,   

    DEBUG = 19
};

LUT *GammaLut8 = new GammaLUT(2.5, 255);

void addPalette();
void addClock();
void addLedPar();
void addBulbs();
void addColander();
void addFreak();
void addSparks();
void addLedster();
void addSpecial();

Hyperion hyp;
Combine dmxCombine;

int main()
{
    hyp.createChain(&dmxCombine,new UDPOutput("hyperslave7.local",9619)); //or 21? make hypernode

    addPalette();
    addClock();
    addLedPar();
    addBulbs();
    addColander();
    addFreak();
    addSparks();
    addLedster();
    addSpecial(); 

    hyp.hub.setColumnName(DEBUG, "Debug");
    hyp.hub.setColumnName(SPECIAL, "Special");

    hyp.start();

    Tempo::AddSource(new ConstantTempo(120));

    while (1)
        Thread::sleep(1000);
}

void addClock()
{
    PixelMapPtr clockMap = createClockMap().getPtr();
    auto clockMapp = clockMap->rotate(90)->toPolar();
    auto clockNorm = clockMap->normalize();
    auto clockNormp = clockNorm->toPolar();

    int nleds = clockMap->size();
    auto input = new ControlHubInput<Monochrome>(
        nleds,
        &hyp.hub,
        {
            // {.column = 0, .slot = 0, .pattern = new ClockPatterns::Test()},
            {.column = CLOCK, .slot = 0, .pattern = new ClockPatterns::CurrentTime()},
            {.column = CLOCK, .slot = 1, .pattern = new ClockPatterns::CountDown()},

            // {.column = CLOCK, .slot = 3, .pattern = new ClockPatterns::StaticDisplay("Hi2027")},

            {.column = CLOCK, .slot = 2, .pattern = new MonochromePatterns::SinPattern()},
            {.column = CLOCK, .slot = 3, .pattern = new MonochromePatterns::GlowPattern()},
            {.column = CLOCK, .slot = 4, .pattern = new MonochromePatterns::FastStrobePattern()},
            {.column = CLOCK, .slot = 5, .pattern = new MonochromePatterns::SlowStrobePattern()},
            {.column = CLOCK, .slot = 6, .pattern = new MonochromePatterns::BlinderPattern()},
            {.column = CLOCK, .slot = 7, .pattern = new MonochromePatterns::BeatAllFadePattern()},
            {.column = CLOCK, .slot = 8, .pattern = new MonochromePatterns::BeatShakePattern()},
            {.column = CLOCK, .slot = 9, .pattern = new MonochromePatterns::BeatSingleFadePattern()},
            {.column = CLOCK, .slot = 10, .pattern = new MonochromePatterns::BeatMultiFadePattern()},
            {.column = CLOCK, .slot = 11, .pattern = new MonochromePatterns::GlitchPattern()},
            {.column = CLOCK, .slot = 12, .pattern = new MonochromePatterns::SingleGlitchPattern()},

            {.column = CLOCK, .slot = 13, .pattern = new Mapped2dMonochromePatterns::Lighthouse(clockMapp)},
            {.column = CLOCK, .slot = 14, .pattern = new Mapped2dMonochromePatterns::GrowingCirclesPattern(clockMap)},
            {.column = CLOCK, .slot = 15, .pattern = new Mapped2dMonochromePatterns::LineLaunch(clockNorm)},
            {.column = CLOCK, .slot = 16, .pattern = new Mapped2dMonochromePatterns::DotBeatPattern(clockNormp)},
            // {.column = CLOCK, .slot = 17, .pattern = new Mapped2dMonochromePatterns::HorizontalSin(clockMapp)},
            {.column = CLOCK, .slot = 17, .pattern = new Mapped2dMonochromePatterns::HorizontalSaw(clockMapp)},
            {.column = CLOCK, .slot = 18, .pattern = new Mapped2dMonochromePatterns::RadialSaw(clockMapp)},
            // {.column = CLOCK, .slot = 22, .pattern = new Mapped2dMonochromePatterns::GrowShrink(clockMapp)},
            {.column = CLOCK, .slot = 19, .pattern = new Mapped2dMonochromePatterns::RadialFadePattern(clockMapp)},
            {.column = CLOCK, .slot = 20, .pattern = new ClockPatterns::StaticDisplay("Joris ")},
            // {.column = CLOCK, .slot = 24, .pattern = new Mapped2dMonochromePatterns::AngularFadePattern(clockMapp)},

            {.column = DEBUG, .slot = 8, .pattern = new ClockPatterns::CountingTest()},
        });

    // distributeAndMonitor<Monochrome, Monochrome>(&hyp,input,clockMap,distribution,nullptr,0.04);

    int dmxStartChannel = 1;
    auto monitorMap = clockMap->translate(0,-0.7);
    DMXAndMonitor<Monochrome, Monochrome>(&hyp,input,nleds, &dmxCombine,  dmxStartChannel, monitorMap, 0.03, GammaLut8, "Clock segment");

    hyp.hub.setColumnName(CLOCK, "Clock");
}

void addLedPar()
{
    typedef RGBWAmberUVDim DMXCOLOR;
    int desaturate = 50;
    int maxDim = 100;
    LUT *LedParLut = new ColorCorrectionLUT<sizeof(DMXCOLOR)>(1, 255, 255, 255, 255, desaturate, 255, 255, maxDim); //RGBWA, desaturate the whites

    int size = 8;
    auto input = new ControlHubInput<RGBA>(
        size,
        &hyp.hub,
        {
            {.column = Columns::LEDPAR, .slot = 0, .pattern = new LedPatterns::PalettePattern(0, "Primary")},
            {.column = Columns::LEDPAR, .slot = 1, .pattern = new LedPatterns::PalettePattern(1, "Secondary")},
            {.column = Columns::LEDPAR, .slot = 2, .pattern = new LedPatterns::DuoTonePattern()},
            {.column = Columns::LEDPAR, .slot = 3, .pattern = new LedPatterns::DuoTonePattern(2)},
            {.column = Columns::LEDPAR, .slot = 4, .pattern = new LedPatterns::SinChasePattern()},
            {.column = Columns::LEDPAR, .slot = 5, .pattern = new LedPatterns::StrobePattern()},
            {.column = Columns::LEDPAR, .slot = 6, .pattern = new LedPatterns::StrobeHighlightPattern()},
            {.column = Columns::LEDPAR, .slot = 7, .pattern = new LedPatterns::FlashesPattern()},

            {.column = Columns::LEDPAR, .slot = 8, .pattern = new MaskPatterns::SinChaseMaskPattern(), .noMasterDim=true},
            {.column = Columns::LEDPAR, .slot = 9, .pattern = new MaskPatterns::GlowPulseMaskPattern(), .noMasterDim=true},
        });

    auto map = gridMap(size, 1, 0.2, 0.5, 0, 0.7);

    int dmxStartChannel = 61;

    DMXAndMonitor<DMXCOLOR, RGBA>(&hyp,input,size, &dmxCombine,  dmxStartChannel, map, 0.04, LedParLut, "LED Par");
    
    hyp.hub.setColumnName(LEDPAR, "LED Par");
}

void addBulbs()
{
    int size = 8;
    auto input = new ControlHubInput<Monochrome>(
        size,
        &hyp.hub,
        {
            {.column = Columns::BULBS, .slot = 0, .pattern = new MonochromePatterns::OnPattern()},
            {.column = Columns::BULBS, .slot = 1, .pattern = new MonochromePatterns::GlowPattern()},
            {.column = Columns::BULBS, .slot = 2, .pattern = new MonochromePatterns::SinPattern()},
            {.column = Columns::BULBS, .slot = 3, .pattern = new MonochromePatterns::BeatSingleFadePattern()},
            {.column = Columns::BULBS, .slot = 4, .pattern = new MonochromePatterns::BeatMultiFadePattern()},
            {.column = Columns::BULBS, .slot = 5, .pattern = new MonochromePatterns::SlowStrobePattern()},
            {.column = Columns::BULBS, .slot = 6, .pattern = new MonochromePatterns::BlinderPattern()},
            {.column = Columns::BULBS, .slot = 7, .pattern = new MonochromePatterns::BeatAllFadePattern()},
            {.column = Columns::BULBS, .slot = 8, .pattern = new MonochromePatterns::BeatShakePattern()},
            {.column = Columns::BULBS, .slot = 9, .pattern = new MonochromePatterns::GlitchPattern()},
            {.column = Columns::BULBS, .slot = 10, .pattern = new MonochromePatterns::BeatStepPattern()},
            {.column = Columns::BULBS, .slot = 11, .pattern = new MonochromePatterns::SingleGlitchPattern()},
        });

    auto map = circleMap(size);
    int dmxStartChannel = 125;

    auto monitorMap = map->resize(0.2)->translate(-0.3,0.2);
    DMXAndMonitor(&hyp, input, size, &dmxCombine, dmxStartChannel, monitorMap, 0.02, nullptr, "Bulbs"); 

    hyp.hub.setColumnName(BULBS, "Bulbs");
}

void addColander()
{
    auto incandescentLut8 = new IncandescentLUT(2.5, 255, 24);
    auto map = createColanderTriangle();
    int size = map->size();
    auto input = new ControlHubInput<Monochrome>(
        size,
        &hyp.hub,
        {
            {.column = COLANDER, .slot = 0, .pattern = new MonochromePatterns::OnPattern()},
            {.column = COLANDER, .slot = 1, .pattern = new MonochromePatterns::GlowPattern()},
            {.column = COLANDER, .slot = 2, .pattern = new MonochromePatterns::SinPattern()},
            {.column = COLANDER, .slot = 3, .pattern = new MonochromePatterns::BeatSingleFadePattern()},
            {.column = COLANDER, .slot = 4, .pattern = new MonochromePatterns::BeatMultiFadePattern()},
            {.column = COLANDER, .slot = 5, .pattern = new MonochromePatterns::SlowStrobePattern()},
            {.column = COLANDER, .slot = 6, .pattern = new MonochromePatterns::BlinderPattern()},
            {.column = COLANDER, .slot = 7, .pattern = new MonochromePatterns::BeatAllFadePattern()},
            {.column = COLANDER, .slot = 8, .pattern = new MonochromePatterns::BeatShakePattern()},
            {.column = COLANDER, .slot = 9, .pattern = new MonochromePatterns::GlitchPattern()},
            {.column = COLANDER, .slot = 10, .pattern = new MonochromePatterns::BeatStepPattern()},
            {.column = COLANDER, .slot = 11, .pattern = new MonochromePatterns::SingleGlitchPattern()},
        });

    int dmxStartChannel = 140;

    auto monitorMap = map->resize(0.25)->translate(-0.9,0.2);
    DMXAndMonitor(&hyp, input, size, &dmxCombine, dmxStartChannel, monitorMap, 0.02, incandescentLut8, "Colander"); 

    hyp.hub.setColumnName(COLANDER, "Colander");
}

void addFreak()
{
    LUT *pixelLut = new ColorCorrectionLUT(2.27, 255, 255, 255, 230);

    PixelMapPtr freakMap = freakMapData.getPtr();
    PixelMapPtr freakMapBig = freakMap->resize(1.2);
    PixelMapPtr nFreakMap = freakMap->normalize();
    PixelMap::PolarPtr pFreakMap = freakMap->toPolar()->rotate(90);

    NeoPixels::Timing timing = {
        .bit0_high = 1000,
        .bit0_low = 1000,
        .bit1_high = 1000,
        .bit1_low = 1000,
        .reset = 2000000
    };

    int nleds = freakMap->size();

    std::vector<Slave> distribution =
    {
        {"hyperslave5.local", 9621, 100},
        {"hyperslave5.local", 9622, 150},
    };

    auto input = new ControlHubInput<RGBA>(
        nleds,
        &hyp.hub,
        {
            {.column = FREAK_FULL, .slot = 0, .pattern = new LedPatterns::PalettePattern(0, "Primary")},
            {.column = FREAK_FULL, .slot = 1, .pattern = new LedPatterns::PalettePattern(1, "Secondary")},
            {.column = FREAK_FULL, .slot = 2, .pattern = new Mapped2dPatterns::HorizontalSaw(pFreakMap)},
            {.column = FREAK_FULL, .slot = 3, .pattern = new FreakPatterns::RadialGradient(pFreakMap)},
            {.column = FREAK_FULL, .slot = 4, .pattern = new FreakPatterns::LinearGradient(freakMap)},
            // {.column = FREAK_FULL, .slot = 5, .pattern = new FreakPatterns::PulseRing(freakMap)},
            {.column = FREAK_FULL, .slot = 5, .pattern = new FreakPatterns::RotatingTriangle(freakMap)},
            {.column = FREAK_FULL, .slot = 6, .pattern = new FreakPatterns::TriangleBurst(freakMap)},
            {.column = FREAK_FULL, .slot = 7, .pattern = new FreakPatterns::ExpandingTriangle(freakMap)},
            // {.column = FREAK_FULL, .slot = 9, .pattern = new FreakPatterns::ExpandingTriangle2(freakMap)},
            {.column = FREAK_FULL, .slot = 8, .pattern = new FreakPatterns::TrianglePulse(freakMap)},
            {.column = FREAK_FULL, .slot = 9, .pattern = new FreakPatterns::TriangleOutlineGrow(pFreakMap)},
            {.column = FREAK_FULL, .slot = 10, .pattern = new FreakPatterns::LetterStrobeFlash()},
            // {.column = FREAK_FULL, .slot = 13, .pattern = new FreakPatterns::CosmicJellyfish(pFreakMap)},

            {.column = FREAK_LETTER, .slot = 0, .pattern = new LedPatterns::RibbenFlashPattern(50)},
            {.column = FREAK_LETTER, .slot = 1, .pattern = new LedPatterns::RibbenClivePattern<Glow>(1000, 1, 0.25, 50)},
            {.column = FREAK_LETTER, .slot = 2, .pattern = new FreakPatterns::OnLetterChaseUpPattern(freakMap)},
            {.column = FREAK_LETTER, .slot = 3, .pattern = new FreakPatterns::OnLetterChaseCenterPattern(freakMap)},

            {.column = FREAK_SWEEP, .slot = 0, .pattern = new Mapped2dPatterns::Lighthouse(pFreakMap)},
            {.column = FREAK_SWEEP, .slot = 1, .pattern = new Mapped2dPatterns::HorizontalSin(pFreakMap)},
            {.column = FREAK_SWEEP, .slot = 2, .pattern = new Mapped2dPatterns::RadialFadePattern(pFreakMap)},
            {.column = FREAK_SWEEP, .slot = 3, .pattern = new Mapped2dPatterns::RadialGlitterFadePattern(pFreakMap)},
            {.column = FREAK_SWEEP, .slot = 4, .pattern = new Mapped2dPatterns::RadialSaw(pFreakMap)},

            {.column = FREAK_SPARSE, .slot = 0, .pattern = new LedPatterns::GlowPulsePattern()},
            {.column = FREAK_SPARSE, .slot = 1, .pattern = new Mapped2dPatterns::GrowingCirclesPattern(freakMap)},
            {.column = FREAK_SPARSE, .slot = 2, .pattern = new Mapped2dPatterns::LineLaunch(freakMap)},
            {.column = FREAK_SPARSE, .slot = 3, .pattern = new Mapped2dPatterns::DotBeatPattern(pFreakMap)},
            {.column = FREAK_SPARSE, .slot = 4, .pattern = new FreakPatterns::SinChase()},
            {.column = FREAK_SPARSE, .slot = 5, .pattern = new FreakPatterns::SawChasePattern()},

            {.column = FREAK_TRIGGER, .slot = 0, .pattern = new TriggerPatterns::FadingNoisePattern()},
            {.column = FREAK_TRIGGER, .slot = 1, .pattern = new TriggerPatterns::PulsePattern()},
            {.column = FREAK_TRIGGER, .slot = 2, .pattern = new TriggerPatterns::SlowPulsePattern()},
            {.column = FREAK_TRIGGER, .slot = 3, .pattern = new TriggerPatterns::GrowingCirclePattern(pFreakMap)},
            {.column = FREAK_TRIGGER, .slot = 4, .pattern = new TriggerPatterns::LineLaunch(nFreakMap)},

            {.column = FREAK_FLASH, .slot = 0, .pattern = new LedPatterns::FlashesPattern()},
            {.column = FREAK_FLASH, .slot = 1, .pattern = new LedPatterns::StrobePattern()},
            {.column = FREAK_FLASH, .slot = 2, .pattern = new LedPatterns::StrobeHighlightPattern()},
            {.column = FREAK_FLASH, .slot = 3, .pattern = new LedPatterns::PixelGlitchPattern()},
            {.column = FREAK_FLASH, .slot = 4, .pattern = new LedPatterns::SegmentGlitchPattern()},
            {.column = FREAK_FLASH, .slot = 5, .pattern = new LedPatterns::FadeFromRandom()},

            {.column = DEBUG, .slot = 0, .pattern = new TestPatterns::DistributionPattern(distribution)},
            {.column = DEBUG, .slot = 1, .pattern = new TestPatterns::OneColor(RGB(255, 0, 0), "Red")},
            {.column = DEBUG, .slot = 2, .pattern = new TestPatterns::OneColor(RGB(0, 255, 0), "Green")},
            {.column = DEBUG, .slot = 3, .pattern = new TestPatterns::OneColor(RGB(0, 0, 255), "Blue")},
            {.column = DEBUG, .slot = 4, .pattern = new TestPatterns::OneColor(RGB(255, 255, 255), "White")},
            {.column = DEBUG, .slot = 5, .pattern = new TestPatterns::OneColor(RGB(127, 127, 127), "White 50%")},
            {.column = DEBUG, .slot = 6, .pattern = new TestPatterns::Palette(10, 1)},
            {.column = DEBUG, .slot = 7, .pattern = new TestPatterns::Gamma(50)},
        });

    auto monitorMap = freakMap->translate(0,-0.2);
    distributeAndMonitor<RGB, RGBA>(&hyp,input,monitorMap,distribution,pixelLut,0.01,timing);

    hyp.hub.setColumnName(FREAK_FULL, "Freak Full");
    hyp.hub.setColumnName(FREAK_LETTER, "Freak Letter");
    hyp.hub.setColumnName(FREAK_SWEEP, "Freak Sweep");
    hyp.hub.setColumnName(FREAK_SPARSE, "Freak Sparse");
    // hyp.hub.setColumnName(FREAK_MASK, "Freak Mask");
    hyp.hub.setColumnName(FREAK_TRIGGER, "Freak Trigger");
    hyp.hub.setColumnName(FREAK_FLASH, "Freak Flash");

    hyp.hub.setFlashColumn(FREAK_FLASH);
    hyp.hub.setFlashColumn(FREAK_TRIGGER);

}

void addSparks()
{
    LUT *GammaLut12 = new GammaLUT(2.5, 4096);
    int size = 24;

    Distribution distribution = {
        {"hyperslave7.local",9620,12},
        {"hyperslave4.local",9620,12},
    };

    auto input = new ControlHubInput<Monochrome>(
        size,
        &hyp.hub,
        {
            // {.column = Columns::SPARKS, .slot = 0, .pattern = new MonochromePatterns::OnPattern()},
            // {.column = Columns::SPARKS, .slot = 1, .pattern = new MonochromePatterns::GlowPattern()},
            // {.column = Columns::SPARKS, .slot = 2, .pattern = new MonochromePatterns::SinPattern()},
            // {.column = Columns::SPARKS, .slot = 6, .pattern = new MonochromePatterns::BlinderPattern()},
            // {.column = Columns::SPARKS, .slot = 7, .pattern = new MonochromePatterns::BeatAllFadePattern()},

            {.column = SPARKS, .slot = 0, .pattern = new MonochromePatterns::BeatStepPattern()},
            {.column = SPARKS, .slot = 1, .pattern = new MonochromePatterns::BeatSingleFadePattern()},
            {.column = SPARKS, .slot = 2, .pattern = new MonochromePatterns::BeatMultiFadePattern()},
            {.column = SPARKS, .slot = 3, .pattern = new MonochromePatterns::BeatShakePattern()},
            {.column = SPARKS, .slot = 4, .pattern = new MonochromePatterns::SlowStrobePattern()},
            {.column = SPARKS, .slot = 5, .pattern = new MonochromePatterns::FastStrobePattern2()}, //frames
            {.column = SPARKS, .slot = 6, .pattern = new MonochromePatterns::GlitchPattern()},
            {.column = SPARKS, .slot = 7, .pattern = new MonochromePatterns::SingleGlitchPattern()},
            {.column = SPARKS, .slot = 8, .pattern = new MonochromePatterns::FastStrobePattern()}, //millis
            
            
        });

    auto map = gridMap(6, 4);

    auto monitorMap = map->resize(0.2)->translate(0.3,0.2);
    distributeAndMonitor<Monochrome12>(&hyp,input,monitorMap,distribution,GammaLut12, 0.02);

    hyp.hub.setColumnName(SPARKS, "Sparks");
}

void addLedster()
{
    LUT *pixelLut = new ColorCorrectionLUT(2.27, 255, 255, 255, 230);
    auto ledsterMap = ledsterMapData.getPtr();
    auto pLedsterMap = ledsterMap->toPolar()->rotate(90);

    NeoPixels::Timing timing = {
        .bit0_high = 1000,
        .bit0_low = 1000,
        .bit1_high = 1000,
        .bit1_low = 1000,
        .reset = 2000000
    };

    Distribution distribution = {
        // {"hyperslave6.local", 9621, 271},
        // {"hyperslave6.local", 9622, 210},

        {"hyperslave6.local", 9621, 481},
    };

    auto input = new ControlHubInput<RGBA>(
        ledsterMap->size(),
        &hyp.hub,
        {
            {.column = LEDSTER_FULL, .slot = 0, .pattern = new LedPatterns::PalettePattern(0, "Primary")},
            {.column = LEDSTER_FULL, .slot = 1, .pattern = new LedPatterns::PalettePattern(1, "Secondary")},
            {.column = LEDSTER_FULL, .slot = 2, .pattern = new Mapped2dPatterns::HorizontalSaw(pLedsterMap)},
            {.column = LEDSTER_FULL, .slot = 3, .pattern = new LedsterPatterns::RadialGradient(pLedsterMap)},
            {.column = LEDSTER_FULL, .slot = 4, .pattern = new LedsterPatterns::LinearGradient(ledsterMap)},
            // {.column = LEDSTER_FULL, .slot = 5, .pattern = new LedsterPatterns::PulseRing(ledsterMap)},
            {.column = LEDSTER_FULL, .slot = 5, .pattern = new LedsterPatterns::RotatingTriangle(ledsterMap)},
            {.column = LEDSTER_FULL, .slot = 6, .pattern = new LedsterPatterns::TriangleBurst(ledsterMap)},
            {.column = LEDSTER_FULL, .slot = 7, .pattern = new LedsterPatterns::ExpandingTriangle(ledsterMap)},
            // {.column = LEDSTER_FULL, .slot = 9, .pattern = new LedsterPatterns::ExpandingTriangle2(ledsterMap)},
            {.column = LEDSTER_FULL, .slot = 8, .pattern = new LedsterPatterns::TrianglePulse(ledsterMap)},
            {.column = LEDSTER_FULL, .slot = 9, .pattern = new LedsterPatterns::TriangleOutlineGrow(pLedsterMap)},
            {.column = LEDSTER_FULL, .slot = 10, .pattern = new LedsterPatterns::LetterStrobeFlash()},
            // {.column = LEDSTER_FULL, .slot = 13, .pattern = new LedsterPatterns::CosmicJellyfish(pLedsterMap)},

            {.column = LEDSTER_STER, .slot = 0, .pattern = new LedsterPatterns::RadarPattern(ledsterMap)},
            {.column = LEDSTER_STER, .slot = 1, .pattern = new LedsterPatterns::PetalChasePattern()},
            {.column = LEDSTER_STER, .slot = 2, .pattern = new LedsterPatterns::PetalGlitchPattern()},
            {.column = LEDSTER_STER, .slot = 3, .pattern = new LedsterPatterns::ConcentricChaserPattern()},
            {.column = LEDSTER_STER, .slot = 4, .pattern = new LedsterPatterns::HexBeatPattern()},
            {.column = LEDSTER_STER, .slot = 5, .pattern = new LedsterPatterns::SnakePattern()},
            {.column = LEDSTER_STER, .slot = 6, .pattern = new LedsterPatterns::RadialFadePattern(ledsterMap)},
            {.column = LEDSTER_STER, .slot = 7, .pattern = new LedsterPatterns::RibbenClivePattern<Glow>(1000, 1, 0.025)},
            // {.column = LEDSTER_STER, .slot = 8, .pattern = new LedsterPatterns::AdidasPattern()},
            {.column = LEDSTER_STER, .slot = 8, .pattern = new LedsterPatterns::ChevronsPattern(ledsterMap)},
            {.column = LEDSTER_STER, .slot = 9, .pattern = new LedsterPatterns::SnowflakePattern()},
            {.column = LEDSTER_STER, .slot = 10, .pattern = new LedsterPatterns::PetalRotatePattern()},
            // {.column = LEDSTER_STER, .slot = 11, .pattern = new LedsterPatterns::MandalaPattern()},
            {.column = LEDSTER_STER, .slot = 11, .pattern = new LedsterPatterns::RadialGlitterFadePattern(ledsterMap)},
            {.column = LEDSTER_STER, .slot = 12, .pattern = new LedsterPatterns::PixelGlitchPattern()},
            {.column = LEDSTER_STER, .slot = 13, .pattern = new LedsterPatterns::SquareGlitchPattern(ledsterMap)},
            // {.column = LEDSTER_STER, .slot = 15, .pattern = new LedsterPatterns::ClivePattern<Glow>(10, 1000, 1, 1)},
            {.column = LEDSTER_STER, .slot = 14, .pattern = new LedsterPatterns::KonamiFadePattern(ledsterMap)},
            // {.column = LEDSTER_STER, .slot = 17, .pattern = new LedsterPatterns::RadialRainbowPattern(ledsterMap)},
            {.column = LEDSTER_STER, .slot = 15, .pattern = new LedsterPatterns::StrobePattern()},
            {.column = LEDSTER_STER, .slot = 16, .pattern = new LedsterPatterns::FlashesPattern()},
            {.column = LEDSTER_STER, .slot = 17, .pattern = new LedsterPatterns::RibbenFlashPattern()},
            // {.column = LEDSTER_STER, .slot = 22, .pattern = new LedsterPatterns::DoorPattern(ledsterMap)},
            {.column = LEDSTER_STER, .slot = 18, .pattern = new LedsterPatterns::RadialFadePattern2(ledsterMap)},
            {.column = LEDSTER_STER, .slot = 19, .pattern = new LedsterPatterns::RibbenFlashPattern()},
            {.column = LEDSTER_STER, .slot = 20, .pattern = new LedsterPatterns::RibbenClivePattern<Glow>(1000, 1, 0.25)},

            // {.column = LEDSTER_LETTER, .slot = 2, .pattern = new LedsterPatterns::OnLetterChaseUpPattern(ledsterMap)},
            // {.column = LEDSTER_LETTER, .slot = 3, .pattern = new LedsterPatterns::OnLetterChaseCenterPattern(ledsterMap)},

            {.column = LEDSTER_SWEEP, .slot = 0, .pattern = new Mapped2dPatterns::Lighthouse(pLedsterMap)},
            {.column = LEDSTER_SWEEP, .slot = 1, .pattern = new Mapped2dPatterns::HorizontalSin(pLedsterMap)},
            {.column = LEDSTER_SWEEP, .slot = 2, .pattern = new Mapped2dPatterns::RadialFadePattern(pLedsterMap)},
            {.column = LEDSTER_SWEEP, .slot = 3, .pattern = new Mapped2dPatterns::RadialGlitterFadePattern(pLedsterMap)},
            {.column = LEDSTER_SWEEP, .slot = 4, .pattern = new Mapped2dPatterns::RadialSaw(pLedsterMap)},

            {.column = LEDSTER_SWEEP, .slot = 5, .pattern = new LedPatterns::GlowPulsePattern()},
            {.column = LEDSTER_SWEEP, .slot = 6, .pattern = new Mapped2dPatterns::GrowingCirclesPattern(ledsterMap)},
            {.column = LEDSTER_SWEEP, .slot = 7, .pattern = new Mapped2dPatterns::LineLaunch(ledsterMap)},
            {.column = LEDSTER_SWEEP, .slot = 8, .pattern = new Mapped2dPatterns::DotBeatPattern(pLedsterMap)},
            // {.column = LEDSTER_SPARSE, .slot = 4, .pattern = new LedsterPatterns::SinChase()},
            // {.column = LEDSTER_SPARSE, .slot = 5, .pattern = new LedsterPatterns::SawChasePattern()},

            {.column = LEDSTER_MEMENTO, .slot = 0, .pattern = new LedsterPatterns::MementoSnakePattern()},
            {.column = LEDSTER_MEMENTO, .slot = 1, .pattern = new LedsterPatterns::XY(ledsterMap)},
            {.column = LEDSTER_MEMENTO, .slot = 2, .pattern = new LedsterPatterns::MementoPetalRotatePattern()},
            {.column = LEDSTER_MEMENTO, .slot = 3, .pattern = new LedsterPatterns::Lighthouse(pLedsterMap)},
            {.column = LEDSTER_MEMENTO, .slot = 4, .pattern = new LedsterPatterns::SnowflakePatternLedster()},
            {.column = LEDSTER_MEMENTO, .slot = 5, .pattern = new LedsterPatterns::PetalChase(pLedsterMap)},
            {.column = LEDSTER_MEMENTO, .slot = 6, .pattern = new LedsterPatterns::MementoRibbenClivePattern<Glow>()},
            {.column = LEDSTER_MEMENTO, .slot = 7, .pattern = new LedsterPatterns::SegmentChasePattern()},
            {.column = LEDSTER_MEMENTO, .slot = 8, .pattern = new LedsterPatterns::GrowingCirclesPattern(ledsterMap)},
            {.column = LEDSTER_MEMENTO, .slot = 9, .pattern = new LedsterPatterns::GlowPulsePattern()},
            {.column = LEDSTER_MEMENTO, .slot = 10, .pattern = new LedsterPatterns::SpiralPattern(pLedsterMap)},

            {.column = LEDSTER_TRIGGER, .slot = 0, .pattern = new TriggerPatterns::FadingNoisePattern()},
            {.column = LEDSTER_TRIGGER, .slot = 1, .pattern = new TriggerPatterns::PulsePattern()},
            {.column = LEDSTER_TRIGGER, .slot = 2, .pattern = new TriggerPatterns::SlowPulsePattern()},
            {.column = LEDSTER_TRIGGER, .slot = 3, .pattern = new TriggerPatterns::GrowingCirclePattern(pLedsterMap)},
            {.column = LEDSTER_TRIGGER, .slot = 4, .pattern = new TriggerPatterns::LineLaunch(ledsterMap)},

            {.column = LEDSTER_FLASH, .slot = 0, .pattern = new LedPatterns::FlashesPattern()},
            {.column = LEDSTER_FLASH, .slot = 1, .pattern = new LedPatterns::StrobePattern()},
            {.column = LEDSTER_FLASH, .slot = 2, .pattern = new LedPatterns::StrobeHighlightPattern()},
            {.column = LEDSTER_FLASH, .slot = 3, .pattern = new LedPatterns::PixelGlitchPattern()},
            {.column = LEDSTER_FLASH, .slot = 4, .pattern = new LedPatterns::SegmentGlitchPattern()},
            {.column = LEDSTER_FLASH, .slot = 5, .pattern = new LedPatterns::FadeFromRandom()},

            {.column = DEBUG, .slot = 0, .pattern = new TestPatterns::DistributionPattern(distribution)},
            {.column = DEBUG, .slot = 1, .pattern = new TestPatterns::OneColor(RGB(255, 0, 0), "Red")},
            {.column = DEBUG, .slot = 2, .pattern = new TestPatterns::OneColor(RGB(0, 255, 0), "Green")},
            {.column = DEBUG, .slot = 3, .pattern = new TestPatterns::OneColor(RGB(0, 0, 255), "Blue")},
            {.column = DEBUG, .slot = 4, .pattern = new TestPatterns::OneColor(RGB(255, 255, 255), "White")},
            {.column = DEBUG, .slot = 5, .pattern = new TestPatterns::OneColor(RGB(127, 127, 127), "White 50%")},
            {.column = DEBUG, .slot = 6, .pattern = new TestPatterns::Palette(10, 1)},
            {.column = DEBUG, .slot = 7, .pattern = new TestPatterns::Gamma(50)},
        });

    auto monitorMap = ledsterMap->resize(0.3)->translate(0.9, 0.2);
    distributeAndMonitor<RGB, RGBA>(&hyp, input, monitorMap, distribution, pixelLut, 0.01, timing);

    hyp.hub.setColumnName(LEDSTER_FULL, "Ledster Full");
    hyp.hub.setColumnName(LEDSTER_STER, "Ledster Ster");
    // hyp.hub.setColumnName(LEDSTER_LETTER, "Ledster Petal");
    hyp.hub.setColumnName(LEDSTER_SWEEP, "Ledster Sweep");
    // hyp.hub.setColumnName(LEDSTER_SPARSE, "Ledster Sparse");
    // hyp.hub.setColumnName(LEDSTER_MASK, "Ledster Mask");
    hyp.hub.setColumnName(LEDSTER_TRIGGER, "Ledster Trigger");
    hyp.hub.setColumnName(LEDSTER_FLASH, "Ledster Flash");
    hyp.hub.setColumnName(LEDSTER_MEMENTO, "Ledster Memento");
    hyp.hub.setFlashColumn(LEDSTER_TRIGGER);
    hyp.hub.setFlashColumn(LEDSTER_FLASH);
}

void addSpecial()
{
    auto incandescentLut8 = new IncandescentLUT(2.5, 255, 24);
    auto map = circleMap(3);
    int size = map->size();
    auto input = new ControlHubInput<Monochrome>(
        size,
        &hyp.hub,
        {
            {.column = SPECIAL, .slot = 0, .pattern = new MonochromePatterns::OnPattern()},
            {.column = SPECIAL, .slot = 1, .pattern = new MonochromePatterns::GlowPattern()},
            {.column = SPECIAL, .slot = 2, .pattern = new MonochromePatterns::SinPattern()},
            {.column = SPECIAL, .slot = 3, .pattern = new MonochromePatterns::BeatSingleFadePattern()},
            {.column = SPECIAL, .slot = 4, .pattern = new MonochromePatterns::BeatMultiFadePattern()},
            {.column = SPECIAL, .slot = 5, .pattern = new MonochromePatterns::SlowStrobePattern()},
            {.column = SPECIAL, .slot = 6, .pattern = new MonochromePatterns::BlinderPattern()},
            {.column = SPECIAL, .slot = 7, .pattern = new MonochromePatterns::BeatAllFadePattern()},
            {.column = SPECIAL, .slot = 8, .pattern = new MonochromePatterns::BeatShakePattern()},
            {.column = SPECIAL, .slot = 9, .pattern = new MonochromePatterns::GlitchPattern()},
            {.column = SPECIAL, .slot = 10, .pattern = new MonochromePatterns::BeatStepPattern()},
            {.column = SPECIAL, .slot = 11, .pattern = new MonochromePatterns::SingleGlitchPattern()},
        });

    int dmxStartChannel = 200;

    auto monitorMap = map->resize(0.1)->translate(-0.3,0.2);
    DMXAndMonitor(&hyp, input, size, &dmxCombine, dmxStartChannel, monitorMap, 0.04, incandescentLut8, "Special"); 

    hyp.hub.setColumnName(SPECIAL, "Special");
}

void addPalette()
{
    auto paletteColumn = new PaletteColumn(
        &hyp.hub,
        PALETTE,
        0,
        {
            &aurelion,
            &plasmaRewind,
            &rejected_hypothesis,
            &volatile_reactions,

            &metamorphosis,
            &neon_fracture,
            &electroflux,
            &vhsTracking,
            &plasmaRewind,
            &pinkSunset,
            &heatmap2,
            &redSalvation,

            &mad_science,
            &chromatic_frost,
            &bioluminescent_grove,
            &electro_pulse,
            &volatile_synthesis,
            &crimson_reverie,
            &ionosphere,

            &cancan,
            
            &scarletPromise,
            &midnightChrome,
            &laserGrid,
            &turboNoir,
            &velvetThorn,

            
            &heatmap,
            &campfire,
            &retro,
            &tunnel,


        });
    hyp.hub.subscribe(paletteColumn);

    hyp.hub.buttonPressed(PALETTE, 0);
    hyp.hub.setForcedSelection(PALETTE);
    hyp.hub.setFlashColumn(PALETTE, false, true);
    hyp.hub.setColumnName(PALETTE, "Palette");
}

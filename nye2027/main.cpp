#include "hyperion.hpp"
#include "common/distributeAndMonitor.hpp"
#include "map.hpp"
#include "patterns.hpp"
#include "common/patterns/patterns-monochrome.hpp"
#include "common/patterns/patterns-mapped-2d-monochrome.hpp"

// enum Column
// {
//     PALETTE = 0,
//     FULL = 1,
//     LETTER = 2,
//     SWEEP = 3,
//     SPARSE = 4,
//     MASK = 5,
//     TRIGGER = 6,
//     FLASH = 7,

//     DEBUG = 8
// };

Hyperion hyp;

PixelMapPtr clockMap = createMap().getPtr();
auto clockMapp = clockMap->rotate(90)->toPolar();

Distribution distribution =
{
    {"hyperslave7.local", 9621, 60},
};



int main()
{
    int nleds = clockMap->size();

    auto input = new ControlHubInput<Monochrome>(
        nleds,
        &hyp.hub,
        {
            {.column = 0, .slot = 0, .pattern = new Test()},
            {.column = 0, .slot = 1, .pattern = new CurrentTime()},
            {.column = 0, .slot = 2, .pattern = new CountDown()},

            {.column = 0, .slot = 3, .pattern = new StaticDisplay("Yoren ")},
            {.column = 0, .slot = 4, .pattern = new StaticDisplay("Hi2027")},

            {.column = 1, .slot = 0, .pattern = new MonochromePatterns::SinPattern()},
            {.column = 1, .slot = 1, .pattern = new MonochromePatterns::GlowPattern()},
            {.column = 1, .slot = 2, .pattern = new MonochromePatterns::FastStrobePattern()},
            {.column = 1, .slot = 3, .pattern = new MonochromePatterns::SlowStrobePattern()},
            {.column = 1, .slot = 4, .pattern = new MonochromePatterns::BlinderPattern()},
            {.column = 1, .slot = 5, .pattern = new MonochromePatterns::BeatAllFadePattern()},
            {.column = 1, .slot = 6, .pattern = new MonochromePatterns::BeatShakePattern()},
            {.column = 1, .slot = 7, .pattern = new MonochromePatterns::BeatSingleFadePattern()},
            {.column = 1, .slot = 8, .pattern = new MonochromePatterns::BeatMultiFadePattern()},
            {.column = 1, .slot = 9, .pattern = new MonochromePatterns::GlitchPattern()},
            {.column = 1, .slot = 10, .pattern = new MonochromePatterns::SingleGlitchPattern()},

            {.column = 2, .slot = 0, .pattern = new Mapped2dMonochromePatterns::Lighthouse(clockMapp)},
            {.column = 2, .slot = 1, .pattern = new Mapped2dMonochromePatterns::GrowingCirclesPattern(clockMap)},
            {.column = 2, .slot = 2, .pattern = new Mapped2dMonochromePatterns::LineLaunch(clockMap)},
            {.column = 2, .slot = 3, .pattern = new Mapped2dMonochromePatterns::DotBeatPattern(clockMapp)},
            {.column = 2, .slot = 4, .pattern = new Mapped2dMonochromePatterns::HorizontalSin(clockMapp)},
            {.column = 2, .slot = 5, .pattern = new Mapped2dMonochromePatterns::HorizontalSaw(clockMapp)},
            {.column = 2, .slot = 6, .pattern = new Mapped2dMonochromePatterns::RadialSaw(clockMapp)},
            {.column = 2, .slot = 7, .pattern = new Mapped2dMonochromePatterns::GrowShrink(clockMapp)},
            {.column = 2, .slot = 8, .pattern = new Mapped2dMonochromePatterns::RadialFadePattern(clockMapp)},
            {.column = 2, .slot = 9, .pattern = new Mapped2dMonochromePatterns::AngularFadePattern(clockMapp)},

        });

    Log::info("CLOCK","Starting distribution and monitor. map size: %d", clockMap->size());

    distributeAndMonitor<Monochrome, Monochrome>(&hyp,input,clockMap,distribution,nullptr,0.04);

    hyp.start();

    Tempo::AddSource(new ConstantTempo(120));

    while (1)
        Thread::sleep(1000);
}


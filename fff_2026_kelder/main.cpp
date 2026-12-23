#include "core/hyperion.hpp"
#include "common/distributeAndMonitor.hpp"
#include "common/dmxAndMonitor.hpp"
#include "common/patterns/patterns-monochrome.hpp"
#include "common/patterns/patterns-led.hpp"
#include "common/patterns/patterns-test.hpp"
#include "common/patterns/patterns-mask.hpp"
#include "common/patterns/patterns-trigger.hpp"
#include "columns.hpp"
#include "buttonMidiControllerFactory.hpp"
#include "RGBWZoom.hpp"

void addLedparChain();
void addLedbarsChain();
void addSparksChain();
void addSunstripChain();
void addPaletteColumn();

LUT *LaserLut = new LaserLUT(0.5, 4096, 3048);
LUT *IncandescentLut8 = new IncandescentLUT(2.5, 255, 20);
LUT *GammaLut12 = new GammaLUT(2.5, 4096);
LUT *GammaLut8 = new GammaLUT(2.5, 255);
LUT *ledLut = new ColorCorrectionLUT(2.7, 255, 255, 255, 255);

typedef GBR BAR_NEW;
typedef BGR BAR_OLD;

int ledparStartChannel = 1;
int sunstripStartChannel = 100;

Hyperion hyp;
Combine dmxCombine;

int main()
{
    hyp.setMidiControllerFactory(new ButtonMidiControllerFactory());

    hyp.createChain(&dmxCombine,new UDPOutput("hyperslave4.local",9619, 40));

    addLedbarsChain();
    addPaletteColumn();
    addLedparChain();
    addSparksChain();
    addSunstripChain();

    hyp.hub.setColumnName(Columns::PALETTE, "Palette");
    hyp.hub.setColumnName(Columns::LEDPAR, "Ledpar");
    hyp.hub.setColumnName(Columns::SUNSTRIP, "Sunstrip");
    hyp.hub.setColumnName(Columns::LEDBARS, "Ledbars BG");
    hyp.hub.setColumnName(Columns::LEDBARS2, "Ledbars FG");
    hyp.hub.setColumnName(Columns::LEDBARS_TRIGGER, "Ledbars Tr");
    hyp.hub.setColumnName(Columns::SPARKS, "Sparks");
    

    // for (int i = 1; i < 10; i++)
    //     hyp->hub.setFlashColumn(i, false, true);
    // hyp->hub.setFlashRow(5);
    // hyp->hub.setFlashRow(6);
    // hyp->hub.setFlashRow(7);

    hyp.hub.setFlashColumn(Columns::LEDBARS_TRIGGER);
    hyp.hub.setFlashColumn(Columns::SPARKS);

    hyp.hub.setFlash(Columns::LEDPAR, 7);
    hyp.hub.setFlash(Columns::LEDPAR, 8);
    hyp.hub.setFlash(Columns::LEDPAR, 9);

    hyp.hub.buttonPressed(Columns::PALETTE, 0);
    hyp.hub.setForcedSelection(Columns::PALETTE);
    hyp.hub.setFlashColumn(Columns::PALETTE, false, true);

    hyp.start();

    // Tempo::AddSource(new ConstantTempo(120));

    while (1)
        Thread::sleep(1000);
}

void addLedbarsChain()
{
    int nLeds = 8*60;
    IndexMap *zigzag = new ZigZagMapper(60, false);
    Distribution distribution = {
        {"hyperslave4.local",9611,4*60},
        {"hyperslave4.local",9615,4*60},
    };

    
    auto input = new ControlHubInput<RGBA>(
        nLeds,
        &hyp.hub,
        {
            {.column = Columns::LEDBARS, .slot = 0, .pattern = new LedPatterns::PalettePattern(0, "Primary")},
            {.column = Columns::LEDBARS, .slot = 1, .pattern = new LedPatterns::PalettePattern(1, "Secondary")},
            {.column = Columns::LEDBARS, .slot = 2, .pattern = new LedPatterns::DuoTonePattern(4*60), .indexMap=zigzag},
            {.column = Columns::LEDBARS, .slot = 3, .pattern = new LedPatterns::DuoTonePattern(30), .indexMap=zigzag},
            {.column = Columns::LEDBARS, .slot = 4, .pattern = new LedPatterns::DuoTonePattern(60), .indexMap=zigzag},
            {.column = Columns::LEDBARS, .slot = 5, .pattern = new LedPatterns::GradientPattern(4*60,60), .indexMap=zigzag},
            {.column = Columns::LEDBARS, .slot = 6, .pattern = new LedPatterns::GradientPattern(4*60), .indexMap=zigzag},
            {.column = Columns::LEDBARS, .slot = 7, .pattern = new LedPatterns::GradientPattern(60), .indexMap=zigzag},

            {.column = Columns::LEDBARS2, .slot = 0, .pattern = new LedPatterns::GlowPattern()},
            {.column = Columns::LEDBARS2, .slot = 1, .pattern = new LedPatterns::GlowPulsePattern()},
            {.column = Columns::LEDBARS2, .slot = 2, .pattern = new LedPatterns::SegmentChasePattern(), .indexMap=zigzag},
            {.column = Columns::LEDBARS2, .slot = 3, .pattern = new LedPatterns::SinPattern(), .indexMap=zigzag},
            {.column = Columns::LEDBARS2, .slot = 4, .pattern = new LedPatterns::GradientChasePattern(), .indexMap=zigzag},
            {.column = Columns::LEDBARS2, .slot = 5, .pattern = new LedPatterns::FadeFromRandom(), .indexMap=zigzag},

            {.column = Columns::LEDBARS_TRIGGER, .slot = 0, .pattern = new LedPatterns::FlashesPattern()},
            {.column = Columns::LEDBARS_TRIGGER, .slot = 1, .pattern = new LedPatterns::StrobePattern()},
            {.column = Columns::LEDBARS_TRIGGER, .slot = 2, .pattern = new LedPatterns::PixelGlitchPattern()},
            {.column = Columns::LEDBARS_TRIGGER, .slot = 3, .pattern = new TriggerPatterns::FadingNoisePattern()},
            {.column = Columns::LEDBARS_TRIGGER, .slot = 4, .pattern = new LedPatterns::StrobeHighlightPattern()},
            {.column = Columns::LEDBARS_TRIGGER, .slot = 5, .pattern = new LedPatterns::SegmentGlitchPattern()},
            {.column = Columns::LEDBARS_TRIGGER, .slot = 6, .pattern = new TriggerPatterns::FadeFromRandom()},
            {.column = Columns::LEDBARS_TRIGGER, .slot = 7, .pattern = new TriggerPatterns::Meteor(), .indexMap=zigzag},
            {.column = Columns::LEDBARS_TRIGGER, .slot = 8, .pattern = new TriggerPatterns::PulsePattern()},

            
            {.column = Columns::LEDBARS, .slot = 8, .pattern = new TestPatterns::OrderBarsPattern(distribution)},
        });

    auto map =  combineMaps({
            gridMap(60, 4, 0.012, 0.15)->resizeAndTranslate(1, -1, 0.45, -0.4),
            gridMap(60, 4, 0.012, 0.15)->resizeAndTranslate(-1, -1,  -0.45, -0.4),
        })->applyIndexMap(zigzag);

    distributeAndMonitor<BAR_OLD>(&hyp,input,map,distribution,ledLut, 0.02); 
}


void addSparksChain()
{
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

            {.column = Columns::SPARKS, .slot = 0, .pattern = new MonochromePatterns::BeatStepPattern()},
            {.column = Columns::SPARKS, .slot = 1, .pattern = new MonochromePatterns::BeatSingleFadePattern()},
            {.column = Columns::SPARKS, .slot = 2, .pattern = new MonochromePatterns::BeatMultiFadePattern()},
            {.column = Columns::SPARKS, .slot = 3, .pattern = new MonochromePatterns::BeatShakePattern()},
            {.column = Columns::SPARKS, .slot = 4, .pattern = new MonochromePatterns::SlowStrobePattern()},
            {.column = Columns::SPARKS, .slot = 5, .pattern = new MonochromePatterns::FastStrobePattern2()}, //frames
            {.column = Columns::SPARKS, .slot = 6, .pattern = new MonochromePatterns::GlitchPattern()},
            {.column = Columns::SPARKS, .slot = 7, .pattern = new MonochromePatterns::SingleGlitchPattern()},
            {.column = Columns::SPARKS, .slot = 8, .pattern = new MonochromePatterns::FastStrobePattern()}, //millis
            
            
        });

    auto map = gridMap(6, 4, 0.3, 0.15, 0, -0.47);

    distributeAndMonitor<Monochrome12>(&hyp,input,map,distribution,GammaLut12, 0.02);
}

void addLedparChain()
{
    int size = 4;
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

            {.column = Columns::LEDPAR_MASK, .slot = 0, .pattern = new MaskPatterns::SinChaseMaskPattern(), .noMasterDim=true},
            {.column = Columns::LEDPAR_MASK, .slot = 1, .pattern = new MaskPatterns::GlowPulseMaskPattern(), .noMasterDim=true},
        });

    auto map = gridMap(size, 1, 0.2, 0.5, 0, 0.7);

    DMXAndMonitor<RGBWZoom,RGBA>(&hyp, input, size, &dmxCombine, ledparStartChannel, map, 0.04);
}

void addSunstripChain()
{
    int size = 20;
    auto input = new ControlHubInput<Monochrome>(
        size,
        &hyp.hub,
        {
            {.column = Columns::SUNSTRIP, .slot = 0, .pattern = new MonochromePatterns::OnPattern()},
            {.column = Columns::SUNSTRIP, .slot = 1, .pattern = new MonochromePatterns::GlowPattern()},
            {.column = Columns::SUNSTRIP, .slot = 2, .pattern = new MonochromePatterns::SinPattern()},
            {.column = Columns::SUNSTRIP, .slot = 3, .pattern = new MonochromePatterns::BeatSingleFadePattern()},
            {.column = Columns::SUNSTRIP, .slot = 4, .pattern = new MonochromePatterns::BeatMultiFadePattern()},
            {.column = Columns::SUNSTRIP, .slot = 5, .pattern = new MonochromePatterns::SlowStrobePattern()},
            {.column = Columns::SUNSTRIP, .slot = 6, .pattern = new MonochromePatterns::BlinderPattern()},
            {.column = Columns::SUNSTRIP, .slot = 7, .pattern = new MonochromePatterns::BeatAllFadePattern()},
            {.column = Columns::SUNSTRIP, .slot = 8, .pattern = new MonochromePatterns::BeatShakePattern()},
            {.column = Columns::SUNSTRIP, .slot = 9, .pattern = new MonochromePatterns::GlitchPattern()},
            {.column = Columns::SUNSTRIP, .slot = 10, .pattern = new MonochromePatterns::BeatStepPattern()},
            {.column = Columns::SUNSTRIP, .slot = 11, .pattern = new MonochromePatterns::SingleGlitchPattern()},
        });

    auto map = gridMap(10, 2, 0.1, 0.1, 0, 0.4);

    // Log::info("TEST","Sunstrip map created, size = %d / %d", size, map->size());

    DMXAndMonitor<Monochrome>(&hyp, input, size, &dmxCombine, sunstripStartChannel, map, 0.02);
}

// void addFogChain()
// {
//     auto map = new PixelMap({
//         {-0.5, 0.5}
//     });

//     //////////

//     auto input = new ControlHubInput<RGBA>(
//         1,
//         &hyp.hub,
//         {
//             {.column = Columns::FOG_LED, .slot = 0, .pattern = new LedPatterns::PalettePattern(0, "Primary")},
//             {.column = Columns::FOG_LED, .slot = 1, .pattern = new LedPatterns::PalettePattern(1, "Secondary")},
//         });

//     DMXAndMonitorRGB<RGBAmber>(input, 1, fogStartChannel + 2, map, 0.1); 

//     auto dimmerInput = new PatternInput<Monochrome>(
//         1,
//         new MonochromePatterns::StaticPattern("Dimmer", {{.channel = 0}})
//     );

//     hyp.createChain(dimmerInput, dmxCombine.atDmxChannel(fogStartChannel+1));

//     ///////////

//     auto inputFog = new ControlHubInput<Monochrome>(
//         1,
//         &hyp.hub,
//         {
//             {.column = Columns::FOG, .slot = 0, .pattern = new MonochromePatterns::OnPattern(255, "Fog"), .noMasterDim=true},
        
//             {.column = Columns::FOG, .slot = 1, .pattern = new MonochromePatterns::IntervalPattern(4, 64, "Interval 4/64 beats (minst)"), .noMasterDim=true},
//             {.column = Columns::FOG, .slot = 4, .pattern = new MonochromePatterns::IntervalPattern(8, 64, "Interval 8/64 beats"), .noMasterDim=true},
//             {.column = Columns::FOG, .slot = 2, .pattern = new MonochromePatterns::IntervalPattern(4, 32, "Interval 4/32 beats"), .noMasterDim=true},
//             {.column = Columns::FOG, .slot = 3, .pattern = new MonochromePatterns::IntervalPattern(4, 16, "Interval 4/16 beats"), .noMasterDim=true},
//             {.column = Columns::FOG, .slot = 5, .pattern = new MonochromePatterns::IntervalPattern(8, 16, "Interval 8/16 beats (meest)"), .noMasterDim=true},  
//         }
//     );

//     DMXAndMonitor(inputFog, 1, fogStartChannel, map, 0.05); 
// }

void addPaletteColumn()
{
    auto paletteColumn = new PaletteColumn(
        &hyp.hub,
        0,
        0,
        {
            // &regalia,
            &aurelion,
            &plasmaRewind,
            // &regal_alchemy,

            &rejected_hypothesis,
            &volatile_reactions,
            &mad_science,
            &neon_fracture,
            &chromatic_frost,
            &bioluminescent_grove,
            &metamorphosis,
            &electro_pulse,
            &volatile_synthesis,
            
            &crimson_reverie,
            &ionosphere,
            &electroflux,

            &cancan,
            &vhsTracking,
            &scarletPromise,
            &midnightChrome,
            &laserGrid,
            &turboNoir,
           
            &velvetThorn,

            &redSalvation,
            &pinkSunset,
            &heatmap,
            &campfire,
            &retro,
            // &sunset4,
            &tunnel,
            // &blueOrange,
            // &purpleGreen,

            // &sunset2,
            // &sunset8,
            &heatmap2,
            // &sunset3,
            // &sunset6,
            // &sunset7,
            // &coralTeal,
            // &deepBlueOcean,
            
            // &plumBath,
            // &sunset1,
            // &candy,
            // &greatBarrierReef,
            // &peach,
            // &denseWater,
            // &sunset5,
            // &salmonOnIce,
        });
    hyp.hub.subscribe(paletteColumn);
}

#include "hyperion.hpp"
#include "common/distributeAndMonitor.hpp"
#include "common/setViewParams.hpp"
#include "common/patterns/patterns-mapped-3d.hpp"
#include "common/patterns/patterns-mapped-2d.hpp"
#include "map-1100.hpp"
#include "patterns.hpp"


LUT *NeopixelLut = new ColorCorrectionLUT(1.5, 255, 255, 255, 255);

void addPaletteColumn(Hyperion *hyp, const int col)
{
  auto paletteColumn = new PaletteColumn(
      &hyp->hub,
      col,
      0,
      {
          &orangeWhite,
          &sunset5,
          &campfire,
          &pinkSunset,
          &sunset8,
          &heatmap2,
          &heatmap,
          
          &sunset2,
          &retro,
          &tunnel,
          &plumBath,
          &matrix,

          &sunset6,
          &sunset7,
          &sunset1,
          &coralTeal,
          &deepBlueOcean,
          &redSalvation,
          &sunset4,
          &candy,
          &sunset3,
          &greatBarrierReef,
          &blueOrange,
          &peach,
          &denseWater,
          &purpleGreen,
          
          &salmonOnIce,
      });
  hyp->hub.subscribe(paletteColumn);
  hyp->hub.setColumnName(col, "Palette");
  hyp->hub.buttonPressed(col, 0);
  hyp->hub.setFlashColumn(col, false, true);
  hyp->hub.setForcedSelection(col);
}

Hyperion hyp;

int main()
{
  PixelMap3dPtr map = treeMap.getPtr();
  float normal[3] = {1, 0, 0};
  map = map->rotate(-90, normal)->resize(1.3);    

  float normalZ[3] = {0, 0, 1};
  map = map->rotate(30, normalZ);  
  map = map->translate(0,0,-.1);

  auto mapTop = map->toTopView()->resize(1.2);
  auto mapTopp = mapTop->toPolar()->rotate(90);
  auto mapFront = map->toFrontView();
  auto mapc = map->resize(1,1,0.2)->toCylindricalXY();

  std::vector<ControlHubInput<RGBA>::SlotPattern> patterns =
    {
      {.column = 1, .slot = 0, .pattern = new ChristmasPatterns::Background(mapc, ChristmasPatterns::Background::Style::Solid, "Solid")},
      {.column = 1, .slot = 1, .pattern = new ChristmasPatterns::Background(mapc, ChristmasPatterns::Background::Style::VerticalGradient, "Vertical gradient")},
      {.column = 1, .slot = 2, .pattern = new ChristmasPatterns::Background(mapc, ChristmasPatterns::Background::Style::RotatingGradient, "Rotating gradient")},
      {.column = 1, .slot = 3, .pattern = new ChristmasPatterns::Background(mapc, ChristmasPatterns::Background::Style::Pulse, "Slow pulse")},
      {.column = 1, .slot = 4, .pattern = new ChristmasPatterns::Background(mapc, ChristmasPatterns::Background::Style::ColorDrift, "Color drift")},

      {.column = 2, .slot = 0, .pattern = new ChristmasPatterns::GradientBackground(mapc, ChristmasPatterns::GradientBackground::Style::Wash, "Gradient wash")},
      {.column = 2, .slot = 1, .pattern = new ChristmasPatterns::GradientBackground(mapc, ChristmasPatterns::GradientBackground::Style::VerticalWave, "Gradient vertical wave")},
      {.column = 2, .slot = 2, .pattern = new ChristmasPatterns::GradientBackground(mapc, ChristmasPatterns::GradientBackground::Style::Orbit, "Gradient orbit")},
      {.column = 2, .slot = 3, .pattern = new ChristmasPatterns::GradientBackground(mapc, ChristmasPatterns::GradientBackground::Style::Ripples, "Gradient ripples")},
      {.column = 2, .slot = 4, .pattern = new ChristmasPatterns::GradientBackground(mapc, ChristmasPatterns::GradientBackground::Style::Sway, "Gradient sway")},

      {.column = 3, .slot = 0, .pattern = new GlowPulsePattern()},
      {.column = 3, .slot = 1, .pattern = new DitheredGradientPattern(map)},
      {.column = 3, .slot = 2, .pattern = new GradientPattern(map)},
      {.column = 3, .slot = 3, .pattern = new ChristmasPatterns::TwoToneTilt(mapc)},

      {.column = 4, .slot = 0, .pattern = new Mapped2dPatterns::Lighthouse(mapTopp)},
      {.column = 4, .slot = 1, .pattern = new Mapped2dPatterns::HorizontalSin(mapTopp)},
      {.column = 4, .slot = 2, .pattern = new Mapped2dPatterns::HorizontalSaw(mapTopp)},
      {.column = 4, .slot = 3, .pattern = new Mapped2dPatterns::HorizontalGradientPattern(mapFront)},
      {.column = 4, .slot = 4, .pattern = new Mapped2dPatterns::VerticalGradientPattern(mapFront)},
      {.column = 4, .slot = 5, .pattern = new Mapped2dPatterns::AngularFadePattern(mapTopp)},

      {.column = 5, .slot = 0, .pattern = new ChristmasPatterns::CandyCaneHelix(mapc)},
      {.column = 5, .slot = 1, .pattern = new ChristmasPatterns::RotatingBands(mapc)},
      {.column = 5, .slot = 2, .pattern = new ChristmasPatterns::Snowfall(map)},
      {.column = 5, .slot = 3, .pattern = new ChristmasPatterns::BreathingTiers(mapc)},
      {.column = 5, .slot = 4, .pattern = new ChristmasPatterns::ColorWipe(mapc)},
      {.column = 5, .slot = 5, .pattern = new ChristmasPatterns::LighthouseGlow(mapc)},
      {.column = 5, .slot = 6, .pattern = new ChristmasPatterns::ChunkyTwinkle(mapc)},

      {.column = 6, .slot = 0, .pattern = new ChristmasPatterns::GradientForeground(mapc, ChristmasPatterns::GradientForeground::Style::Ring, "Gradient ring")},
      {.column = 6, .slot = 1, .pattern = new ChristmasPatterns::GradientForeground(mapc, ChristmasPatterns::GradientForeground::Style::Helix, "Gradient helix")},
      {.column = 6, .slot = 2, .pattern = new ChristmasPatterns::GradientForeground(mapc, ChristmasPatterns::GradientForeground::Style::Beams, "Gradient beams")},
      {.column = 6, .slot = 3, .pattern = new ChristmasPatterns::GradientForeground(mapc, ChristmasPatterns::GradientForeground::Style::Ornaments, "Gradient ornaments")},
      {.column = 6, .slot = 4, .pattern = new ChristmasPatterns::GradientForeground(mapc, ChristmasPatterns::GradientForeground::Style::Dashes, "Gradient dashes")},
      
      {.column = 7, .slot = 0, .pattern = new ChristmasPatterns::TextTicker(mapFront, "MERRY CHRISTMAS")},
      {.column = 7, .slot = 1, .pattern = new ChristmasPatterns::TextTicker(mapFront, "NATASJA")},
      {.column = 7, .slot = 2, .pattern = new ChristmasPatterns::TextTicker(mapFront, "FRIKANDEL SPECIAAL")},
      {.column = 7, .slot = 3, .pattern = new ChristmasPatterns::TextTicker(mapFront, "NAUTILUS")},
    };
  
  auto input = new ControlHubInput<RGBA>(map->size(), &hyp.hub, patterns);
  distributeAndMonitor<GRB, RGBA>(
      &hyp, input, map,
      {
          {"hyperslave3.local", 9611, 150},
          {"hyperslave3.local", 9612, 150},
          {"hyperslave3.local", 9613, 150},
          {"hyperslave3.local", 9614, 100},

          {"hyperslave3.local", 9615, 150},
          {"hyperslave3.local", 9616, 150},
          {"hyperslave3.local", 9617, 150},
          {"hyperslave3.local", 9618, 100},

      }, NeopixelLut, 0.03);

//   hyp.hub.setColumnName(1, "Background");
//   hyp.hub.setColumnName(2, "Led");

  addPaletteColumn(&hyp, 0);

  hyp.start();

  Tempo::AddSource(new ConstantTempo(60));

  auto viewParams = new ViewParams(80, -1, 2, 0, -.1);
  setViewParams(&hyp, viewParams);

  while (1)
    Thread::sleep(1000);
}
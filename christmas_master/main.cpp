#include "hyperion.hpp"
#include "common/distributeAndMonitor.hpp"
#include "common/setViewParams.hpp"
#include "common/patterns/patterns-mapped-3d.hpp"
#include "common/patterns/patterns-mapped-2d.hpp"
#include "map.hpp"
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
  const int columnIndex = 1;

  PixelMap3dPtr map = treeMap.getPtr();
  float normal[3] = {1, 0, 0};
  map = map->rotate(90, normal)->resize(1.3);       
  auto mapTop = map->toTopView()->resize(1.2);
  auto mapTopp = mapTop->toPolar();
  auto mapFront = map->toFrontView();
  auto mapc = map->resize(1,1,0.2)->toCylindricalXY();

  auto input = new ControlHubInput<RGBA>(
      map->size(),
      &hyp.hub,
      columnIndex,
      {
          new GlowPulsePattern(),
          new DitheredGradientPattern(),
          new GradientPattern(),

          new Mapped2dPatterns::Lighthouse(mapTopp),
          new Mapped2dPatterns::HorizontalSin(mapTopp),
          new Mapped2dPatterns::HorizontalSaw(mapTopp),

          new Mapped2dPatterns::HorizontalGradientPattern(mapFront),
          new Mapped2dPatterns::VerticalGradientPattern(mapFront),
          new Mapped2dPatterns::AngularFadePattern(mapTopp),

          new ChristmasPatterns::CandyCaneHelix(mapc),
          new ChristmasPatterns::RotatingBands(mapc),
          new ChristmasPatterns::Snowfall(map),

          new ChristmasPatterns::BreathingTiers(mapc),
          new ChristmasPatterns::ColorWipe(mapc),
          new ChristmasPatterns::LighthouseGlow(mapc),
          new ChristmasPatterns::ChunkyTwinkle(mapc),
          new ChristmasPatterns::TwoToneTilt(mapc),

          //{.column = Columns::LIGHTNING, .slot = 0, .pattern = new MonochromePatterns::BeatStepPattern()},

      });
  distributeAndMonitor<GRB, RGBA>(
      &hyp, input, map,
      {
          {"hyperslave3.local", 9611, 150},
          {"hyperslave3.local", 9612, 150},
          {"hyperslave3.local", 9613, 150},
          {"hyperslave3.local", 9614, 100},

      }, NeopixelLut, 0.03);

  hyp.hub.setColumnName(columnIndex, "Led");
  hyp.hub.setFlashColumn(columnIndex, false, true);

  addPaletteColumn(&hyp, 0);

  hyp.start();

  Tempo::AddSource(new ConstantTempo(60));

  auto viewParams = new ViewParams(80, -1, 2, 0, -.1);
  setViewParams(&hyp, viewParams);

  while (1)
    Thread::sleep(1000);
}
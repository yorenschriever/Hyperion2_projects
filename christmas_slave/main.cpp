#include "core/hyperion.hpp"
#include "pattern.hpp"

LUT *NeopixelLut = new ColorCorrectionLUT(1.5, 255, 255, 255, 255);

const int channelCount = 8;

//number of leds on each output
const int sizes[channelCount] = {150,150,150,150,150,150,150,150};

Hyperion hyp;

int main()
{

  Network::setHostName("hyperslave3");

  hyp.hub.getParams(0)->palette->primary = RGB(255, 100, 0);
  hyp.hub.getParams(0)->palette->secondary = RGB(100, 100, 75);
  hyp.hub.getParams(0)->velocity = 0.3;

    for (int i = 0; i < channelCount; i++)
    {
        auto fallbackSwitch = new Fallback(2);
        
        hyp.createChain(fallbackSwitch, new NeopixelOutput(1 + i)); 
        hyp.createChain(new UDPInput(9611 + i), fallbackSwitch->getReceiver(0));
        hyp.createChain(new PatternInput<RGB>(sizes[i], new GlowPulsePattern()), new ColorConverter<RGB,GRB>(NeopixelLut), fallbackSwitch->getReceiver(1));
    }

  hyp.start(Hyperion::minimal);

  while (1) Thread::sleep(1000);
}
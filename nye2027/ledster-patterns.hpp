#pragma once
#include "generation/patterns/pattern.hpp"
#include "common/patterns/pattern-helpers.hpp"
#include "ledsterShapes.hpp"
#include <vector>

namespace LedsterPatterns
{
    class DotBeatPattern : public Pattern<RGBA>
    {
        Transition transition = Transition(200, Transition::none, 0, 1000, Transition::none, 0);
        PixelMap::PolarPtr map;
        FadeDown fade = FadeDown(200);
        BeatWatcher watcher;

    public:
        DotBeatPattern(PixelMap::PolarPtr map) : map(map)
        {
            this->name = "Dot beat";
        }

        inline void Calculate(RGBA *pixels, int width, bool active, Params *params) override
        {
            if (!transition.Calculate(active))
                return;

            fade.duration = params->getIntensity(500, 100);
            if (watcher.Triggered())
                fade.reset();

            float radius = fade.getValue() * 0.95;
            if (radius <= 0)
                return;

            for (int i = 0; i < std::min(width, (int)map->size()); i++)
            {
                if (map->r(i) <= radius)
                    pixels[i] = params->getGradient(radius * 255) * (map->r(i) / radius) * transition.getValue();
            }
        }
    };

    class SegmentGlitchPattern : public Pattern<RGBA>
    {
        Permute perm = Permute(36);
        Transition transition = Transition(1, Transition::none, 0, 500, Transition::none, 0);

    public:
        SegmentGlitchPattern()
        {
            this->name = "Segment glitch";
        }

        inline void Calculate(RGBA *pixels, int width, bool active, Params *params) override
        {
            if (!transition.Calculate(active))
                return;

            perm.permute();
            int threshold = params->getAmount(0, 36 / 8);
            RGBA color = params->getHighlightColor() * transition.getValue();
            for (int segment = 0; segment < 36; segment++)
            {
                if (perm.at[segment] > threshold)
                    continue;
                for (int index : LedsterShapes::ribben[segment])
                    if (index < width)
                        pixels[index] += color;
            }
        }
    };

    class RadarPattern : public Pattern<RGBA>
    {
        PixelMapPtr map;
        LFO<SawDown> lfo;
        Transition transition = Transition(
            200, Transition::none, 0,
            1000, Transition::none, 0);
        std::vector<float> scaledAngles;
        FadeDown fade = FadeDown(2400);

    public:
        RadarPattern(PixelMapPtr map)
        {
            this->map = map;
            this->name = "Radar";
            this->lfo = LFO<SawDown>(5000);
            this->lfo.setDutyCycle(0.7);
            std::transform(map->begin(), map->end(), std::back_inserter(scaledAngles), [](PixelPosition pos) -> float
                           { return (atan2(pos.y, pos.x) + M_PI) / (2 * M_PI); });
        }

        inline void Calculate(RGBA *pixels, int width, bool active, Params* params) override
        {
            lfo.setPeriod(params->getVelocity(10000, 1000));
            //lfo.setSkew(params->getIntensity(0.33, 1));

            if (!transition.Calculate(active))
                return;

            for (int index = 0; index < std::min(width, (int)map->size()); index++)
            {
                RGBA color = params->getPrimaryColor();
                float lfoVal = lfo.getValue(scaledAngles[index]);
                RGBA dimmedColor = color * transition.getValue() * lfoVal;
                pixels[index] += dimmedColor;

                if (index == 200 && lfoVal > 0.5) // TODO timeline.happened
                {
                    fade.reset();
                }
            }

            RGBA dot = RGBA(255, 255, 255, 255) * transition.getValue() * fade.getValue();
            pixels[200] += dot;
            pixels[199] += dot;
            pixels[201] += dot;

            pixels[190] += dot;
            pixels[191] += dot;

            pixels[220] += dot;
            pixels[221] += dot;
        }
    };

    class PetalChasePattern : public Pattern<RGBA>
    {
        Transition transition = Transition(
            200, Transition::none, 0,
            1000, Transition::none, 0);
        FadeDown fade[6] = {
            FadeDown(1400),
            FadeDown(1400),
            FadeDown(1400),
            FadeDown(1400),
            FadeDown(1400),
            FadeDown(1400)};
        BeatWatcher watcher = BeatWatcher();
        int pos = 0;

    public:
        PetalChasePattern()
        {
            this->name = "Petal chase";
        }

        inline void Calculate(RGBA *pixels, int width, bool active, Params* params) override
        {
            for(int i=0;i<6;i++) 
                fade[i].duration = params->getIntensity(3000, 100);

            if (!transition.Calculate(active))
                return;

            if (watcher.Triggered())
            {
                pos = (pos + 1) % 6;
                fade[pos].reset();
            }

            for (int i = 0; i < 6; i++)
            {
                RGBA col = params->getPrimaryColor() * fade[i].getValue() * transition.getValue();
                for (int j = 0; j < 45; j++)
                    pixels[LedsterShapes::petals[i][j]] += col;
            }
        }
    };

    class PetalGlitchPattern : public Pattern<RGBA>
    {
        Transition transition = Transition(
            200, Transition::none, 0,
            1000, Transition::none, 0);
        Timeline timeline = Timeline(1000);
        int petal = 0;

    public:
        PetalGlitchPattern()
        {
            this->name = "Petal glitch";
        }

        inline void Calculate(RGBA *pixels, int width, bool active, Params* params) override
        {
            if (!transition.Calculate(active))
                return;

            //i made a timelineline longer than 60, and reset it here manually, 
            //so it resets exactly during this frame instead of freely cycling at its own pace
            timeline.FrameStart();
            if (timeline.Happened(60))
            {
                timeline.reset();
                petal = (petal + 1 + Utils::random(0,4)) % 6;
            }

            RGBA col = params->getHighlightColor() * transition.getValue();
            for (int j = 0; j < 45; j++)
                pixels[LedsterShapes::petals[petal][j]] += col;
        }
    };

    class ConcentricChaserPattern : public Pattern<RGBA>
    {
        Transition transition = Transition(
            200, Transition::none, 0,
            1000, Transition::none, 0);
        LFO<SawDown> lfo = LFO<SawDown>(2000);

    public:
        ConcentricChaserPattern()
        {
            this->name = "Concentric chaser";
        }

        inline void Calculate(RGBA *pixels, int width, bool active, Params* params) override
        {
            //lfo.setPeriod(params->getVelocity(10000, 1000));

            if (!transition.Calculate(active))
                return;

            for (int hex = 0; hex < 10; hex++)
            {
                int size = LedsterShapes::hexagons[hex].size();
                for (int i = 0; i < size; i++)
                {
                    float phase = (float)i / size;
                    if (hex % 2 == 0)
                        phase += 0.5;
                    if (phase > 1)
                        phase -= 1;

                    if (hex % 2 == 0)
                        phase = 1.0 - phase;

                    pixels[LedsterShapes::hexagons[hex][i]] += params->getSecondaryColor() * lfo.getValue(phase, 1500 + hex*250) * transition.getValue();
                }
            }
        }
    };

    class HexBeatPattern : public Pattern<RGBA>
    {
        Transition transition = Transition(
            200, Transition::none, 0,
            1000, Transition::none, 0);
        FadeDown fade = FadeDown(200);
        BeatWatcher watcher = BeatWatcher();

    public:
        HexBeatPattern()
        {
            this->name = "Hex beat";
        }

        inline void Calculate(RGBA *pixels, int width, bool active, Params* params) override
        {
            if (!transition.Calculate(active))
                return;

            if (watcher.Triggered()){
                fade.reset();
            }
            fade.duration = params->getIntensity(300,50);

            int dist = params->getVelocity(100,15);
            for (int hex = 0; hex < 10; hex++)
            {
                RGBA color = params->getHighlightColor() * fade.getValue(hex * dist) * transition.getValue();
                for (int i = 0; i < LedsterShapes::hexagons[hex].size(); i++)
                {
                    pixels[LedsterShapes::hexagons[hex][i]] += color;
                }
            }
        }
    };

    class SnakePattern : public Pattern<RGBA>
    {
        Transition transition = Transition(
            200, Transition::none, 0,
            1000, Transition::none, 0);
        LFO<SawDown> lfo = LFO<SawDown>(2000);

    public:
        SnakePattern()
        {
            this->name = "Snake";
        }

        inline void Calculate(RGBA *pixels, int width, bool active, Params* params) override
        {
            lfo.setPeriod(params->getVelocity(10000, 500));
            //lfo.setSkew(params->getIntensity());
            lfo.setDutyCycle(1);
            int variant = params->getVariant() * 7 + 1;

            // lfo.setSkew(0.5);
            // lfo.setPulseWidth(1);
            //int variant = 5;

            if (!transition.Calculate(active))
                return;

            for (int i = 0; i < LedsterShapes::snake.size(); i++)
            {
                pixels[LedsterShapes::snake[i]] += params->getSecondaryColor() * lfo.getValue((float)i / LedsterShapes::snake.size() * variant) * transition.getValue();
            }
        }
    };

    class RadialFadePattern : public Pattern<RGBA>
    {
        Transition transition = Transition(
            200, Transition::none, 0,
            1000, Transition::none, 0);
        PixelMapPtr map;
        FadeDown fade = FadeDown(200);
        std::vector<float> normalizedRadii;
        BeatWatcher watcher = BeatWatcher();

    public:
        RadialFadePattern(PixelMapPtr map)
        {
            this->map = map;
            this->name = "Radial fade";
            std::transform(map->begin(), map->end(), std::back_inserter(normalizedRadii), [](PixelPosition pos) -> float
                           { return sqrt(pos.y * pos.y + pos.x * pos.x); });
        }

        inline void Calculate(RGBA *pixels, int width, bool active, Params* params) override
        {
            fade.duration = params->getIntensity(500,120);
            int velocity = params->getVelocity(500,50);

            if (!transition.Calculate(active))
                return;

            if (watcher.Triggered())
            {
                fade.reset();
            }

            for (int i = 0; i < normalizedRadii.size(); i++)
            {
                pixels[i] += params->getPrimaryColor() * fade.getValue(normalizedRadii[i] * velocity) * transition.getValue();
            }
        }
    };

    template <class T>
    class RibbenClivePattern : public Pattern<RGBA>
    {
        const int numSegments = 36;
        const int segmentSize = 10;
        int averagePeriod;
        float precision;
        LFO<T> lfo = LFO<T>();
        Permute perm = Permute(36);

    public:
        RibbenClivePattern(int averagePeriod = 10000, float precision = 1, float pulsewidth = 0.025)
        {
            this->averagePeriod = averagePeriod;
            this->precision = precision;
            this->lfo.setDutyCycle(pulsewidth);
            this->name = "Ribben clive";
        }

        inline void Calculate(RGBA *pixels, int width, bool active, Params* params) override
        {
            if (!active)
                return;

            for (int ribbe = 0; ribbe < numSegments; ribbe++)
            {
                int interval = averagePeriod + perm.at[ribbe] * (averagePeriod * precision) / numSegments;
                RGBA col = params->getPrimaryColor() * lfo.getValue(0, interval);
                for (int j = 0; j < segmentSize; j++)
                {
                    pixels[LedsterShapes::ribben[ribbe][j]] += col;
                }
            }
        }
    };

    class AdidasPattern : public Pattern<RGBA>
    {
        Transition transition = Transition(
            200, Transition::none, 0,
            1000, Transition::none, 0);
        LFO<SoftPWM> lfo = LFO<SoftPWM>(2000);

    public:
        AdidasPattern()
        {
            this->name = "Adidas";
        }

        inline void Calculate(RGBA *pixels, int width, bool active, Params* params) override
        {
            if (!transition.Calculate(active))
                return;

            lfo.setSoftEdgeWidth(0.05);
            lfo.setPeriod(params->getVelocity(4000,500));
            int amount = params->getIntensity(1,6);

            for (int trailnr = 0; trailnr < 4; trailnr++)
            {
                const auto &trail = trailnr < 2 ? LedsterShapes::hexagons[9 - trailnr] : LedsterShapes::adidasTrails[trailnr - 2];
                auto col = trailnr >= 2 ? params->getPrimaryColor() : params->getSecondaryColor();
                for (int i = 0; i < trail.size(); i++)
                {
                    float phase = float(i) / trail.size() + (trailnr >= 2 ? 0.1 : 0);
                    if (trailnr >= 2)
                        phase = 1.0 - phase;
                    pixels[trail[i]] +=
                        col *
                        lfo.getValue(phase * amount) *
                        transition.getValue();
                }
            }
        }
    };

    class ChevronsPattern : public Pattern<RGBA>
    {
        PixelMapPtr map;
        LFO<SawDown> lfo;
        LFO<Square> lfoColor;
        Transition transition = Transition(
            200, Transition::none, 0,
            1000, Transition::none, 0);
        FadeDown fade1 = FadeDown(1400);

    public:
        ChevronsPattern(PixelMapPtr map)
        {
            this->map = map;
            this->name = "Chevrons";
            this->lfo = LFO<SawDown>(1000);
            this->lfoColor = LFO<Square>(1000);
        }

        inline void Calculate(RGBA *pixels, int width, bool active, Params* params) override
        {
            if (!transition.Calculate(active))
                return;

            float amount = params->getIntensity(0.25,4);
            lfo.setPeriod(params->getVelocity(2000,500));
            lfoColor.setPeriod(params->getVariant(2000,500));

            for (int index = 0; index < std::min(width, (int)map->size()); index++)
            {
                float phase = (0.5 * abs(map->y(index)) + map->x(index)) * amount;
                auto col = lfoColor.getValue(phase) ? params->getSecondaryColor() : params->getPrimaryColor();
                pixels[index] += col * lfo.getValue(phase) * transition.getValue();
            }
        }
    };

    class SnowflakePattern : public Pattern<RGBA>
    {
        Transition transition = Transition(
            200, Transition::none, 0,
            1000, Transition::none, 0);

    public:
        SnowflakePattern()
        {
            this->name = "Snowflake";
        }

        inline void Calculate(RGBA *pixels, int width, bool active, Params* params) override
        {
            if (!transition.Calculate(active))
                return;

            auto col = params->getPrimaryColor() * transition.getValue();
            for (auto petal : LedsterShapes::petals)
            {
                for (int j = 0; j < 45; j++)
                {
                    float dist = 1 - abs((float)j - 9 + 5 - 45. / 2) / 10;
                    pixels[petal[j]] += col * dist;
                }
            }

            auto hex = LedsterShapes::hexagons[9];
            for (int j = 0; j < hex.size(); j++)
            {
                float dist = abs(float(j % (hex.size() / 6)) - (hex.size() / 12) - 0.5) / 4;
                pixels[hex[j]] += col * dist;
            }

            hex = LedsterShapes::hexagons[3];
            for (int j = 0; j < hex.size(); j++)
            {
                float dist = abs(float(j % (hex.size() / 6)) - (hex.size() / 12) - 0.5) / 2;
                pixels[hex[j]] += col * dist;
            }
        }
    };

    class PetalRotatePattern : public Pattern<RGBA>
    {
        Transition transition = Transition(
            200, Transition::none, 0,
            1000, Transition::none, 0);
        LFO<SawDown> lfo = LFO<SawDown>(600);

    public:
        PetalRotatePattern()
        {
            this->name = "Petal rotate";
        }

        inline void Calculate(RGBA *pixels, int width, bool active, Params* params) override
        {
            if (!transition.Calculate(active))
                return;

            lfo.setPeriod(params->getVelocity(1000,400));
            float phase = params->getVariant(45,45*2);

            auto col = params->getSecondaryColor() * transition.getValue();
            for (auto petal : LedsterShapes::petals)
            {
                for (int j = 0; j < 45; j++)
                {
                    pixels[petal[j]] += col * lfo.getValue((float)j / phase);
                }
            }
        }
    };

    class MandalaPattern : public Pattern<RGBA>
    {
        Transition transition = Transition(
            200, Transition::none, 0,
            1000, Transition::none, 0);
        const uint16_t notfilled[72] = {24, 25, 28, 29, 35, 37, 39, 41, 43, 48, 49, 52, 53, 56, 57, 78, 79, 82, 83, 86, 87, 93, 95, 97, 99, 101, 103, 105, 110, 111, 114, 115, 118, 119, 122, 123, 147, 148, 151, 152, 155, 156, 159, 160, 165, 167, 169, 171, 173, 175, 177, 183, 184, 187, 188, 191, 192, 213, 214, 217, 218, 221, 222, 227, 229, 231, 233, 235, 241, 242, 245, 246};

    public:
        MandalaPattern()
        {
            this->name = "Mandala";
        }

        inline void Calculate(RGBA *pixels, int width, bool active, Params* params) override
        {
            if (!transition.Calculate(active))
                return;

            int notfilledIndex = 0;
            for (int i = 0; i < 271; i++)
            {
                if (notfilled[notfilledIndex] == i)
                    notfilledIndex++;
                else
                    pixels[i] += params->getHighlightColor() * transition.getValue();
            }

            // auto hex = LedsterShapes::hexagons[9];
            // for (int j = 0; j < hex.size(); j++)
            // {
            //     pixels[hex[j]] += params->getHighlightColor() * transition.getValue();
            // }
        }
    };

    class RadialGlitterFadePattern : public Pattern<RGBA>
    {
        Transition transition = Transition(
            200, Transition::none, 0,
            1000, Transition::none, 0);
        PixelMapPtr map;
        FadeDown fade = FadeDown(200);
        std::vector<float> normalizedRadii;
        //Timeline timeline = Timeline(1000);
        BeatWatcher watcher = BeatWatcher();
        Permute perm;

    public:
        RadialGlitterFadePattern(PixelMapPtr map)
        {
            this->map = map;
            this->name = "Radial glitter fade";
            std::transform(map->begin(), map->end(), std::back_inserter(normalizedRadii), [](PixelPosition pos) -> float
                           { return sqrt(pos.y * pos.y + pos.x * pos.x); });
            this->perm = Permute(map->size());
        }

        inline void Calculate(RGBA *pixels, int width, bool active, Params* params) override
        {
            if (!transition.Calculate(active))
                return;

            fade.duration = params->getIntensity(500,100);

            //timeline.FrameStart();
            //if (timeline.Happened(0))
            if (watcher.Triggered())
            {
                fade.reset();
                perm.permute();
            }

            float velocity = params->getVelocity(600,100);
            float trail = params->getIntensity(1,3);

            for (int i = 0; i < normalizedRadii.size(); i++)
            {
                fade.duration = perm.at[i] * trail; // + 100;
                pixels[i] += params->getSecondaryColor() * fade.getValue(normalizedRadii[i] * velocity);
            }
        }
    };

    class PixelGlitchPattern : public Pattern<RGBA>
    {
        Timeline timeline = Timeline(50);
        Permute perm = Permute(0);
        Transition transition = Transition(
            200, Transition::none, 0,
            1000, Transition::none, 0);

    public:
        PixelGlitchPattern()
        {
            this->name = "Pixel glitch";
        }

        inline void Calculate(RGBA *pixels, int width, bool active, Params* params) override
        {
            if (!transition.Calculate(active))
                return;

            timeline.FrameStart();
            perm.setSize(width);

            if (timeline.Happened(0))
                perm.permute();

            uint8_t val = timeline.GetTimelinePosition() < 25 ? 255 * transition.getValue() : 0;

            for (int index = 0; index < width / 2; index++)
                pixels[perm.at[index]] += params->getSecondaryColor() * val;
        }
    };

    class SquareGlitchPattern : public Pattern<RGBA>
    {
        //Timeline timeline = Timeline(50);
        Permute perm = Permute(256);
        Transition transition = Transition(
            200, Transition::none, 0,
            1000, Transition::none, 0);

        PixelMapPtr map;

    public:
        SquareGlitchPattern(PixelMapPtr map)
        {
            this->map = map;
            this->name = "Square glitch";
        }

        inline void Calculate(RGBA *pixels, int width, bool active, Params* params) override
        {
            if (!transition.Calculate(active))
                return;

            //timeline.FrameStart();

            //if (timeline.Happened(0))
                perm.permute();

            int threshold = params->getIntensity(width * 0.1, width * 0.5);
            int numSquares = params->getVariant(2,9);

            for (int index = 0; index < width; index++)
            {
                int xquantized = (map->x(index) + 1) * numSquares;
                int yquantized = (map->y(index) + 1) * numSquares;
                int square = xquantized + yquantized * numSquares;
                if (perm.at[square] > threshold / numSquares )
                    continue;
                pixels[index] += params->getHighlightColor() * transition.getValue();
            }
        }
    };

    template <class T>
    class ClivePattern : public Pattern<RGBA>
    {
        int numSegments;
        int averagePeriod;
        float precision;
        LFO<T> lfo;
        Permute perm;

    public:
        ClivePattern(int numSegments = 10, int averagePeriod = 1000, float precision = 1, float pulsewidth = 1)
        {
            this->numSegments = std::max(numSegments, 1);
            this->averagePeriod = averagePeriod;
            this->precision = precision;
            this->perm = Permute(numSegments);
            this->lfo.setDutyCycle(pulsewidth);
            this->name = "Clive";
        }

        inline void Calculate(RGBA *pixels, int width, bool active, Params* params) override
        {
            if (!active)
                return;

            for (int index = 0; index < width; index++)
            {
                int permutedQuantized = perm.at[index * numSegments / width] * width / numSegments;
                int interval = averagePeriod + permutedQuantized * (averagePeriod * precision) / width;
                pixels[index] += params->getSecondaryColor() * lfo.getValue(0, interval);
            }
        }
    };

    class KonamiFadePattern : public Pattern<RGBA>
    {
        Transition transition = Transition(
            200, Transition::none, 0,
            1000, Transition::none, 0);
        PixelMapPtr map;
        FadeDown fade[8] = {
            FadeDown(200),
            FadeDown(200),
            FadeDown(200),
            FadeDown(200),
            FadeDown(200),
            FadeDown(200),
            FadeDown(200),
            FadeDown(200)};
        const int interval = 500;
        Timeline timeline = Timeline(8 * interval);
        int8_t directionsx[8] = {-1, -1, 1, 1, 0, 0, 0, 0};
        int8_t directionsy[8] = {0, 0, 0, 0, 1, -1, 1, -1};

    public:
        KonamiFadePattern(PixelMapPtr map)
        {
            this->map = map;
            this->name = "Konami fade";
        }

        inline void Calculate(RGBA *pixels, int width, bool active, Params* params) override
        {
            if (!transition.Calculate(active))
                return;

            timeline.FrameStart();
            for (int i = 0; i < 8; i++)
            {
                if (timeline.Happened(i * interval))
                {
                    fade[i].reset();
                }
                fade[i].duration = params->getIntensity(500,100);
            }

            for (int i = 0; i < std::min(width, (int)map->size()); i++)
            {
                float cumulativeFadeValue = 0;
                for (int j = 0; j < 8; j++)
                {
                    cumulativeFadeValue += fade[j].getValue((((float)map->x(i) * directionsy[j] + map->y(i) * directionsx[j]) + 1.0) * 300);
                }

                pixels[i] += params->getHighlightColor() * cumulativeFadeValue * transition.getValue();
            }
        }
    };

    class RadialRainbowPattern : public Pattern<RGBA>
    {
        Transition transition = Transition(
            200, Transition::none, 0,
            1000, Transition::none, 0);
        PixelMapPtr map;
        std::vector<float> normalizedRadii;
        LFO<SawUp> lfo = LFO<SawUp>(1000);

    public:
        RadialRainbowPattern(PixelMapPtr map)
        {
            this->map = map;
            this->name = "Radial rainbow";
            std::transform(map->begin(), map->end(), std::back_inserter(normalizedRadii), [](PixelPosition pos) -> float
                           { return sqrt(pos.y * pos.y + pos.x * pos.x); });
        }

        inline void Calculate(RGBA *pixels, int width, bool active, Params* params) override
        {
            if (!transition.Calculate(active))
                return;

            lfo.setPeriod(params->getVelocity(4000,500));
            float scale = params->getIntensity(0.5,3);
            if (params->getVariant() < 0.5)
              scale *= -1;

            for (int i = 0; i < normalizedRadii.size(); i++)
            {
                float hue = normalizedRadii[i] * scale + lfo.getValue();
                hue -= std::floor(hue);
                pixels[i] += ((RGBA)Hue(hue * 255)) * transition.getValue();
            }
        }
    };


    class StrobePattern : public Pattern<RGBA>
    {
        // Timeline timeline = Timeline(100);

        // inline void Calculate(RGBA *pixels, int width, bool active, Params* params) override
        // {
        //     if (!active) return;

        //     timeline.SetDuration(params->getVelocity(400,100));

        //     timeline.FrameStart();
        //     RGBA color = timeline.GetTimelinePosition() < 40 ? params->getHighlightColor() : RGBA(0,0,0,255);

        //     for (int index = 0; index < width; index++)
        //         pixels[index] = color;
        // }

        int framecounter = 1;

    public:
        StrobePattern()
        {
            this->name = "Strobe";
        }

        inline void Calculate(RGBA *pixels, int width, bool active, Params* params) override
        {
            if (!active) return;

            framecounter--;

            RGBA color = RGBA(0,0,0,255);
            if (framecounter <= 1)
                color = params->getPrimaryColor();

            if (framecounter == 0)
                framecounter = 5; //params->getVelocity(40,4);

            for (int index = 0; index < width; index++)
                pixels[index] = color;
        }
    };

    class FlashesPattern : public Pattern<RGBA>
    {
        FadeDown fade = FadeDown(2400);
        BeatWatcher watcher = BeatWatcher();

    public:
        FlashesPattern()
        {
            this->name = "Flashes";
        }

        inline void Calculate(RGBA *pixels, int width, bool active, Params* params) override
        {
            if (!active) return;
            fade.duration = params->getVelocity(1500,100);

            if (watcher.Triggered())
                fade.reset();

            RGBA color;
            float val = fade.getValue();
            if (val >= 0.5)
                color = params->getSecondaryColor() + RGBA(255,255,255,255) * ((val - 0.5)*2);
            else 
                color = params->getSecondaryColor() * ((val - 0.5)*2); 

            for (int index = 0; index < width; index++)
                pixels[index] = color;
        }
    };

    class RibbenFlashPattern : public Pattern<RGBA>
    {
        const int numSegments = 36;
        const int segmentSize = 10;
        Permute perm = Permute(36);
        BeatWatcher watcher = BeatWatcher();
        FadeDown fade = FadeDown(2400);

    public:
        RibbenFlashPattern(int dummy = 0)
        {
            this->name = "Ribben flash";
        }

        inline void Calculate(RGBA *pixels, int width, bool active, Params* params) override
        {
            if (!active)
                return;

            if (watcher.Triggered()) {
                perm.permute();
                fade.reset();
            }

            fade.duration = params->getVelocity(2500,100);

            int numVisible = params->getIntensity(1,numSegments);

            for (int ribbe = 0; ribbe < numVisible; ribbe++)
            {
                RGBA col = params->getHighlightColor() * fade.getValue();
                for (int j = 0; j < segmentSize; j++)
                {
                    pixels[LedsterShapes::ribben[perm.at[ribbe]][j]] += col;
                }
            }
        }
    };

    class DoorPattern : public Pattern<RGBA>
    {
        PixelMapPtr map;
        Transition transition = Transition(
            1000, Transition::none, 0,
            1000, Transition::none, 0);

    public:
        DoorPattern(PixelMapPtr map, int period = 1000)
        {
            this->map = map;
            this->name = "Door";
        }

        inline void Calculate(RGBA *pixels, int width, bool active, Params* params) override
        {
            if (!transition.Calculate(active))
                return;

            for (int index = 0; index < 271; index++)
            {
                auto col = 2*abs(map->y(index)) < (transition.getValue()) ? RGBA(0,0,0,255) : RGBA(0,0,0,0);
                pixels[index] += col ;
            }

        }
    };

    class RadialFadePattern2 : public Pattern<RGBA>
    {
        Transition transition = Transition(
            200, Transition::none, 0,
            1000, Transition::none, 0);
        PixelMapPtr map;
        FadeDown fade = FadeDown(200);
        std::vector<float> normalizedRadii;
        Timeline interval = Timeline(500);

    public:
        RadialFadePattern2(PixelMapPtr map)
        {
            this->map = map;
            this->name = "Radial fade 2";
            std::transform(map->begin(), map->end(), std::back_inserter(normalizedRadii), [](PixelPosition pos) -> float
                           { return sqrt(pos.y * pos.y + pos.x * pos.x); });
        }

        inline void Calculate(RGBA *pixels, int width, bool active, Params* params) override
        {
            fade.duration = params->getIntensity(500,120);
            int velocity = params->getVelocity(500,50);
            interval.SetDuration(params->getVariant(500,2000));

            if (!transition.Calculate(active))
                return;

            interval.FrameStart();
            if (interval.Happened(0))
            {
                fade.reset();
            }

            for (int i = 0; i < normalizedRadii.size(); i++)
            {
                pixels[i] += params->getPrimaryColor() * fade.getValue((1.-normalizedRadii[i]) * velocity) * transition.getValue();
            }
        }
    };




class SinChase : public Pattern<RGBA>
{
    Transition transition;
    LFOTempo<NegativeCosFast> lfo;

public:
    SinChase()
    {
        this->name = "Sin chase";
    }

    inline void Calculate(RGBA *pixels, int width, bool active, Params *params) override
    {
        if (!transition.Calculate(active))
            return;

        lfo.setDutyCycle(params->getSize(0.06, 1));
        int amount = params->getAmount(1, 19.99);

        for (int i = 0; i < width; i++)
        {
            pixels[i] = params->getPrimaryColor() * lfo.getValue(amount * float(i) / width) * transition.getValue();
        }
    }
};

class RadialGradient: public Pattern<RGBA>
{
    Transition transition;
    PixelMap::PolarPtr map;   
public:
    RadialGradient(PixelMap::PolarPtr map)
    {
        this->map = map;
        this->name = "Radial gradient";
    }

    inline void Calculate(RGBA *pixels, int width, bool active, Params *params) override
    {
        if (!transition.Calculate(active))
            return;

        for (int index = 0; index < std::min(width, (int)map->size()); index++)
        {
            RGBA color = params->getGradient((1.-map->r(index)) * 255);
            pixels[index] = color * transition.getValue();
        }
    }
};

class LinearGradient: public Pattern<RGBA>
{
    Transition transition;
    PixelMapPtr map;   
public:
    LinearGradient(PixelMapPtr map)
    {
        this->map = map;
        this->name = "Linear gradient";
    }

    inline void Calculate(RGBA *pixels, int width, bool active, Params *params) override
    {
        if (!transition.Calculate(active))
            return;

        for (int index = 0; index < std::min(width, (int)map->size()); index++)
        {
            RGBA color = params->getGradient(Utils::rescale_c(map->y(index),0,255,-0.25,0.25));
            pixels[index] = color * transition.getValue();
        }
    }
};

class SawChasePattern : public Pattern<RGBA>
{
    Transition transition;
    LFO<SoftSawDown> lfo;

public:
    SawChasePattern()
    {
        this->name = "Saw chase";
    }

    inline void Calculate(RGBA *pixels, int width, bool active, Params *params) override
    {
        if (!transition.Calculate(active))
            return;

        lfo.setDutyCycle(params->getSize(0.1, 0.5));
        lfo.setPeriod(params->getVelocity(4000, 500));
        int amount = int(params->getAmount(1, 10))*5;

        for (int i = 0; i < width; i++)
        {
            float phase = ((float)i / width) * amount;
            pixels[i] = params->getSecondaryColor() * lfo.getValue(phase) * transition.getValue();
        }
    }
};

class OnLetterChaseCenterPattern : public Pattern<RGBA>
{
    Transition transition;
    FadeDown fade[6];
    int currentLetter = 0;
    BeatWatcher watcher;
    PixelMapPtr map;

public:
    OnLetterChaseCenterPattern(PixelMapPtr map)
    {
        this->map = map;
        this->name = "On petal chase center";
    }

    inline void Calculate(RGBA *pixels, int width, bool active, Params *params) override
    {
        if (!transition.Calculate(active))
            return;

        if (watcher.Triggered()){
            currentLetter = (currentLetter + 1) % 6;
            fade[currentLetter].reset();
        }

        float velocity = params->getVelocity(1000, 100);
        float size = params->getSize(0.1, 1);

        for (int i = 0; i < 6; i++){
            fade[i].setDuration(velocity * size);
        }

        for (int petal = 0; petal < 6; petal++)
        {
            for (int index : LedsterShapes::petals[petal])
                if (index < width && index < map->size())
                    pixels[index] += params->getPrimaryColor() * fade[petal].getValue(abs(Utils::rescale(map->y(index), -velocity, velocity, 0.25, -0.25))) * transition.getValue();
        }
    }
};

class OnLetterChaseUpPattern : public Pattern<RGBA>
{
    Transition transition;
    FadeDown fade[6];
    int currentLetter = 0;
    BeatWatcher watcher;
    PixelMapPtr map;

public:
    OnLetterChaseUpPattern(PixelMapPtr map)
    {
        this->map = map;
        this->name = "On petal chase up";
    }

    inline void Calculate(RGBA *pixels, int width, bool active, Params *params) override
    {
        if (!transition.Calculate(active))
            return;

        if (watcher.Triggered()){
            currentLetter = (currentLetter + 1) % 6;
            fade[currentLetter].reset();
        }

        float velocity = params->getVelocity(1000, 100);
        float size = params->getSize(0.1, 1);

        for (int i = 0; i < 6; i++){
            fade[i].setDuration(velocity * size);
        }

        for (int petal = 0; petal < 6; petal++)
        {
            for (int index : LedsterShapes::petals[petal])
                if (index < width && index < map->size())
                    pixels[index] += params->getPrimaryColor() * fade[petal].getValue(Utils::rescale(map->y(index), 0, velocity, 0.25, -0.25)) * transition.getValue();
        }
    }
};

class PulseRing : public Pattern<RGBA>
{
public:
    FadeDown fade;
    BeatWatcher watcher;
    PixelMapPtr map;

    PulseRing(PixelMapPtr map)
    {
        this->name = "Pulse Ring";
        this->map = map;
    }

    inline void Calculate(RGBA *pixels, int width, bool active, Params *params) override
    {
        if (!active)
            return;

        if (watcher.Triggered())
            fade.reset();

        float radius = 1.0f - fade.getValue();

        for (int i = 0; i < std::min(width, (int)map->size()); i++)
        {
            float x = map->x(i);
            float y = map->y(i);
            float dist = std::sqrt(x * x + y * y);
            float diff = std::abs(dist - radius);
            float brightness = std::max(0.0f, 1.0f - diff * 5.0f);
            pixels[i] = params->getGradient(dist) * (brightness * fade.getValue());
        }
    }
};

class TriangleBurst : public Pattern<RGBA>
{
    PixelMapPtr map;
    Transition transition;
    BeatWatcher watcher;
    FadeDown fade = FadeDown(900);
    LFO<SawUp> rotationLfo;

    inline float cross(float px, float py, float ax, float ay, float bx, float by)
    {
        return (bx - ax) * (py - ay) - (by - ay) * (px - ax);
    }

    inline bool inTriangle(float px, float py, float x0, float y0, float x1, float y1, float x2, float y2)
    {
        float d1 = cross(px, py, x0, y0, x1, y1);
        float d2 = cross(px, py, x1, y1, x2, y2);
        float d3 = cross(px, py, x2, y2, x0, y0);
        return !((d1 < 0 || d2 < 0 || d3 < 0) && (d1 > 0 || d2 > 0 || d3 > 0));
    }

public:
    TriangleBurst(PixelMapPtr map)
    {
        this->name = "Triangle Burst";
        this->map = map;
        rotationLfo.setPeriod(3000);
    }

    inline void Calculate(RGBA *pixels, int width, bool active, Params *params) override
    {
        if (!transition.Calculate(active))
            return;

        if (watcher.Triggered())
            fade.reset();

        float growth = (1.0f - fade.getValue()) * 1.4f;
        if (growth < 0.001f)
            return;

        float angle = rotationLfo.getPhase() * 6.28318f;
        float x0 = growth * cosf(angle);
        float y0 = growth * sinf(angle);
        float x1 = growth * cosf(angle + 2.09440f);
        float y1 = growth * sinf(angle + 2.09440f);
        float x2 = growth * cosf(angle + 4.18879f);
        float y2 = growth * sinf(angle + 4.18879f);

        for (int i = 0; i < std::min(width, (int)map->size()); i++)
        {
            float px = map->x(i);
            float py = map->y(i);
            if (inTriangle(px, py, x0, y0, x1, y1, x2, y2))
            {
                float dist = sqrtf(px * px + py * py);
                pixels[i] = params->getGradient(dist / growth) * transition.getValue();
            }
        }
    }
};


class RotatingTriangle : public Pattern<RGBA>
{
    Transition transition;
    BeatWatcher watcher;
    LFO<SawUp> rotateLfo;
    PixelMapPtr map;
    float size = 0.0f;
    int lastTimestamp = 0;

public:
    RotatingTriangle(PixelMapPtr map)
    {
        this->name = "Rotating Triangle";
        this->map = map;
        rotateLfo.setPeriod(6000);
    }

    inline void Calculate(RGBA *pixels, int width, bool active, Params *params) override
    {
        if (!transition.Calculate(active))
            return;

        if (watcher.Triggered())
            size = 0.0f;

        int now = Utils::millis();
        float dt = (now - lastTimestamp) / 1000.0f;
        lastTimestamp = now;
        size = std::min(size + dt * 0.9f, 2.0f);

        float angle = rotateLfo.getValue() * 2.0f * M_PI;
        float outlineWidth = 0.04f;

        float cosA = cosf(angle);
        float sinA = sinf(angle);

        float v0x = cosA * 0.0f        - sinA *  size;
        float v0y = sinA * 0.0f        + cosA *  size;
        float v1x = cosA * ( size * sqrtf(3.0f) * 0.5f) - sinA * (-size * 0.5f);
        float v1y = sinA * ( size * sqrtf(3.0f) * 0.5f) + cosA * (-size * 0.5f);
        float v2x = cosA * (-size * sqrtf(3.0f) * 0.5f) - sinA * (-size * 0.5f);
        float v2y = sinA * (-size * sqrtf(3.0f) * 0.5f) + cosA * (-size * 0.5f);

        for (int i = 0; i < std::min(width, (int)map->size()); i++)
        {
            float x = map->x(i);
            float y = map->y(i);

            auto edgeDist = [](float px, float py, float ax, float ay, float bx, float by) -> float {
                float dx = bx - ax, dy = by - ay;
                float len = sqrtf(dx*dx + dy*dy);
                if (len < 1e-6f) return 1e6f;
                float nx = -dy / len, ny = dx / len;
                float d = (px - ax) * nx + (py - ay) * ny;
                float t = ((px - ax) * dx + (py - ay) * dy) / (len * len);
                t = std::max(0.0f, std::min(1.0f, t));
                float cx = ax + t * dx - px;
                float cy = ay + t * dy - py;
                return sqrtf(cx*cx + cy*cy);
            };

            float d0 = edgeDist(x, y, v0x, v0y, v1x, v1y);
            float d1 = edgeDist(x, y, v1x, v1y, v2x, v2y);
            float d2 = edgeDist(x, y, v2x, v2y, v0x, v0y);

            float minDist = std::min({d0, d1, d2});
            float onEdge = std::max(0.0f, 1.0f - minDist / outlineWidth);

            if (onEdge > 0.0f)
                pixels[i] = params->getPrimaryColor() * (onEdge * transition.getValue());
        }
    }
};


class ExpandingTriangle : public Pattern<RGBA>
{
    Transition transition;
    FadeDown resetFade = FadeDown(150, WaitAtEnd);
    LFO<SinFast> growLfo;
    LFO<SawUp> rotateLfo;
    BeatWatcher watcher;
    int beatCount = 0;
    float growPhase = 0.0f;

public:
    ExpandingTriangle(PixelMapPtr map)
    {
        this->name = "Expanding Triangle";
        this->map = map;
        rotateLfo.setPeriod(8000);
        growLfo.setPeriod(1);
    }

    PixelMapPtr map;

    inline void Calculate(RGBA *pixels, int width, bool active, Params *params) override
    {
        if (!transition.Calculate(active))
            return;

        if (watcher.Triggered())
        {
            beatCount = (beatCount + 1) % 2;
            if (beatCount == 0)
            {
                resetFade.reset();
            }
        }

        float fadeOut = resetFade.getValue();
        bool inReset = fadeOut > 0.001f;

        float rawGrow = rotateLfo.getPhase();

        if (inReset)
            growPhase = 0.0f;

        float grow;
        if (beatCount == 1)
            grow = Utils::rescale(rotateLfo.getPhase(), 0.0f, 1.0f, 0.0f, 1.0f);
        else
            grow = growPhase;

        if (!inReset && beatCount == 0)
            grow = 1.0f;

        float rotation = rotateLfo.getValue() * 2.0f * M_PI;
        float maxRadius = 1.0f;
        float outlineWidth = 0.05f;

        for (int i = 0; i < std::min(width, (int)map->size()); i++)
        {
            float x = map->x(i);
            float y = map->y(i);

            float cx = x * cos(-rotation) - y * sin(-rotation);
            float cy = x * sin(-rotation) + y * cos(-rotation);

            float triangleRadius = grow * maxRadius;

            if (triangleRadius < 0.001f)
                continue;

            float dist = triangleEdgeDist(cx, cy, triangleRadius);

            float alpha = 0.0f;
            if (dist >= 0.0f && dist <= outlineWidth)
            {
                alpha = 1.0f - (dist / outlineWidth);
                alpha = alpha * alpha;
            }

            if (alpha < 0.001f)
                continue;

            float visibility = transition.getValue();
            if (inReset)
                visibility *= (1.0f - fadeOut);

            pixels[i] += params->getSecondaryColor() * (alpha * visibility);
        }
    }

private:
    inline float triangleEdgeDist(float x, float y, float radius)
    {
        const float angleOffset = -M_PI / 2.0f;
        float minEdgeDist = 1e9f;

        for (int v = 0; v < 3; v++)
        {
            float a0 = angleOffset + v * (2.0f * M_PI / 3.0f);
            float a1 = angleOffset + (v + 1) * (2.0f * M_PI / 3.0f);

            float x0 = cos(a0) * radius;
            float y0 = sin(a0) * radius;
            float x1 = cos(a1) * radius;
            float y1 = sin(a1) * radius;

            float edx = x1 - x0;
            float edy = y1 - y0;
            float len2 = edx * edx + edy * edy;
            float t = ((x - x0) * edx + (y - y0) * edy) / len2;
            t = std::max(0.0f, std::min(1.0f, t));
            float px = x0 + t * edx;
            float py = y0 + t * edy;
            float d = sqrt((x - px) * (x - px) + (y - py) * (y - py));
            if (d < minEdgeDist)
                minEdgeDist = d;
        }

        return minEdgeDist - 0.001f;
    }
};


class ExpandingTriangle2 : public Pattern<RGBA>
{
    Transition transition;
    FadeDown resetFade = FadeDown(150, WaitAtEnd);
    LFOTempo<SawUp> growLfo;
    LFO<SawUp> rotateLfo;
    float lastPhase = 0.0f;

public:
    ExpandingTriangle2(PixelMapPtr map)
    {
        this->name = "Expanding Triangle";
        this->map = map;
        growLfo.setPeriod(2);
        rotateLfo.setPeriod(8000);
    }

    PixelMapPtr map;

    inline void Calculate(RGBA *pixels, int width, bool active, Params *params) override
    {
        if (!transition.Calculate(active))
            return;

        float phase = growLfo.getPhase();

        if (phase < lastPhase)
            resetFade.reset();

        lastPhase = phase;

        float grow = phase;
        float fadeOut = resetFade.getValue();
        float rotation = rotateLfo.getValue() * 2.0f * M_PI;
        float maxRadius = 1.0f;
        float outlineWidth = 0.05f;

        for (int i = 0; i < std::min(width, (int)map->size()); i++)
        {
            float x = map->x(i);
            float y = map->y(i);

            float cx = x * cos(-rotation) - y * sin(-rotation);
            float cy = x * sin(-rotation) + y * cos(-rotation);

            float triangleRadius = grow * maxRadius;

            if (triangleRadius < 0.001f)
                continue;

            float dist = triangleEdgeDist(cx, cy, triangleRadius);

            float alpha = 0.0f;
            if (dist >= 0.0f && dist <= outlineWidth)
            {
                alpha = 1.0f - (dist / outlineWidth);
                alpha = alpha * alpha;
            }

            if (alpha < 0.001f)
                continue;

            float visibility = transition.getValue() * (1.0f - fadeOut);
            pixels[i] += params->getSecondaryColor() * (alpha * visibility);
        }
    }

private:
    inline float triangleEdgeDist(float x, float y, float radius)
    {
        const float angleOffset = -M_PI / 2.0f;
        float minEdgeDist = 1e9f;

        for (int v = 0; v < 3; v++)
        {
            float a0 = angleOffset + v * (2.0f * M_PI / 3.0f);
            float a1 = angleOffset + (v + 1) * (2.0f * M_PI / 3.0f);

            float x0 = cos(a0) * radius;
            float y0 = sin(a0) * radius;
            float x1 = cos(a1) * radius;
            float y1 = sin(a1) * radius;

            float edx = x1 - x0;
            float edy = y1 - y0;
            float len2 = edx * edx + edy * edy;
            float t = ((x - x0) * edx + (y - y0) * edy) / len2;
            t = std::max(0.0f, std::min(1.0f, t));
            float px = x0 + t * edx;
            float py = y0 + t * edy;
            float d = sqrt((x - px) * (x - px) + (y - py) * (y - py));
            if (d < minEdgeDist)
                minEdgeDist = d;
        }

        return minEdgeDist - 0.001f;
    }
};

class TrianglePulse : public Pattern<RGBA>
{
    PixelMapPtr map;
    Transition transition;
    LFO<SawUp> rotationLfo;
    LFOTempo<SawUp> growLfo;

    float distToTriangleEdge(float px, float py, float radius, float angle)
    {
        float cos120 = -0.5f;
        float sin120 = 0.866025f;

        float vx[3], vy[3];
        for (int j = 0; j < 3; j++)
        {
            float a = angle + j * 2.0944f;
            vx[j] = radius * cosf(a);
            vy[j] = radius * sinf(a);
        }

        float minDist = 1e9f;
        for (int j = 0; j < 3; j++)
        {
            int k = (j + 1) % 3;
            float ex = vx[k] - vx[j];
            float ey = vy[k] - vy[j];
            float dx = px - vx[j];
            float dy = py - vy[j];
            float len2 = ex * ex + ey * ey;
            float t = (dx * ex + dy * ey) / len2;
            t = std::max(0.0f, std::min(1.0f, t));
            float closestX = vx[j] + t * ex;
            float closestY = vy[j] + t * ey;
            float dist = sqrtf((px - closestX) * (px - closestX) + (py - closestY) * (py - closestY));
            if (dist < minDist)
                minDist = dist;
        }
        return minDist;
    }

public:
    TrianglePulse(PixelMapPtr map)
    {
        this->name = "Triangle pulse";
        this->map = map;
        rotationLfo.setPeriod(4000);
        growLfo.setPeriod(2);
    }

    inline void Calculate(RGBA *pixels, int width, bool active, Params *params) override
    {
        if (!transition.Calculate(active))
            return;

        float angle = rotationLfo.getPhase() * 2.0f * M_PI;
        float growPhase = growLfo.getPhase();
        float maxRadius = 1.0f;
        float radius = growPhase * maxRadius;
        float thickness = 0.08f;

        for (int i = 0; i < std::min(width, (int)map->size()); i++)
        {
            float px = map->x(i);
            float py = map->y(i);

            if (radius < 0.01f)
            {
                pixels[i] = RGBA(0, 0, 0, 0);
                continue;
            }

            float dist = distToTriangleEdge(px, py, radius, angle);
            float brightness = 1.0f - std::min(dist / thickness, 1.0f);
            brightness = brightness * brightness;

            pixels[i] = params->getSecondaryColor() * (brightness * transition.getValue());
        }
    }
};

class TriangleOutlineGrow : public Pattern<RGBA>
{
    PixelMap::PolarPtr map;
    Transition transition = Transition(200, 1000);
    LFO<SawUp> rotationLfo;
    BeatWatcher watcher;
    FadeUp growFade = FadeUp(1000);

public:
    TriangleOutlineGrow(PixelMap::PolarPtr map)
    {
        this->map = map;
        this->name = "Triangle outline grow";
    }

    inline void Calculate(RGBA *pixels, int width, bool active, Params *params) override
    {
        if (!transition.Calculate(active))
            return;

        rotationLfo.setPeriod(params->getVelocity(8000, 1000));
        float lineThickness = params->getSize(0.15f, 0.03f);

        if (watcher.Triggered(2))
            growFade.reset();

        float growPhase = growFade.getValue();
        float minRadius = 0.05f;
        float maxRadius = 1.0f;
        float currentRadius = minRadius + (maxRadius - minRadius) * growPhase;

        float rotationAngle = rotationLfo.getPhase() * 2.0f * M_PI;

        for (int i = 0; i < std::min(width, (int)map->size()); i++)
        {
            float r = map->r(i);
            float a = map->th(i);

            float adjustedAngle = a - rotationAngle;
            while (adjustedAngle < 0) adjustedAngle += 2.0f * M_PI;
            while (adjustedAngle >= 2.0f * M_PI) adjustedAngle -= 2.0f * M_PI;

            float triAngle = fmod(adjustedAngle, 2.0f * M_PI / 3.0f) - M_PI / 3.0f;

            float edgeRadius = currentRadius * cos(M_PI / 3.0f) / cos(triAngle);

            float dist = fabs(r - edgeRadius);

            if (r <= edgeRadius + lineThickness && dist < lineThickness)
            {
                float brightness = 1.0f - (dist / lineThickness);
                pixels[i] = params->getSecondaryColor() * brightness * transition.getValue();
            }
        }
    }
};

class LetterStrobeFlash : public Pattern<RGBA>
{
    Transition transition;
    BeatWatcher watcher;
    FadeDown fade = FadeDown(500);
    int currentLetter = 0;
    int framecounter = 0;

public:
    LetterStrobeFlash()
    {
        this->name = "Petal Strobe Flash";
    }

    inline void Calculate(RGBA *pixels, int width, bool active, Params *params) override
    {
        if (!transition.Calculate(active))
            return;

        int numLetters = 6;
        int strobeRate = params->getVelocity(6, 2);
        fade.setDuration(params->getSize(800, 150));

        if (watcher.Triggered())
        {
            currentLetter = (currentLetter + 1) % numLetters;
            fade.reset();
            framecounter = 0;
        }

        framecounter++;

        bool strobeOn = (framecounter % strobeRate) < (strobeRate / 2 + 1);

        float fadeVal = fade.getValue();

        if (fadeVal <= 0.01f)
            return;

        RGBA color = params->getSecondaryColor();

        for (int index : LedsterShapes::petals[currentLetter])
        {
            if (strobeOn && index < width)
                pixels[index] = color * fadeVal * transition.getValue();
        }
    }
};

class CosmicJellyfish : public Pattern<RGBA>
{
    Transition transition = Transition(800, 2000);
    PixelMap::PolarPtr map;
    LFO<SinFast> breathLfo;
    LFO<SawDown> tentacleLfo;
    LFO<SinFast> wobbleLfo;
    FadeDown pulse = FadeDown(1200);
    BeatWatcher watcher;

public:
    CosmicJellyfish(PixelMap::PolarPtr map)
    {
        this->map = map;
        this->name = "Cosmic Jellyfish";
    }

    inline void Calculate(RGBA *pixels, int width, bool active, Params *params) override
    {
        if (!transition.Calculate(active))
            return;

        float velocity = params->getVelocity(8000, 1500);
        float size = params->getSize(0.9, 0.3);
        float amount = params->getAmount(3, 12);
        float variant = params->getVariant();
        float offset = params->getOffset(0.0, 0.5);
        float intensity = params->getIntensity(0.3, 1.0);

        breathLfo.setPeriod(velocity);
        tentacleLfo.setPeriod(velocity * 0.7);
        wobbleLfo.setPeriod(velocity * 1.3);

        if (watcher.Triggered())
            pulse.reset();

        pulse.setDuration(velocity * 0.8);

        for (int i = 0; i < std::min(width, (int)map->size()); i++)
        {
            float r = map->r(i);
            float th = map->th(i);

            float normalizedAngle = th / (2.0f * M_PI);

            float tentacleWave = tentacleLfo.getValue(normalizedAngle * amount + offset);
            float wobble = wobbleLfo.getValue(normalizedAngle * 2.0f + 0.3f) * 0.15f * variant;

            float bodyRadius = size * (0.6f + 0.4f * breathLfo.getValue());
            float bodyEdge = bodyRadius + wobble;

            float brightness = 0.0f;

            if (r < bodyEdge * 0.5f)
            {
                float coreDist = r / (bodyEdge * 0.5f);
                brightness = 1.0f - coreDist * 0.3f;
                brightness += pulse.getValue() * 0.5f * (1.0f - coreDist);
                RGBA color = params->getHighlightColor() * brightness * intensity * transition.getValue();
                pixels[i] = color;
                continue;
            }
            else if (r < bodyEdge)
            {
                float shellPos = (r - bodyEdge * 0.5f) / (bodyEdge * 0.5f);
                brightness = (1.0f - shellPos * shellPos) * 0.8f;
                brightness += pulse.getValue() * 0.3f * (1.0f - shellPos);
                RGBA color = params->getGradient(shellPos) * brightness * intensity * transition.getValue();
                pixels[i] = color;
                continue;
            }

            float tentacleReach = bodyEdge + (1.0f - bodyEdge) * tentacleWave;
            if (r < tentacleReach && r >= bodyEdge)
            {
                float tentacleFalloff = (r - bodyEdge) / (tentacleReach - bodyEdge + 0.001f);
                brightness = (1.0f - tentacleFalloff) * 0.6f;

                float flicker = breathLfo.getValue(normalizedAngle * amount * 2.0f + r * 3.0f);
                brightness *= 0.5f + 0.5f * flicker;

                brightness += pulse.getValue() * 0.2f * (1.0f - tentacleFalloff);

                RGBA color = params->getGradient(tentacleFalloff * 0.7f + 0.3f) * brightness * intensity * transition.getValue();
                pixels[i] = color;
            }
        }
    }
};
    class MementoSnakePattern : public Pattern<RGBA>
    {
        Transition transition = Transition(
            200, Transition::none, 0,
            1000, Transition::none, 0);
        LFO<SawDown> lfo = LFO<SawDown>(2000);

    public:
        public:
        MementoSnakePattern(){
            this->name = "Snake";
        }


        inline void Calculate(RGBA *pixels, int width, bool active, Params *params) override
        {
            lfo.setPeriod(5000 /*params->getVelocity(10000, 500)*/);
            lfo.setDutyCycle(0.4 /*params->getSize(0.33, 1)*/);
            int amount = 5; //params->getAmount() * 7 + 1;

            if (!transition.Calculate(active))
                return;

            for (int i = 0; i < LedsterShapes::snake.size(); i++)
            {
                float lfoVal = lfo.getValue((float)i / LedsterShapes::snake.size() * amount);
                pixels[LedsterShapes::snake[i]] += params->getGradient(255 * lfoVal) * lfoVal * transition.getValue();
            }
        }
    };

    class XY : public Pattern<RGBA>
    {
        Transition transition = Transition(
            200, Transition::none, 0,
            1000, Transition::none, 0);
        PixelMapPtr map;
        LFO<Sin> lfoX = LFO<Sin>(2000);
        LFO<Sin> lfoY = LFO<Sin>(2000);

    public:
        XY(PixelMapPtr map)
        {
            this->map = map;
            this->name="XY";
        }

        inline void Calculate(RGBA *pixels, int width, bool active, Params *params) override
        {
            if (!transition.Calculate(active))
                return;
 
            auto col = params->getSecondaryColor() * transition.getValue();
            float size = 0.03; //params->getSize(0.01,0.03);
            lfoX.setPeriod(10000 /*params->getVelocity(4*20000,2000)*/);
            lfoY.setPeriod(13000 /*params->getVelocity(4*14000,1400)*/);

            for (int index = 0; index < std::min(width, (int)map->size()); index++)
            {
                if (map->y(index) < 0.44)
                    continue;

                float x_norm = (map->x(index)/0.7+1)/2;
                float y_norm = (map->y(index)/0.6+1)/2;

                float dim = std::max(
                    softEdge(abs(x_norm - lfoX.getValue()), size),
                    softEdge(abs(y_norm - lfoY.getValue()), size)
                );

                pixels[index] = col * dim;
            }
        }
    };

    class MementoPetalRotatePattern : public Pattern<RGBA>
    {
        Transition transition = Transition(
            200, Transition::none, 0,
            1000, Transition::none, 0);
        LFO<SawDown> lfo = LFO<SawDown>(600);

    public:
        MementoPetalRotatePattern(){
            this->name = "Petal Rotate";
        }

        inline void Calculate(RGBA *pixels, int width, bool active, Params* params) override
        {
            if (!transition.Calculate(active))
                return;

            lfo.setPeriod(params->getVelocity(4000,400));
            float phase = 0; // params->getOffset(0,45);

            //auto col = params->getPrimaryColor() * transition.getValue();
            int petalIndex=0;
            for (auto petal : LedsterShapes::petals)
            {
                for (int j = 0; j < 45; j++)
                {
                    //auto col = params->getGradient(255 * j / 45);
                    float lfoVal = lfo.getValue((((float)j) + phase * petalIndex/6)/45.);
                    auto col = params->getGradient(255 * lfoVal);
                    pixels[petal[j]] += col * lfoVal * transition.getValue();
                }
                petalIndex++;
            }
        }
    };

    class Lighthouse : public Pattern<RGBA>
    {
        Transition transition = Transition(
            200, Transition::none, 0,
            1000, Transition::none, 0);
        LFO<Glow> lfo;
        PixelMap::PolarPtr map;

    public:
        Lighthouse(PixelMap::PolarPtr map)
        {
            this->map = map;
            this->name = "Lighthouse";
        }

        inline void Calculate(RGBA *pixels, int width, bool active, Params *params) override
        {
            if (!transition.Calculate(active))
                return;

            lfo.setPeriod(params->getVelocity(5000, 500));
            lfo.setDutyCycle(params->getSize(0.06, 0.5));

            for (int index = 0; index < std::min(width, (int)map->size()); index++)
            {
                RGBA color = params->getSecondaryColor();
                // RGBA color = params->getGradient(fromTop(map->z(index))*255);
                pixels[index] = color * lfo.getValue(-2 * around(map->th(index))) * Utils::rescale(map->r(index),0.5,1,0.4,1) * transition.getValue();
                // pixels[index] = color * lfo.getValue(fromTop(map->z(index))) * transition.getValue();
            }
        }
    };

    class SnowflakePatternLedster : public Pattern<RGBA>
    {
        Transition transition = Transition(
            200, Transition::none, 0,
            1000, Transition::none, 0);

    public:
        SnowflakePatternLedster()
        {
            this->name = "Snowflake";
        }

        inline void Calculate(RGBA *pixels, int width, bool active, Params *params) override
        {
            if (!transition.Calculate(active))
                return;

            auto col = params->getPrimaryColor() * transition.getValue();
            for (auto petal : LedsterShapes::petals)
            {
                for (int j = 0; j < 45; j++)
                {
                    float dist = 1 - abs((float)j - 9 + 5 - 45. / 2) / 10;
                    pixels[petal[j]] += col * dist;
                }
            }

            auto hex = LedsterShapes::hexagons[9];
            for (int j = 0; j < hex.size(); j++)
            {
                float dist = abs(float(j % (hex.size() / 6)) - (hex.size() / 12) - 0.5) / 4;
                pixels[hex[j]] += col * dist;
            }

            hex = LedsterShapes::hexagons[3];
            for (int j = 0; j < hex.size(); j++)
            {
                float dist = abs(float(j % (hex.size() / 6)) - (hex.size() / 12) - 0.5) / 2;
                pixels[hex[j]] += col * dist;
            }
        }
    };

    class PetalChase : public Pattern<RGBA>
    {
        Transition transition = Transition(
            200, Transition::none, 0,
            1000, Transition::none, 0);
        PixelMap::PolarPtr map;
        LFO<SoftSawDown> lfo1;

    public:
        PetalChase(PixelMap::PolarPtr map)
        {
            this->map = map;
            this->name = "Petal chase";
        }

        inline void Calculate(RGBA *pixels, int width, bool active, Params *params) override
        {
            if (!transition.Calculate(active))
                return;

            int amount1 =7; //10; //7; //params->getAmount(1, 12);
            lfo1.setPeriod(params->getVelocity(5000, 500));
            lfo1.setDutyCycle(params->getSize(0.06, 0.5));
            lfo1.setSoftEdgeWidth(0.1);

            for (int index = 0; index < std::min(width, (int)map->size()); index++)
            {
                if (map->r(index) < 0.35)
                    continue;

                float lfoVal1 = lfo1.getValue(-amount1 * around(map->th(index)));
                RGBA color1 = params->getGradient(lfoVal1 * 255);

                pixels[index] = color1 * lfoVal1 * transition.getValue();
            }
        }
    };

    template <class T>
    class MementoRibbenClivePattern : public Pattern<RGBA>
    {
        Transition transition;
        int averagePeriod=10000;
        float precision=1;
        LFO<T> lfo = LFO<T>();
        Permute perm;

    public:
        MementoRibbenClivePattern(int averagePeriod = 10000, float precision = 1, float pulsewidth = 0.025)
        {
            this->averagePeriod = averagePeriod;
            this->precision = precision;
            this->lfo.setDutyCycle(pulsewidth);
            this->name = "Ribben clive";
        }

        inline void Calculate(RGBA *pixels, int width, bool active, Params *params) override
        {
            if (!transition.Calculate(active))
                return;

            const int segmentSize = 10;
            const int numSegments = 36;
            perm.setSize(numSegments);

            lfo.setDutyCycle(params->getAmount(0.1, 0.5));
            //lfo.setPeriod(params->getVelocity(10000,500));

            for (int segment = 0; segment < numSegments; segment++)
            {
                // int randomSegment = perm.at[segment];
                // RGBA col = params->getPrimaryColor() * lfo.getValue(float(randomSegment)/numSegments);
                int interval = averagePeriod + perm.at[segment] * (averagePeriod * precision) / numSegments;
                RGBA col = params->getPrimaryColor() * lfo.getValue(0, interval) * transition.getValue();
                for (int j = 0; j < segmentSize; j++)
                    if (LedsterShapes::ribben[segment][j] < width)
                        pixels[LedsterShapes::ribben[segment][j]] += col;
            }
        }
    };

    class SegmentChasePattern : public Pattern<RGBA>
    {
        Transition transition;
        Permute perm;
        LFO<SawDown> lfo = LFO<SawDown>(5000);

    public:
        SegmentChasePattern(){
            this->name = "Segment chase";
        }

        inline void Calculate(RGBA *pixels, int width, bool active, Params *params) override
        {
            if (!transition.Calculate(active))
                return;

            const int segmentSize = 10;
            const int numSegments = 36;

            perm.setSize(numSegments);

            float pulseWidth = params->getSize(0.25,1);
            float factor = 10; //params->getAmount(50,1); //10; // 1-50;
            lfo.setPeriod(500 * factor/*params->getVelocity(2000,200) * factor*/);
            lfo.setDutyCycle(pulseWidth / factor);
            float lfoWidth = segmentSize * factor;

            for (int segment = 0; segment < numSegments; segment++)
            {
                int randomSegment = perm.at[segment];

                for (int j = 0; j < segmentSize; j++)
                {
                    float lfoVal = lfo.getValue(float(j) / lfoWidth + float(randomSegment) / numSegments + float(segment));
                    RGBA col = params->getGradient(lfoVal * 255) * lfoVal * transition.getValue();
                    if (LedsterShapes::ribben[segment][j] < width)
                        pixels[LedsterShapes::ribben[segment][j]] += col;
                }
            }
        }
    };

    class GrowingCirclesPattern : public Pattern<RGBA>
    {
        Transition transition = Transition(
            200, Transition::none, 0,
            1000, Transition::none, 0);
        FadeDown fade[6] = {
            FadeDown(200),
            FadeDown(200),
            FadeDown(200),
            FadeDown(200),
            FadeDown(200),
            FadeDown(200)};
        std::vector<float> radii[6];
        BeatWatcher watcher = BeatWatcher();
        Permute perm;
        int pos = 0;

    public:
        GrowingCirclesPattern(PixelMapPtr map)
        {
            for (int i = 0; i < 6; i++)
            {
                float xc = cos(float(i) / 6 * 2 * M_PI);
                float yc = sin(float(i) / 6 * 2 * M_PI);
                std::transform(map->begin(), map->end(), std::back_inserter(radii[i]), [xc, yc](PixelPosition pos) -> float
                               { return sqrt(pow(pos.x - xc, 2) + pow(pos.y - yc, 2)); });
            }
            this->perm = Permute(map->size());
            this->name = "Growing circles";
        }

        inline void Calculate(RGBA *pixels, int width, bool active, Params *params) override
        {
            if (!transition.Calculate(active))
                return;

            if (watcher.Triggered() && Tempo::GetBeatNumber() % 4 == 0)
            {
                pos = (pos + 1) % 6;
                fade[pos].reset();
            }

            float velocity = params->getVelocity(1000, 100);
            for(int i=0;i<6;i++)
                fade[i].duration = params->getSize(400,50)*velocity/1000;
            
            // float density = 481./width;

            for (int i = 0; i < width; i++)
            {
                for (int column = 0; column < 6; column++)
                {
                    float fadePosition = fade[column].getValue(radii[column][i] * velocity);
                    RGBA color = params->getPrimaryColor();
                    pixels[i] += color * fadePosition * transition.getValue();
                }
            }
        }
    };


    class GlowPulsePattern : public Pattern<RGBA>
    {
        Permute perm;
        LFO<Glow> lfo = LFO<Glow>(10000);
        Transition transition;

    public:
        GlowPulsePattern(){
            this->name = "Glow pulse";
        }
        
        inline void Calculate(RGBA *pixels, int width, bool active, Params *params) override
        {
            if (!transition.Calculate(active))
                return; // the fade out is done. we can skip calculating pattern data

            // float density = 481./width;
            int density2 = width / 481;
            if (width==96) density2=10;
            lfo.setPeriod(params->getVelocity(10000, 500));
            lfo.setDutyCycle(0.1);
            perm.setSize(width);

            for (int index = 0; index < width; index++)
            {
                if (index % density2 != 0)
                    continue;
                pixels[perm.at[index]] = params->getSecondaryColor() * lfo.getValue(float(index) / width) * transition.getValue(index, width);
            }
        }
    };

    class SpiralPattern : public Pattern<RGBA>
    {
        Transition transition = Transition();
        PixelMap::PolarPtr map;
        LFO<SinFast> lfo;

    public:
        SpiralPattern(PixelMap::PolarPtr map)
        {
            this->map = map;
            this->name = "Spiral";
        }

        inline void Calculate(RGBA *pixels, int width, bool active, Params *params) override
        {
            if (!transition.Calculate(active))
                return;

            lfo.setPeriod(params->getVelocity(5000,300));
            int amount = params->getAmount(1,3);
            float curliness = params->getVariant(0.5,3);
            float size = params->getSize(0.01,0.1) * amount + curliness/24;
            
            for (int i = 0; i < width; i++)
            {
                float spiral = amount * (around(map->th(i)) + map->r(i) * curliness);
                //while (spiral < 0) spiral += 1;
                //while (spiral > 1) spiral -= 1;
                float pos = abs(spiral - lfo.getPhase());

                //for some reason pos can become very large. so large that  subtracting 1 
                //fall withing the rounding accuracy, and the loop below becomes an infinite loop.
                //pos is never expected to be bigger than only a few units, so if we some something else,
                //i just ignore this frame.
                if (pos > 10) return;
                while(pos > 1) {
                    pos -= 1;
                }
                float fadePosition = softEdge(pos, size, 0.06);
                RGBA color = params->getGradient(255 - 255 * map->r(i));

                pixels[i] = color * fadePosition * transition.getValue();
            }
        }
    };

}

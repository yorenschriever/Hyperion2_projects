#pragma once
#include "hyperion.hpp"
#include <math.h>
#include <vector>
#include <algorithm>
#include <cmath>

class GlowPulsePattern : public Pattern<RGBA>
{
    Permute perm;
    LFO<SinFast> lfo = LFO<SinFast>(10000);
    Transition transition;

public:
    GlowPulsePattern()
    {
        this->name = "Glow pulse";
    }

    inline void Calculate(RGBA *pixels, int width, bool active, Params *params) override
    {
        if (!transition.Calculate(active))
            return; // the fade out is done. we can skip calculating pattern data

        lfo.setPeriod(500 + 10000 * (1.0f - params->getVelocity()));
        perm.setSize(width);

        for (int index = 0; index < width; index++)
        {
            float val = 1.025 * lfo.getValue(float(Transition::fromCenter(index, width, 1000)) / -1000);
            if (val < 1.0)
                pixels[perm.at[index]] = params->getPrimaryColor() * lfo.getValue(float(Transition::fromCenter(index, width, 1000)) / -1000);
            else
                pixels[perm.at[index]] = params->getPrimaryColor() + (params->getSecondaryColor() * (val - 1) / 0.025);
            pixels[perm.at[index]] = pixels[perm.at[index]] * transition.getValue();
        }
    }
};

class DitheredGradientPattern : public Pattern<RGBA>
{
   Transition transition = Transition(
        200, Transition::none, 0,
        1000, Transition::none, 0);
    std::vector<float> noise;

public:
    DitheredGradientPattern()
    {
        this->name="Dithered Gradient";
    }

    inline void Calculate(RGBA *pixels, int width, bool active, Params *params) override
    {
        if (!transition.Calculate(active))
            return;

        if (noise.size() != width)
        {
            noise.clear();
            for(int i = 0; i < width; i++)
                noise.push_back((Utils::random_f() - 0.0) * 1.0);
        }

        for (int index = 0; index < width; index++)
        {
            RGBA color = (index - width*noise[index] > 0.5) ? params->getSecondaryColor() : params->getPrimaryColor();
            RGBA dimmedColor = color * transition.getValue();
            pixels[index] = dimmedColor;
        }
    }
};

class GradientPattern : public Pattern<RGBA>
{
   Transition transition = Transition(
        200, Transition::none, 0,
        1000, Transition::none, 0);

public:
    GradientPattern()
    {
        this->name="Gradient";
    }

    inline void Calculate(RGBA *pixels, int width, bool active, Params *params) override
    {
        if (!transition.Calculate(active))
            return;

        for (int index = 0; index < width; index++)
        {
            RGBA color = params->getPrimaryColor() + params->getSecondaryColor()* ((float)index / width);
            RGBA dimmedColor = color * transition.getValue();
            pixels[index] = dimmedColor;
        }
    }
};

class HorizontalDitheredGradientPattern : public Pattern<RGBA>
{
    PixelMap *map;
    Transition transition = Transition(
        200, Transition::none, 0,
        1000, Transition::none, 0);
    std::vector<float> noise;
    const size_t maxNoiseMapSize = 100;

public:
    HorizontalDitheredGradientPattern(PixelMap *map)
    {
        this->map = map;
        for (int i = 0; i < std::min(map->size(), maxNoiseMapSize); i++)
        {
            noise.push_back((Utils::random_f() - 0.5) * 1.3);
        }
    }

    inline void Calculate(RGBA *pixels, int width, bool active, Params *params) override
    {
        if (!transition.Calculate(active))
            return;

        for (int index = 0; index < std::min(width, (int)map->size()); index++)
        {
            RGBA color = (map->operator[](index).x + noise[index % maxNoiseMapSize] < 0) ? params->getSecondaryColor() : params->getPrimaryColor();
            RGBA dimmedColor = color * transition.getValue();
            pixels[index] += dimmedColor;
        }
    }
};

namespace ChristmasPatterns
{
    class CandyCaneHelix : public Pattern<RGBA>
    {
        PixelMap3d::CylindricalPtr map;
        Transition transition;
        LFO<SinFast> lfo;
        float minZ = 0;
        float zRange = 1;

    public:
        CandyCaneHelix(PixelMap3d::CylindricalPtr map) : map(map)
        {
            if (map && map->size() > 0)
            {
                minZ = map->z(0);
                float maxZ = minZ;
                for (int i = 1; i < map->size(); i++)
                {
                    minZ = std::min(minZ, map->z(i));
                    maxZ = std::max(maxZ, map->z(i));
                }
                zRange = std::max(maxZ - minZ, 0.001f);
            }
            this->name = "Candy cane helix";
        }

        inline void Calculate(RGBA *pixels, int width, bool active, Params *params) override
        {
            if (!transition.Calculate(active))
                return;

            lfo.setPeriod(params->getVelocity(12000, 2500));
            const float stripeWidth = params->getSize(0.2f, 0.4f) / 3;
            const float turns = params->getAmount(1, 2);

            for (int i = 0; i < std::min(width, (int)map->size()); i++)
            {
                const float height = (map->z(i) - minZ) / zRange;
                float phase = map->th(i) / (2 * M_PI) + turns * height - lfo.getPhase();
                phase -= std::round(phase);
                const float brightness = std::max(0.0f, 1.0f - std::fabs(phase) / stripeWidth);
                pixels[i] = params->getGradient(height * 255) * brightness * transition.getValue();
            }
        }
    };

    class RotatingBands : public Pattern<RGBA>
    {
        PixelMap3d::CylindricalPtr map;
        Transition transition;
        LFO<SinFast> lfo;
        float minZ = 0;
        float zRange = 1;

    public:
        RotatingBands(PixelMap3d::CylindricalPtr map) : map(map)
        {
            if (map && map->size() > 0)
            {
                minZ = map->z(0);
                float maxZ = minZ;
                for (int i = 1; i < map->size(); i++)
                {
                    minZ = std::min(minZ, map->z(i));
                    maxZ = std::max(maxZ, map->z(i));
                }
                zRange = std::max(maxZ - minZ, 0.001f);
            }
            this->name = "Rotating bands";
        }

        inline void Calculate(RGBA *pixels, int width, bool active, Params *params) override
        {
            if (!transition.Calculate(active))
                return;

            lfo.setPeriod(params->getVelocity(16000, 3000));
            const float bandWidth = params->getSize(0.2f, 0.4f) / 3;
            const float anglePhase = lfo.getPhase() * 2 * M_PI;

            for (int i = 0; i < std::min(width, (int)map->size()); i++)
            {
                const float height = (map->z(i) - minZ) / zRange;
                const float angle = map->th(i);
                const float bandPhase = height * 2 + 0.12f * std::sin(angle - anglePhase) - 2 * lfo.getPhase();
                const float distance = std::fabs(bandPhase - std::round(bandPhase));
                const float brightness = std::max(0.0f, 1.0f - distance / bandWidth);
                pixels[i] = params->getGradient(height * 255) * brightness * transition.getValue();
            }
        }
    };

    class Snowfall : public Pattern<RGBA>
    {
        PixelMap3dPtr map;
        Transition transition;
        LFO<SinFast> lfo;
        float minZ = 0;
        float zRange = 1;
        float centerX = 0;
        float centerY = 0;

    public:
        Snowfall(PixelMap3dPtr map) : map(map)
        {
            if (map && map->size() > 0)
            {
                float minX = map->x(0);
                float maxX = minX;
                float minY = map->y(0);
                float maxY = minY;
                float maxZ = minZ = map->z(0);
                for (int i = 1; i < map->size(); i++)
                {
                    minX = std::min(minX, map->x(i));
                    maxX = std::max(maxX, map->x(i));
                    minY = std::min(minY, map->y(i));
                    maxY = std::max(maxY, map->y(i));
                    minZ = std::min(minZ, map->z(i));
                    maxZ = std::max(maxZ, map->z(i));
                }
                centerX = (minX + maxX) / 2;
                centerY = (minY + maxY) / 2;
                zRange = std::max(maxZ - minZ, 0.001f);
            }
            this->name = "Snowfall";
        }

        inline void Calculate(RGBA *pixels, int width, bool active, Params *params) override
        {
            if (!transition.Calculate(active))
                return;

            lfo.setPeriod(params->getVelocity(7000, 1800));
            const float phase = lfo.getPhase();
            const float angularRadius = params->getSize(0.9f, 1.5f) / 3;
            const float heightRadius = params->getSize(0.16f, 0.28f) / 3;
            const float twoPi = 2 * M_PI;
            const float fade = transition.getValue();
            RGBA color = params->getPrimaryColor();

            for (int i = 0; i < std::min(width, (int)map->size()); i++)
            {
                float brightness = 0;
                const float pixelHeight = (map->z(i) - minZ) / zRange;
                const float pixelAngle = std::atan2(map->y(i) - centerY, map->x(i) - centerX);
                for (int flake = 0; flake < 3; flake++)
                {
                    float fall = phase + float(flake) / 3;
                    fall -= std::floor(fall);
                    const float height = 1 - fall;
                    const float angle = twoPi * float(flake) / 3;
                    const float da = std::remainder(pixelAngle - angle, twoPi) / angularRadius;
                    const float dz = (pixelHeight - height) / heightRadius;
                    const float distance = std::sqrt(da * da + dz * dz);
                    const float edgeFade = std::min(1.0f, std::min(fall, 1 - fall) * 8);
                    brightness = std::max(brightness, std::max(0.0f, 1.0f - distance) * edgeFade);
                }
                pixels[i] = color * brightness * fade;
            }
        }
    };

    class TreeCoordinates
    {
        PixelMap3d::CylindricalPtr map;
        float minZ = 0;
        float zRange = 1;
        float maxRadius = 1;

    public:
        TreeCoordinates(PixelMap3d::CylindricalPtr map) : map(map)
        {
            if (map->empty())
                return;

            minZ = map->z(0);
            float maxZ = minZ;
            maxRadius = 0;
            for (size_t i = 0; i < map->size(); i++)
            {
                minZ = std::min(minZ, map->z(i));
                maxZ = std::max(maxZ, map->z(i));
                maxRadius = std::max(maxRadius, map->r(i));
            }
            zRange = std::max(maxZ - minZ, 0.001f);
            maxRadius = std::max(maxRadius, 0.001f);
        }

        int size() const { return static_cast<int>(map->size()); }
        float height(int i) const { return (map->z(i) - minZ) / zRange; }
        float angle(int i) const { return map->th(i); }
        float x(int i) const { return map->r(i) * std::cos(map->th(i)) / maxRadius; }
    };

    class Background : public Pattern<RGBA>
    {
    public:
        enum class Style { Solid, VerticalGradient, RotatingGradient, Pulse, ColorDrift };

    private:
        TreeCoordinates tree;
        Style style;
        Transition transition;
        LFO<SinFast> lfo;

    public:
        Background(PixelMap3d::CylindricalPtr map, Style style, const char *name)
            : tree(map), style(style)
        {
            this->name = name;
        }

        inline void Calculate(RGBA *pixels, int width, bool active, Params *params) override
        {
            if (!transition.Calculate(active))
                return;
            lfo.setPeriod(params->getVelocity(30000, 8000));
            const float phase = lfo.getPhase();
            const float fade = transition.getValue();
            const float pulse = 0.5f - 0.5f * std::cos(phase * 2 * M_PI);
            RGBA primary = params->getPrimaryColor();
            RGBA secondary = params->getSecondaryColor();
            for (int i = 0; i < std::min(width, tree.size()); i++)
            {
                RGBA color;
                switch (style)
                {
                case Style::Solid:
                    color = primary;
                    break;
                case Style::VerticalGradient:
                    color = params->getGradient(tree.height(i) * 255);
                    break;
                case Style::RotatingGradient:
                {
                    float position = tree.angle(i) / (2 * M_PI) - phase;
                    position -= std::floor(position);
                    color = params->getGradient(position * 255);
                    break;
                }
                case Style::Pulse:
                    color = primary * pulse;
                    break;
                case Style::ColorDrift:
                    color = secondary + primary * pulse;
                    break;
                }
                pixels[i] = color * fade;
            }
        }
    };

    class BreathingTiers : public Pattern<RGBA>
    {
        TreeCoordinates tree;
        Transition transition;
        LFO<SinFast> lfo;

    public:
        BreathingTiers(PixelMap3d::CylindricalPtr map) : tree(map)
        {
            this->name = "Breathing tiers";
        }

        inline void Calculate(RGBA *pixels, int width, bool active, Params *params) override
        {
            if (!transition.Calculate(active))
                return;
            lfo.setPeriod(params->getVelocity(14000, 4000));
            const float phase = lfo.getPhase() * 2 * M_PI;
            const float fade = transition.getValue();
            for (int i = 0; i < std::min(width, tree.size()); i++)
            {
                const float height = tree.height(i);
                const int tier = std::min(3, static_cast<int>(height * 4));
                const float brightness = 0.5f + 0.5f * std::cos(phase - tier * M_PI / 2);
                pixels[i] = params->getGradient(height * 255) * brightness * fade;
            }
        }
    };

    class ColorWipe : public Pattern<RGBA>
    {
        TreeCoordinates tree;
        Transition transition;
        LFO<SinFast> lfo;

    public:
        ColorWipe(PixelMap3d::CylindricalPtr map) : tree(map)
        {
            this->name = "Color wipe";
        }

        inline void Calculate(RGBA *pixels, int width, bool active, Params *params) override
        {
            if (!transition.Calculate(active))
                return;
            lfo.setPeriod(params->getVelocity(16000, 4000));
            const float edge = params->getSize(0.12f, 0.25f);
            const float progress = 0.5f - 0.5f * std::cos(lfo.getPhase() * 2 * M_PI);
            const float boundary = -edge + progress * (1 + 2 * edge);
            const float fade = transition.getValue();
            RGBA primary = params->getPrimaryColor();
            RGBA secondary = params->getSecondaryColor();
            for (int i = 0; i < std::min(width, tree.size()); i++)
            {
                const float mix = std::clamp((boundary - tree.height(i) + edge) / (2 * edge), 0.0f, 1.0f);
                pixels[i] = (secondary + primary * mix) * fade;
            }
        }
    };

    class LighthouseGlow : public Pattern<RGBA>
    {
        TreeCoordinates tree;
        Transition transition;
        LFO<SinFast> lfo;

    public:
        LighthouseGlow(PixelMap3d::CylindricalPtr map) : tree(map)
        {
            this->name = "Lighthouse glow";
        }

        inline void Calculate(RGBA *pixels, int width, bool active, Params *params) override
        {
            if (!transition.Calculate(active))
                return;
            lfo.setPeriod(params->getVelocity(18000, 5000));
            const float angle = lfo.getPhase() * 2 * M_PI;
            const float halfWidth = params->getSize(0.9f, 1.8f);
            const float fade = transition.getValue();
            RGBA color = params->getPrimaryColor();
            for (int i = 0; i < std::min(width, tree.size()); i++)
            {
                const float distance = std::fabs(std::remainder(tree.angle(i) - angle, 2 * M_PI));
                const float position = std::min(distance / halfWidth, 1.0f);
                const float glow = 0.5f + 0.5f * std::cos(position * M_PI);
                pixels[i] = color * glow * fade;
            }
        }
    };

    class ChunkyTwinkle : public Pattern<RGBA>
    {
        TreeCoordinates tree;
        Transition transition;
        LFO<SinFast> lfo;

    public:
        ChunkyTwinkle(PixelMap3d::CylindricalPtr map) : tree(map)
        {
            this->name = "Chunky twinkle";
        }

        inline void Calculate(RGBA *pixels, int width, bool active, Params *params) override
        {
            if (!transition.Calculate(active))
                return;
            lfo.setPeriod(params->getVelocity(12000, 3500));
            const float phase = lfo.getPhase() * 2 * M_PI;
            const float fade = transition.getValue();
            for (int i = 0; i < std::min(width, tree.size()); i++)
            {
                const float height = tree.height(i);
                const float angle = tree.angle(i);
                const float patch = 0.5f + 0.5f * std::cos(2 * angle) * std::cos(4 * M_PI * height);
                const float pulse = 0.5f + 0.5f * std::cos(phase + angle + 2 * M_PI * height);
                const float brightness = patch * patch * pulse;
                pixels[i] = params->getGradient(height * 255) * brightness * fade;
            }
        }
    };

    class TwoToneTilt : public Pattern<RGBA>
    {
        TreeCoordinates tree;
        Transition transition;
        LFO<SinFast> lfo;

    public:
        TwoToneTilt(PixelMap3d::CylindricalPtr map) : tree(map)
        {
            this->name = "Two-tone tilt";
        }

        inline void Calculate(RGBA *pixels, int width, bool active, Params *params) override
        {
            if (!transition.Calculate(active))
                return;
            lfo.setPeriod(params->getVelocity(16000, 4500));
            const float tilt = params->getSize(0.2f, 0.45f) * std::cos(lfo.getPhase() * 2 * M_PI);
            const float fade = transition.getValue();
            RGBA primary = params->getPrimaryColor();
            RGBA secondary = params->getSecondaryColor();
            for (int i = 0; i < std::min(width, tree.size()); i++)
            {
                const float boundary = 0.5f + tilt * tree.x(i);
                const float mix = std::clamp((tree.height(i) - boundary + 0.1f) / 0.2f, 0.0f, 1.0f);
                pixels[i] = (secondary + primary * mix) * fade;
            }
        }
    };
}
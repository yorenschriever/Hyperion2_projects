#pragma once
#include "core/generation/patterns/helpers/fade.h"
#include "core/generation/patterns/helpers/interval.h"
#include "core/generation/patterns/helpers/timeline.h"
#include "core/generation/patterns/pattern.hpp"
#include "platform/includes/utils.hpp"
#include "utils.hpp"
#include <math.h>
#include <vector>

namespace ClockPatterns
{

//function to convert 6 digits to its 7 segment representation, including separators between digit 1-2 and digit 4-5
std::array<bool, 53> intToSegments(std::array<int, 6> digits, bool separator = true){
    std::array<bool, 53> segment = {false};

for (int i = 0; i < 6; i++)
  {
    int segmentStart;
    if (i < 3)
      segmentStart = i * 7; //start the first 3 digits at 0
    else 
      segmentStart = 31 + (i-3) * 7; //start the last 3 digits at 32
      
    switch (digits[i])
    {
      case 0:
        segment[segmentStart + 0] = true;
        segment[segmentStart + 1] = true;
        segment[segmentStart + 2] = true;
        segment[segmentStart + 3] = true;
        segment[segmentStart + 4] = true;
        segment[segmentStart + 5] = true;
        break;
      case 1:
        segment[segmentStart + 1] = true;
        segment[segmentStart + 2] = true;
        break;
      case 2:
        segment[segmentStart + 0] = true;
        segment[segmentStart + 1] = true;
        segment[segmentStart + 6] = true;
        segment[segmentStart + 4] = true;
        segment[segmentStart + 3] = true;
        break;
      case 3:
        segment[segmentStart + 0] = true;
        segment[segmentStart + 1] = true;
        segment[segmentStart + 2] = true;
        segment[segmentStart + 3] = true;
        segment[segmentStart + 6] = true;
        break;
      case 4:
        segment[segmentStart + 5] = true;
        segment[segmentStart + 1] = true;
        segment[segmentStart + 6] = true;
        segment[segmentStart + 2] = true;
        break;
      case 5:
        segment[segmentStart + 0] = true;
        segment[segmentStart + 5] = true;
        segment[segmentStart + 6] = true;
        segment[segmentStart + 2] = true;
        segment[segmentStart + 3] = true;
        break;
      case 6:
        segment[segmentStart + 0] = true;
        segment[segmentStart + 5] = true;
        segment[segmentStart + 6] = true;
        segment[segmentStart + 4] = true;
        segment[segmentStart + 2] = true;
        segment[segmentStart + 3] = true;
        break;
      case 7:
        segment[segmentStart + 0] = true;
        segment[segmentStart + 1] = true;
        segment[segmentStart + 2] = true;
        break;
      case 8:
        segment[segmentStart + 0] = true;
        segment[segmentStart + 1] = true;
        segment[segmentStart + 2] = true;
        segment[segmentStart + 3] = true;
        segment[segmentStart + 4] = true;
        segment[segmentStart + 5] = true;
        segment[segmentStart + 6] = true;
        break;
      case 9:
        segment[segmentStart + 0] = true;
        segment[segmentStart + 1] = true;
        segment[segmentStart + 2] = true;
        segment[segmentStart + 3] = true;
        segment[segmentStart + 5] = true;
        segment[segmentStart + 6] = true;
        break;
    }
  }
    if (separator) {
        segment[   3*7] = true; //digits separator between HH:MM
        segment[31+3*7] = true; //digits separator between MM:SS
    }
    return segment;
}

//function to convert 6 characters to their 7 segment representation
std::array<bool, 53> charToSegments(const char chars[6], bool separator = true) {
    std::array<bool, 53> segment = {false};

    for (int i = 0; i < 6; i++) {
        int segmentStart;
        if (i < 3)
            segmentStart = i * 7;
        else
            segmentStart = 31 + (i-3) * 7;

        char c = chars[i];
        
        switch (c) {
            case '0':
                segment[segmentStart + 0] = true;
                segment[segmentStart + 1] = true;
                segment[segmentStart + 2] = true;
                segment[segmentStart + 3] = true;
                segment[segmentStart + 4] = true;
                segment[segmentStart + 5] = true;
                break;
            case '1':
                segment[segmentStart + 1] = true;
                segment[segmentStart + 2] = true;
                break;
            case '2':
                segment[segmentStart + 0] = true;
                segment[segmentStart + 1] = true;
                segment[segmentStart + 6] = true;
                segment[segmentStart + 4] = true;
                segment[segmentStart + 3] = true;
                break;
            case '3':
                segment[segmentStart + 0] = true;
                segment[segmentStart + 1] = true;
                segment[segmentStart + 2] = true;
                segment[segmentStart + 3] = true;
                segment[segmentStart + 6] = true;
                break;
            case '4':
                segment[segmentStart + 5] = true;
                segment[segmentStart + 1] = true;
                segment[segmentStart + 6] = true;
                segment[segmentStart + 2] = true;
                break;
            case '5':
                segment[segmentStart + 0] = true;
                segment[segmentStart + 5] = true;
                segment[segmentStart + 6] = true;
                segment[segmentStart + 2] = true;
                segment[segmentStart + 3] = true;
                break;
            case '6':
                segment[segmentStart + 0] = true;
                segment[segmentStart + 5] = true;
                segment[segmentStart + 6] = true;
                segment[segmentStart + 4] = true;
                segment[segmentStart + 2] = true;
                segment[segmentStart + 3] = true;
                break;
            case '7':
                segment[segmentStart + 0] = true;
                segment[segmentStart + 1] = true;
                segment[segmentStart + 2] = true;
                break;
            case '8':
                segment[segmentStart + 0] = true;
                segment[segmentStart + 1] = true;
                segment[segmentStart + 2] = true;
                segment[segmentStart + 3] = true;
                segment[segmentStart + 4] = true;
                segment[segmentStart + 5] = true;
                segment[segmentStart + 6] = true;
                break;
            case '9':
                segment[segmentStart + 0] = true;
                segment[segmentStart + 1] = true;
                segment[segmentStart + 2] = true;
                segment[segmentStart + 3] = true;
                segment[segmentStart + 5] = true;
                segment[segmentStart + 6] = true;
                break;
            case 'A':
            case 'a':
                segment[segmentStart + 0] = true;
                segment[segmentStart + 1] = true;
                segment[segmentStart + 2] = true;
                segment[segmentStart + 4] = true;
                segment[segmentStart + 5] = true;
                segment[segmentStart + 6] = true;
                break;
            case 'B':
            case 'b':
                segment[segmentStart + 2] = true;
                segment[segmentStart + 3] = true;
                segment[segmentStart + 4] = true;
                segment[segmentStart + 5] = true;
                segment[segmentStart + 6] = true;
                break;
            case 'C':
            case 'c':
                segment[segmentStart + 0] = true;
                segment[segmentStart + 3] = true;
                segment[segmentStart + 4] = true;
                segment[segmentStart + 5] = true;
                break;
            case 'D':
            case 'd':
                segment[segmentStart + 1] = true;
                segment[segmentStart + 2] = true;
                segment[segmentStart + 3] = true;
                segment[segmentStart + 4] = true;
                segment[segmentStart + 6] = true;
                break;
            case 'E':
            case 'e':
                segment[segmentStart + 0] = true;
                segment[segmentStart + 3] = true;
                segment[segmentStart + 4] = true;
                segment[segmentStart + 5] = true;
                segment[segmentStart + 6] = true;
                break;
            case 'F':
            case 'f':
                segment[segmentStart + 0] = true;
                segment[segmentStart + 4] = true;
                segment[segmentStart + 5] = true;
                segment[segmentStart + 6] = true;
                break;
            case 'G':
            case 'g':
                segment[segmentStart + 0] = true;
                segment[segmentStart + 2] = true;
                segment[segmentStart + 3] = true;
                segment[segmentStart + 4] = true;
                segment[segmentStart + 5] = true;
                segment[segmentStart + 6] = true;
                break;
            case 'H':
            case 'h':
                segment[segmentStart + 1] = true;
                segment[segmentStart + 2] = true;
                segment[segmentStart + 4] = true;
                segment[segmentStart + 5] = true;
                segment[segmentStart + 6] = true;
                break;
            case 'I':
            case 'i':
                segment[segmentStart + 1] = true;
                segment[segmentStart + 2] = true;
                break;
            case 'J':
            case 'j':
                segment[segmentStart + 1] = true;
                segment[segmentStart + 2] = true;
                segment[segmentStart + 3] = true;
                segment[segmentStart + 4] = true;
                break;
            case 'L':
            case 'l':
                segment[segmentStart + 3] = true;
                segment[segmentStart + 4] = true;
                segment[segmentStart + 5] = true;
                break;
            case 'O':
            case 'o':
                segment[segmentStart + 0] = true;
                segment[segmentStart + 1] = true;
                segment[segmentStart + 2] = true;
                segment[segmentStart + 3] = true;
                segment[segmentStart + 4] = true;
                segment[segmentStart + 5] = true;
                break;
            case 'P':
            case 'p':
                segment[segmentStart + 0] = true;
                segment[segmentStart + 1] = true;
                segment[segmentStart + 4] = true;
                segment[segmentStart + 5] = true;
                segment[segmentStart + 6] = true;
                break;
            case 'S':
            case 's':
                segment[segmentStart + 0] = true;
                segment[segmentStart + 2] = true;
                segment[segmentStart + 3] = true;
                segment[segmentStart + 5] = true;
                segment[segmentStart + 6] = true;
                break;
            case 'U':
            case 'u':
                segment[segmentStart + 1] = true;
                segment[segmentStart + 2] = true;
                segment[segmentStart + 3] = true;
                segment[segmentStart + 4] = true;
                segment[segmentStart + 5] = true;
                break;
            case 'K':
            case 'k':
                segment[segmentStart + 1] = true;
                segment[segmentStart + 2] = true;
                // segment[segmentStart + 3] = true;
                segment[segmentStart + 4] = true;
                segment[segmentStart + 5] = true;
                segment[segmentStart + 6] = true;
                break;
            case 'M':
            case 'm':
                segment[segmentStart + 0] = true;
                segment[segmentStart + 1] = true;
                segment[segmentStart + 2] = true;
                segment[segmentStart + 4] = true;
                segment[segmentStart + 5] = true;
                break;
            case 'N':
            case 'n':
                segment[segmentStart + 0] = true;
                segment[segmentStart + 1] = true;
                segment[segmentStart + 2] = true;
                segment[segmentStart + 4] = true;
                segment[segmentStart + 5] = true;
                break;
            case 'Q':
            case 'q':
                segment[segmentStart + 0] = true;
                segment[segmentStart + 1] = true;
                segment[segmentStart + 2] = true;
                // segment[segmentStart + 3] = true;
                segment[segmentStart + 5] = true;
                segment[segmentStart + 6] = true;
                break;
            case 'R':
            case 'r':
                segment[segmentStart + 0] = true;
                // segment[segmentStart + 1] = true;
                segment[segmentStart + 4] = true;
                segment[segmentStart + 5] = true;
                // segment[segmentStart + 6] = true;
                break;
            case 'T':
            case 't':
                // segment[segmentStart + 0] = true;
                segment[segmentStart + 3] = true;
                segment[segmentStart + 4] = true;
                segment[segmentStart + 5] = true;
                segment[segmentStart + 6] = true;
                break;
            case 'V':
            case 'v':
                segment[segmentStart + 1] = true;
                segment[segmentStart + 2] = true;
                segment[segmentStart + 3] = true;
                segment[segmentStart + 4] = true;
                segment[segmentStart + 5] = true;
                break;
            case 'W':
            case 'w':
                segment[segmentStart + 1] = true;
                segment[segmentStart + 2] = true;
                segment[segmentStart + 3] = true;
                segment[segmentStart + 4] = true;
                segment[segmentStart + 5] = true;
                break;
            case 'X':
            case 'x':
                segment[segmentStart + 1] = true;
                segment[segmentStart + 2] = true;
                segment[segmentStart + 4] = true;
                segment[segmentStart + 5] = true;
                segment[segmentStart + 6] = true;
                break;
            case 'Y':
            case 'y':
                segment[segmentStart + 1] = true;
                segment[segmentStart + 2] = true;
                segment[segmentStart + 3] = true;
                segment[segmentStart + 5] = true;
                segment[segmentStart + 6] = true;
                break;
            case 'Z':
            case 'z':
                segment[segmentStart + 0] = true;
                segment[segmentStart + 1] = true;
                segment[segmentStart + 3] = true;
                segment[segmentStart + 4] = true;
                segment[segmentStart + 6] = true;
                break;
            case '-':
                segment[segmentStart + 6] = true;
                break;
            case '_':
                segment[segmentStart + 3] = true;
                break;
            case ' ':
                // Space: nothing displayed
                break;
        }
    }

    if (separator) {
        segment[3*7] = true;      // separator between position 1-2
        segment[31+3*7] = true;    // separator between position 4-5
    }
    return segment;
}

class Test : public Pattern<Monochrome>
{
    Transition transition;

public:
    Test()
    {
        this->name = "test";
    }

    inline void Calculate(Monochrome *pixels, int width, bool active, Params *params) override
    {
        if (!transition.Calculate(active))
            return;

        auto segments = intToSegments(std::array<int, 6>{7,8,9,0,5,6});

        for (int i = 0; i < width; i++)
        {
            pixels[i] = segments[i] ? 255*transition.getValue() : 0;
        }
    }
};

class CurrentTime : public Pattern<Monochrome>
{
    Transition transition;

public:
    CurrentTime()
    {
        this->name = "Current time";
    }

    inline void Calculate(Monochrome *pixels, int width, bool active, Params *params) override
    {
        if (!transition.Calculate(active))
            return;

        auto now = std::chrono::system_clock::now();
        std::time_t t = std::chrono::system_clock::to_time_t(now);
        std::tm *tm = std::localtime(&t);

        int hours = tm->tm_hour;
        int minutes = tm->tm_min;
        int seconds = tm->tm_sec;

        auto segments = intToSegments(std::array<int, 6>{
            hours / 10, hours % 10,
            minutes / 10, minutes % 10,
            seconds / 10, seconds % 10
        });

        for (int i = 0; i < width; i++)
        {
            pixels[i] = segments[i] ? 255*transition.getValue() : 0;
        }
    }
};

class CountDown : public Pattern<Monochrome>
{
    Transition transition;
    uint32_t lastFlashTime = 0;
    bool flashState = true;

public:
    CountDown()
    {
        this->name = "Count down";
    }

    inline void Calculate(Monochrome *pixels, int width, bool active, Params *params) override
    {
        if (!transition.Calculate(active))
            return;

        auto now = std::chrono::system_clock::now();

        //00:00:00 on January 1, 2027
        std::time_t t = std::chrono::system_clock::to_time_t(now);
        std::tm *tm = std::localtime(&t);
        tm->tm_year = 127; // 2027 - 1900
        tm->tm_mon = 0;   // January
        tm->tm_mday = 1;  // 1st
        tm->tm_hour = 0;
        tm->tm_min = 0;
        tm->tm_sec = 0;
        auto target = std::chrono::system_clock::from_time_t(std::mktime(tm));
        auto diff = std::chrono::duration_cast<std::chrono::seconds>(target - now).count();

        int hours = 0, minutes = 0, seconds = 0;
        bool reached = false;

        if (diff <= 0) {
            // Target reached: stay at 00:00:00 and flash
            reached = true;

            // Flash all digits with 500ms interval
            uint32_t currentTime = std::chrono::duration_cast<std::chrono::milliseconds>(
                std::chrono::system_clock::now().time_since_epoch()
            ).count();
            
            if (currentTime - lastFlashTime >= 500) {
                flashState = !flashState;
                lastFlashTime = currentTime;
            }
        } else {
            // Countdown running
            hours = diff / 3600;
            minutes = (diff % 3600) / 60;
            seconds = diff % 60;
        }

        auto segments = intToSegments(std::array<int, 6>{
            hours / 10, hours % 10,
            minutes / 10, minutes % 10,
            seconds / 10, seconds % 10
        });

        float brightness = transition.getValue();
        // if (reached && !flashState) {
        //     brightness = 0; // Flash off: turn off all digits
        // }

        for (int i = 0; i < width; i++)
        {
            pixels[i] = segments[i] ? static_cast<uint8_t>(255 * brightness) : 0;
        }
    }
};

class StaticDisplay : public Pattern<Monochrome>
{
    Transition transition;
    char displayChars[6];

public:
    StaticDisplay(const char chars[6])
    {
        this->name = std::string(chars, 6);
        for (int i = 0; i < 6; i++) {
            displayChars[i] = chars[i];
        }
    }

    inline void Calculate(Monochrome *pixels, int width, bool active, Params *params) override
    {
        if (!transition.Calculate(active))
            return;

        auto segments = charToSegments(displayChars, false);

        for (int i = 0; i < width; i++)
        {
            pixels[i] = segments[i] ? static_cast<uint8_t>(255 * transition.getValue()) : 0;
        }
    }
};

class CountingTest : public Pattern<Monochrome>
{
    static constexpr uint32_t UPDATE_INTERVAL = 500; // 500ms per digit

public:
    CountingTest()
    {
        this->name = "Counting test";
    }

    inline void Calculate(Monochrome *pixels, int width, bool active, Params *params) override
    {
        if (!active)
            return;

        auto currentTime = Utils::millis();
        int currentDigit = currentTime / UPDATE_INTERVAL % 10;
        bool flashState = (currentTime / UPDATE_INTERVAL) % 2 == 0;
        
        // Display the same digit on all 6 positions
        auto segments = intToSegments(std::array<int, 6>{
            currentDigit, currentDigit,
            currentDigit, currentDigit,
            currentDigit, currentDigit
        }, flashState); 

        for (int i = 0; i < width; i++)
        {
            pixels[i] = segments[i] ? 255 : 0;
        }
    }
};
} // namespace ClockPatterns    
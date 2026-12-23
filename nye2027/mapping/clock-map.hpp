#pragma once 

void addDigit(PixelMap &map, float x, float size=0.09)
{
    map.push_back({x, -size*2});
    map.push_back({x + size, -size});
    map.push_back({x + size, size});
    map.push_back({x, size*2});
    map.push_back({x - size, size});
    map.push_back({x - size, -size});
    map.push_back({x, 0});
}

PixelMap createClockMap()
{
    float spacing=0.18;
    PixelMap map;
    addDigit(map, -6*spacing);
    addDigit(map, -4*spacing);
    addDigit(map, -spacing);

    map.push_back({-2.5f*spacing, 0});

    //padding
    for (int i = 0; i <9; i++)
        map.push_back({-1, -1});

    addDigit(map, spacing );
    addDigit(map, 4*spacing);
    addDigit(map, 6*spacing );

    map.push_back({2.5f*spacing, 0});

    return map;
}
PixelMapPtr createColanderTriangle()
{
    PixelMap map;

    int maxy=4;
    for (float y=maxy; y>0; y--)
        for (float x=-y/2; x<y/2; x+=1)
            map.push_back({
                (x+0.5f)/(maxy/2), 
                1.f-(y-0.5f)/(maxy/2)
            });

    return map.getPtr();
}

PixelMapPtr createColanderMap(){
    return combineMaps({
        createColanderTriangle()->panelize(1,2,0,1),
        createColanderTriangle()->panelize(1,2,1,1),
    });
}
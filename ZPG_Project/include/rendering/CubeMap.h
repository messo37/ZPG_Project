#pragma once

#include <string>

class CubeMap
{
private:
    unsigned int textureID;
    int unit;

public:
    CubeMap(std::string folder, int unit);
    ~CubeMap();

    void bind();
    int getUnit();
};

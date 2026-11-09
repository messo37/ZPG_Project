#pragma once

class Texture
{
private:
    unsigned int textureID;
    int unit;

public:
    Texture(const char* fileName, int unit);
    ~Texture();

    void bind();
    int getUnit();
};

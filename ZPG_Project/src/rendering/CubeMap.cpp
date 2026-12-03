#include <glad/gl.h>
#include <rendering/CubeMap.h>

#include <stb_image.h>

#include <iostream>

CubeMap::CubeMap(std::string folder, int unit)
{
    this->unit = unit;

    // Skybox: 6 images = 6 faces of the cube (+x, -x, +y, -y, +z, -z)
    const char* faces[6] = { "posx.jpg", "negx.jpg", "posy.jpg", "negy.jpg", "posz.jpg", "negz.jpg" };

    glActiveTexture(GL_TEXTURE0 + unit);
    glGenTextures(1, &textureID);
    glBindTexture(GL_TEXTURE_CUBE_MAP, textureID);

    stbi_set_flip_vertically_on_load(false);
    for (int i = 0; i < 6; i++)
    {
        std::string fileName = folder + "/" + faces[i];
        int width, height, channels;
        unsigned char* data = stbi_load(fileName.c_str(), &width, &height, &channels, 4);
        if (!data)
        {
            std::cerr << "Error loading texture: " << fileName << std::endl;
            exit(EXIT_FAILURE);
        }
        glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + i, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
        stbi_image_free(data);
    }

    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);
}

CubeMap::~CubeMap()
{
    glDeleteTextures(1, &textureID);
}

void CubeMap::bind()
{
    glActiveTexture(GL_TEXTURE0 + unit);
    glBindTexture(GL_TEXTURE_CUBE_MAP, textureID);
}

int CubeMap::getUnit()
{
    return unit;
}

#include <glad/gl.h>
#include <rendering/Texture.h>

#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>

#include <iostream>

Texture::Texture(const char* fileName, int unit)
{
    this->unit = unit;

    int width, height, channels;
    // OpenGL has the origin of the texture in the bottom left corner
    stbi_set_flip_vertically_on_load(true);
    unsigned char* data = stbi_load(fileName, &width, &height, &channels, 4);
    if (!data)
    {
        std::cerr << "Error loading texture: " << fileName << std::endl;
        exit(EXIT_FAILURE);
    }

    // Every texture has its own texture unit
    glActiveTexture(GL_TEXTURE0 + unit);
    glGenTextures(1, &textureID);
    glBindTexture(GL_TEXTURE_2D, textureID);

    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
    glGenerateMipmap(GL_TEXTURE_2D);

    // Repeat the texture when uv is outside <0, 1>, mipmaps for distant objects
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    stbi_image_free(data);
}

Texture::~Texture()
{
    glDeleteTextures(1, &textureID);
}

void Texture::bind()
{
    glActiveTexture(GL_TEXTURE0 + unit);
    glBindTexture(GL_TEXTURE_2D, textureID);
}

int Texture::getUnit()
{
    return unit;
}

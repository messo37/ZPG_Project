#pragma once

#include <scenes/Scene.h>
#include <rendering/Light.h>

class TexturedScene : public Scene
{
public:
    TexturedScene(Model* plain, Model* shrek, Model* fiona, Model* toilet, ShaderProgram* textureShader,
        Texture* woodTexture, Texture* shrekTexture, Texture* fionaTexture, Texture* toiletTexture, Skybox* skybox);
};

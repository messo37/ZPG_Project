#pragma once

#include <rendering/Model.h>
#include <rendering/ShaderProgram.h>
#include <rendering/Texture.h>

// Skydome = hemisphere with a sky texture around the camera (lecture, cv8)
class Skydome
{
private:
    Model* model;
    ShaderProgram* shaderProgram;
    Texture* texture;

public:
    Skydome(Model* model, ShaderProgram* shaderProgram, Texture* texture);

    ShaderProgram* getShaderProgram();
    void draw();
};

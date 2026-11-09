#pragma once

#include <rendering/Model.h>
#include <rendering/ShaderProgram.h>
#include <rendering/CubeMap.h>

class Skybox
{
private:
    Model* model;
    ShaderProgram* shaderProgram;
    CubeMap* cubeMap;

public:
    Skybox(Model* model, ShaderProgram* shaderProgram, CubeMap* cubeMap);

    ShaderProgram* getShaderProgram();
    void draw();
};

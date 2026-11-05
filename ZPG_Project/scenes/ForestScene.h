#pragma once

#include "Scene.h"

class ForestScene : public Scene
{
private:
    ShaderProgram* clockShader;

public:
    ForestScene(Model* tree, Model* bush, Model* ground, Model* clock, ShaderProgram* shaderProgram, ShaderProgram* treeShader, ShaderProgram* bushShader, ShaderProgram* clockShader);
    void draw() override;
};
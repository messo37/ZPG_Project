#pragma once

#include "Scene.h"

class ForestScene : public Scene
{
public:
    ForestScene(Model* tree, Model* bush, Model* ground, ShaderProgram* shaderProgram, ShaderProgram* treeShader, ShaderProgram* bushShader);
};
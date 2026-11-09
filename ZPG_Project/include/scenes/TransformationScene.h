#pragma once

#include <scenes/Scene.h>

class TransformationScene : public Scene 
{
public:
    TransformationScene(Model* square, ShaderProgram* shaderProgram);
};
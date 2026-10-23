#pragma once

#include "Scene.h"

class SolarSystemScene : public Scene 
{
public:
    SolarSystemScene(Model* sun, Model* earth, Model* moon, ShaderProgram* shaderProgram);
};
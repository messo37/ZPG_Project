#pragma once

#include <scenes/Scene.h>

class SolarSystemScene : public Scene
{
public:
    SolarSystemScene(Model* sun, Model* earth, Model* moon, Model* spaceship, ShaderProgram* sunShader, ShaderProgram* earthShader, ShaderProgram* moonShader);
};
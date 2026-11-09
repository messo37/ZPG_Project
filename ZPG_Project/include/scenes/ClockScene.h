#pragma once

#include <scenes/Scene.h>

class ClockScene : public Scene
{
private:
    ShaderProgram* clockShader;

public:
    ClockScene(Model* clock, ShaderProgram* clockShader);
    void draw() override;
};
#pragma once

#include "Scene.h"

class LightingSpheresScene : public Scene
{
private:
    ShaderProgram* shaders[4];
    const char* shaderNames[4];
    int currentShader;

    void setShader(int index);

public:
    LightingSpheresScene(Model* sphere, ShaderProgram* constantShader, ShaderProgram* lambertShader, ShaderProgram* phongShader, ShaderProgram* blinnShader);
    void onKey(int key) override;
};
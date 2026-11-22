#pragma once

#include <scenes/Scene.h>
#include <transformations/SwitchTransformation.h>
#include <memory>

class LightingSpheresScene : public Scene
{
private:
    ShaderProgram* shaders[4];
    const char* shaderNames[4];
    int currentShader;

    bool distorted;
    int normalMode;
    int specularCheck;
    float shininess;
    int attenuationMode;
    std::shared_ptr<SwitchTransformation> deformation;
    std::shared_ptr<SwitchTransformation> homogeneousTest;

    void setShader(int index);
    void setView(bool distorted);
    void updateUniforms();
    void setAttenuation(int mode);

public:
    LightingSpheresScene(Model* sphere, ShaderProgram* constantShader, ShaderProgram* lambertShader, ShaderProgram* phongShader, ShaderProgram* blinnShader);
    void onKey(int key) override;
};

#pragma once

#include <scenes/Scene.h>
#include <rendering/Light.h>
#include <transformations/Transformation.h>
#include <memory>
#include <vector>

class ForestScene : public Scene
{
private:
    ShaderProgram* clockShader;
    std::vector<ShaderProgram*> litShaders;
    std::vector<std::shared_ptr<Transformation>> fireflies;
    std::vector<Light> lights;
    int flashlightOn;

public:
    ForestScene(Model* tree, Model* bush, Model* ground, Model* clock, Model* sphere,
        ShaderProgram* groundShader, ShaderProgram* treeShader, ShaderProgram* bushShader, ShaderProgram* clockShader, ShaderProgram* fireflyShader);
    void draw() override;
    void onKey(int key) override;
};

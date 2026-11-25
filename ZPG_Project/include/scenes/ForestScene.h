#pragma once

#include <scenes/Scene.h>
#include <rendering/Light.h>
#include <rendering/Texture.h>
#include <transformations/RandomMovement.h>
#include <memory>
#include <vector>

class ForestScene : public Scene
{
private:
    ShaderProgram* clockShader;
    std::vector<ShaderProgram*> litShaders;

    // Fireflies: object, movement and light have the same index
    std::vector<DrawableObject*> fireflyObjects;
    std::vector<std::shared_ptr<RandomMovement>> fireflyMovements;

    // Lights: fireflies first, then moon and lamps, flashlight is the last one
    std::vector<Light> lights;

    int flashlightOn;
    int spotMode;
    int fireflyCount;
    int caughtFireflies;

    void addLamp(Model* lamp, ShaderProgram* lampShader, Texture* lampTexture, Model* sphere, ShaderProgram* bulbShader, float x, float z);
    void catchFirefly(int index);

public:
    ForestScene(Model* tree, Model* bush, Model* ground, Model* clock, Model* sphere, Model* moon, Model* lamp,
        ShaderProgram* groundShader, ShaderProgram* treeShader, ShaderProgram* bushShader, ShaderProgram* clockShader,
        ShaderProgram* fireflyShader, ShaderProgram* moonShader, ShaderProgram* lampShader, Texture* lampTexture);
    void draw() override;
    void onKey(int key) override;
    void onClick(int id, glm::vec3 worldPosition) override;
};

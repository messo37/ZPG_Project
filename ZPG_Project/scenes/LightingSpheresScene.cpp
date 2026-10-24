#include "LightingSpheresScene.h"
#include "../transformations/TransformationComposite.h"
#include "../transformations/Translate.h"
#include "../transformations/Scale.h"

#include <GLFW/glfw3.h>
#include <stdio.h>

LightingSpheresScene::LightingSpheresScene(Model* sphere, ShaderProgram* constantShader, ShaderProgram* lambertShader, ShaderProgram* phongShader, ShaderProgram* blinnShader)
{
    camera->setPosition(glm::vec3(0.0f, 0.0f, 5.0f), 90.0f, 270.0f);

    shaders[0] = constantShader;
    shaders[1] = lambertShader;
    shaders[2] = phongShader;
    shaders[3] = blinnShader;

    shaderNames[0] = "Constant";
    shaderNames[1] = "Lambert";
    shaderNames[2] = "Phong";
    shaderNames[3] = "Blinn";

    for (int i = 0; i < 4; i++)
    {
        camera->attach(shaders[i]);
    }

    glm::vec3 positions[4] =
    {
        glm::vec3(-1.5f, 0.0f, 0.0f),
        glm::vec3(1.5f, 0.0f, 0.0f),
        glm::vec3(0.0f, -1.5f, 0.0f),
        glm::vec3(0.0f, 1.5f, 0.0f)
    };

    for (int i = 0; i < 4; i++)
    {
        std::shared_ptr<TransformationComposite> transformation = std::make_shared<TransformationComposite>();
        transformation->add(std::make_shared<Translate>(positions[i].x, positions[i].y, positions[i].z));
        transformation->add(std::make_shared<Scale>(0.5f));
        addObject(new DrawableObject(sphere, constantShader, transformation));
    }

    currentShader = 0;
}

void LightingSpheresScene::setShader(int index)
{
    currentShader = index;
    for (DrawableObject* object : objects)
    {
        object->setShaderProgram(shaders[currentShader]);
    }
    printf("Lighting spheres: %s shader\n", shaderNames[currentShader]);
}

void LightingSpheresScene::onKey(int key)
{
    if (key == GLFW_KEY_L)
    {
        setShader((currentShader + 1) % 4);
    }
}
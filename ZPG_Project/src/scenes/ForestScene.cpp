#define _CRT_SECURE_NO_WARNINGS

#include <scenes/ForestScene.h>
#include <transformations/TransformationComposite.h>
#include <transformations/Translate.h>
#include <transformations/Rotate.h>
#include <transformations/Scale.h>
#include <transformations/Bounce.h>

#include <GLFW/glfw3.h>
#include <stdio.h>
#include <string>

#include <stdlib.h>
#include <time.h>

static float randomFloat(float min, float max)
{
    return min + (max - min) * ((float)rand() / RAND_MAX);
}

ForestScene::ForestScene(Model* tree, Model* bush, Model* ground, Model* clock, Model* sphere,
    ShaderProgram* groundShader, ShaderProgram* treeShader, ShaderProgram* bushShader, ShaderProgram* clockShader, ShaderProgram* fireflyShader)
{
    this->clockShader = clockShader;
    flashlightOn = 1;

    litShaders.push_back(groundShader);
    litShaders.push_back(treeShader);
    litShaders.push_back(bushShader);

    srand((unsigned int)time(NULL));

    camera->setPosition(glm::vec3(0.0f, 0.1f, 3.0f), 100.0f, 270.0f);

    std::shared_ptr<TransformationComposite> groundTransformation = std::make_shared<TransformationComposite>();
    groundTransformation->add(std::make_shared<Translate>(0.0f, -0.7f, 0.0f));
    groundTransformation->add(std::make_shared<Scale>(3.0f, 1.0f, 2.0f));
    addObject(new DrawableObject(ground, groundShader, groundTransformation));

    // Forest has at least 74 trees (lecture)
    for (int i = 0; i < 80; i++)
    {
        std::shared_ptr<TransformationComposite> transformation = std::make_shared<TransformationComposite>();
        transformation->add(std::make_shared<Translate>(randomFloat(-2.8f, 2.8f), -0.7f, randomFloat(-1.8f, 1.8f)));
        transformation->add(std::make_shared<Rotate>(randomFloat(0.0f, 360.0f), 0.0f, 1.0f, 0.0f));
        transformation->add(std::make_shared<Scale>(randomFloat(0.05f, 0.09f)));
        addObject(new DrawableObject(tree, treeShader, transformation));
    }

    for (int i = 0; i < 60; i++)
    {
        std::shared_ptr<TransformationComposite> transformation = std::make_shared<TransformationComposite>();
        transformation->add(std::make_shared<Translate>(randomFloat(-2.9f, 2.9f), -0.7f, randomFloat(-1.9f, 1.9f)));
        transformation->add(std::make_shared<Rotate>(randomFloat(0.0f, 360.0f), 0.0f, 1.0f, 0.0f));
        transformation->add(std::make_shared<Scale>(randomFloat(0.15f, 0.3f)));
        addObject(new DrawableObject(bush, bushShader, transformation));
    }

    std::shared_ptr<TransformationComposite> clockTransformation = std::make_shared<TransformationComposite>();
    clockTransformation->add(std::make_shared<Translate>(0.0f, 0.4f, -2.1f));
    clockTransformation->add(std::make_shared<Scale>(0.4f, 0.4f, -0.4f));
    addObject(new DrawableObject(clock, clockShader, clockTransformation));

    for (int i = 0; i < 10; i++)
    {
        std::shared_ptr<TransformationComposite> transformation = std::make_shared<TransformationComposite>();
        transformation->add(std::make_shared<Translate>(randomFloat(-2.6f, 2.6f), randomFloat(-0.55f, -0.3f), randomFloat(-1.7f, 1.7f)));
        transformation->add(std::make_shared<Bounce>(0.05f, randomFloat(60.0f, 120.0f), randomFloat(0.0f, 360.0f)));
        fireflies.push_back(transformation);

        std::shared_ptr<TransformationComposite> fireflyTransformation = std::make_shared<TransformationComposite>();
        fireflyTransformation->add(transformation);
        fireflyTransformation->add(std::make_shared<Scale>(0.012f));
        addObject(new DrawableObject(sphere, fireflyShader, fireflyTransformation));

        Light firefly(POINT_LIGHT, glm::vec4(1.0f, 0.7f, 0.3f, 1.0f), glm::vec4(0.5f, 0.35f, 0.15f, 1.0f));
        firefly.setAttenuation(1.0f, 3.0f, 20.0f);
        lights.push_back(firefly);
    }

    Light moon(DIRECTIONAL_LIGHT, glm::vec4(0.1f, 0.1f, 0.2f, 1.0f), glm::vec4(0.05f, 0.05f, 0.1f, 1.0f));
    moon.direction = glm::vec3(0.3f, -1.0f, -0.4f);
    lights.push_back(moon);

    // Flashlight is the last light
    Light flashlight(SPOT_LIGHT, glm::vec4(0.8f, 0.85f, 1.0f, 1.0f), glm::vec4(0.4f, 0.425f, 0.5f, 1.0f));
    flashlight.setAttenuation(1.0f, 0.1f, 0.05f);
    flashlight.setCone(8.0f, 15.0f);
    lights.push_back(flashlight);
}

void ForestScene::draw()
{
    time_t now = time(NULL);
    tm* localTime = localtime(&now);

    clockShader->setShaderProgram();
    clockShader->send("hours", (float)(localTime->tm_hour % 12));
    clockShader->send("minutes", (float)localTime->tm_min);
    clockShader->send("seconds", (float)localTime->tm_sec);
    clockShader->stop();

    for (int i = 0; i < (int)fireflies.size(); i++)
    {
        lights[i].position = fireflies[i]->getMatrix() * glm::vec4(0.0f, 0.0f, 0.0f, 1.0f);
    }

    Light& flashlight = lights[lights.size() - 1];
    flashlight.position = glm::vec4(camera->getEye(), 1.0f);
    flashlight.direction = camera->getTarget();

    int numberOfLights = (int)lights.size();
    if (flashlightOn == 0)
    {
        numberOfLights--;
    }

    for (ShaderProgram* shader : litShaders)
    {
        shader->setShaderProgram();
        for (int i = 0; i < numberOfLights; i++)
        {
            lights[i].send(shader, i);
        }
        shader->send("numberOfLights", numberOfLights);
        shader->stop();
    }

    Scene::draw();
}

void ForestScene::onKey(int key)
{
    if (key == GLFW_KEY_F)
    {
        flashlightOn = 1 - flashlightOn;
        printf("Forest: flashlight %s\n", flashlightOn == 1 ? "on" : "off");
    }
    else
    {
        Scene::onKey(key);
    }
}
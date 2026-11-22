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

    camera->setPosition(glm::vec3(0.0f, 0.0f, 1.8f), 100.0f, 270.0f);

    std::shared_ptr<TransformationComposite> groundTransformation = std::make_shared<TransformationComposite>();
    groundTransformation->add(std::make_shared<Translate>(0.0f, -0.7f, 0.0f));
    groundTransformation->add(std::make_shared<Scale>(0.95f, 1.0f, 0.6f));
    addObject(new DrawableObject(ground, groundShader, groundTransformation));

    for (int i = 0; i < 12; i++)
    {
        std::shared_ptr<TransformationComposite> transformation = std::make_shared<TransformationComposite>();
        transformation->add(std::make_shared<Translate>(randomFloat(-0.85f, 0.85f), -0.7f, randomFloat(-0.5f, 0.5f)));
        transformation->add(std::make_shared<Rotate>(randomFloat(0.0f, 360.0f), 0.0f, 1.0f, 0.0f));
        transformation->add(std::make_shared<Scale>(randomFloat(0.05f, 0.09f)));
        addObject(new DrawableObject(tree, treeShader, transformation));
    }

    for (int i = 0; i < 30; i++)
    {
        std::shared_ptr<TransformationComposite> transformation = std::make_shared<TransformationComposite>();
        transformation->add(std::make_shared<Translate>(randomFloat(-0.9f, 0.9f), -0.7f, randomFloat(-0.55f, 0.55f)));
        transformation->add(std::make_shared<Rotate>(randomFloat(0.0f, 360.0f), 0.0f, 1.0f, 0.0f));
        transformation->add(std::make_shared<Scale>(randomFloat(0.15f, 0.3f)));
        addObject(new DrawableObject(bush, bushShader, transformation));
    }

    std::shared_ptr<TransformationComposite> clockTransformation = std::make_shared<TransformationComposite>();
    clockTransformation->add(std::make_shared<Translate>(0.0f, 0.3f, -0.55f));
    clockTransformation->add(std::make_shared<Scale>(0.3f, 0.3f, -0.3f));
    addObject(new DrawableObject(clock, clockShader, clockTransformation));

    for (int i = 0; i < 10; i++)
    {
        std::shared_ptr<TransformationComposite> transformation = std::make_shared<TransformationComposite>();
        transformation->add(std::make_shared<Translate>(randomFloat(-0.8f, 0.8f), randomFloat(-0.55f, -0.3f), randomFloat(-0.5f, 0.5f)));
        transformation->add(std::make_shared<Bounce>(0.05f, randomFloat(60.0f, 120.0f), randomFloat(0.0f, 360.0f)));
        fireflies.push_back(transformation);

        std::shared_ptr<TransformationComposite> fireflyTransformation = std::make_shared<TransformationComposite>();
        fireflyTransformation->add(transformation);
        fireflyTransformation->add(std::make_shared<Scale>(0.012f));
        addObject(new DrawableObject(sphere, fireflyShader, fireflyTransformation));
    }
}

void ForestScene::draw()
{
    time_t now = time(NULL);
    tm* localTime = localtime(&now);

    clockShader->use();
    clockShader->setFloat("hours", (float)(localTime->tm_hour % 12));
    clockShader->setFloat("minutes", (float)localTime->tm_min);
    clockShader->setFloat("seconds", (float)localTime->tm_sec);
    clockShader->stop();

    for (ShaderProgram* shader : litShaders)
    {
        shader->use();
        for (int i = 0; i < (int)fireflies.size(); i++)
        {
            glm::vec3 position = glm::vec3(fireflies[i]->getMatrix() * glm::vec4(0.0f, 0.0f, 0.0f, 1.0f));
            std::string name = "lightPositions[" + std::to_string(i) + "]";
            shader->setVec3(name.c_str(), position);
        }
        shader->setInt("flashlightOn", flashlightOn);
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
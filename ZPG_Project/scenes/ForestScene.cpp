#define _CRT_SECURE_NO_WARNINGS

#include "ForestScene.h"
#include "../transformations/TransformationComposite.h"
#include "../transformations/Translate.h"
#include "../transformations/Rotate.h"
#include "../transformations/Scale.h"

#include <stdlib.h>
#include <time.h>

static float randomFloat(float min, float max)
{
    return min + (max - min) * ((float)rand() / RAND_MAX);
}

ForestScene::ForestScene(Model* tree, Model* bush, Model* ground, Model* clock, ShaderProgram* shaderProgram, ShaderProgram* treeShader, ShaderProgram* bushShader, ShaderProgram* clockShader)
{
    this->clockShader = clockShader;

    srand((unsigned int)time(NULL));

    std::shared_ptr<Rotate> view = std::make_shared<Rotate>(-25.0f, 1.0f, 0.0f, 0.0f);

    std::shared_ptr<TransformationComposite> groundTransformation = std::make_shared<TransformationComposite>();
    groundTransformation->add(view);
    groundTransformation->add(std::make_shared<Translate>(0.0f, -0.7f, 0.0f));
    groundTransformation->add(std::make_shared<Scale>(0.95f, 1.0f, 0.6f));
    addObject(new DrawableObject(ground, shaderProgram, groundTransformation));

    for (int i = 0; i < 12; i++)
    {
        std::shared_ptr<TransformationComposite> transformation = std::make_shared<TransformationComposite>();
        transformation->add(view);
        transformation->add(std::make_shared<Translate>(randomFloat(-0.85f, 0.85f), -0.7f, randomFloat(-0.5f, 0.5f)));
        transformation->add(std::make_shared<Rotate>(randomFloat(0.0f, 360.0f), 0.0f, 1.0f, 0.0f));
        transformation->add(std::make_shared<Scale>(randomFloat(0.05f, 0.09f)));
        addObject(new DrawableObject(tree, treeShader, transformation));
    }

    for (int i = 0; i < 30; i++)
    {
        std::shared_ptr<TransformationComposite> transformation = std::make_shared<TransformationComposite>();
        transformation->add(view);
        transformation->add(std::make_shared<Translate>(randomFloat(-0.9f, 0.9f), -0.7f, randomFloat(-0.55f, 0.55f)));
        transformation->add(std::make_shared<Rotate>(randomFloat(0.0f, 360.0f), 0.0f, 1.0f, 0.0f));
        transformation->add(std::make_shared<Scale>(randomFloat(0.15f, 0.3f)));
        addObject(new DrawableObject(bush, bushShader, transformation));
    }

    std::shared_ptr<TransformationComposite> clockTransformation = std::make_shared<TransformationComposite>();
    clockTransformation->add(view);
    clockTransformation->add(std::make_shared<Translate>(0.0f, 0.3f, -0.55f));
    clockTransformation->add(std::make_shared<Scale>(0.3f, 0.3f, -0.3f));
    addObject(new DrawableObject(clock, clockShader, clockTransformation));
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

    Scene::draw();
}
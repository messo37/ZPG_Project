#define _CRT_SECURE_NO_WARNINGS

#include <scenes/ForestScene.h>
#include <transformations/TransformationComposite.h>
#include <transformations/Translate.h>
#include <transformations/Rotate.h>
#include <transformations/Scale.h>

#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <stdio.h>

#include <stdlib.h>
#include <time.h>

static float randomFloat(float min, float max)
{
    return min + (max - min) * ((float)rand() / RAND_MAX);
}

ForestScene::ForestScene(Model* tree, Model* bush, Model* ground, Model* clock, Model* sphere, Model* moon, Model* lamp,
    ShaderProgram* groundShader, ShaderProgram* treeShader, ShaderProgram* bushShader, ShaderProgram* clockShader,
    ShaderProgram* fireflyShader, ShaderProgram* moonShader, ShaderProgram* lampShader, Texture* lampTexture)
{
    this->clockShader = clockShader;
    flashlightOn = 1;
    spotMode = 2;
    fireflyCount = 10;
    caughtFireflies = 0;

    litShaders.push_back(groundShader);
    litShaders.push_back(treeShader);
    litShaders.push_back(bushShader);
    litShaders.push_back(lampShader);

    srand((unsigned int)time(NULL));

    camera->setPosition(glm::vec3(0.0f, 0.1f, 3.0f), 100.0f, 270.0f);

    std::shared_ptr<TransformationComposite> groundTransformation = std::make_shared<TransformationComposite>();
    groundTransformation->add(std::make_shared<Translate>(0.0f, -0.7f, 0.0f));
    groundTransformation->add(std::make_shared<Scale>(3.0f, 1.0f, 2.0f));
    // Materials: ra, rd, rs, h (grass and leaves are matte, almost no specular highlight)
    Material grassMaterial(glm::vec3(1.0f), glm::vec3(1.0f), glm::vec3(0.2f), 16.0f);
    Material leafMaterial(glm::vec3(1.0f), glm::vec3(1.0f), glm::vec3(0.5f), 16.0f);

    DrawableObject* groundObject = new DrawableObject(ground, groundShader, groundTransformation);
    groundObject->setMaterial(grassMaterial);
    addObject(groundObject);

    // Forest has at least 74 trees (lecture)
    for (int i = 0; i < 80; i++)
    {
        std::shared_ptr<TransformationComposite> transformation = std::make_shared<TransformationComposite>();
        transformation->add(std::make_shared<Translate>(randomFloat(-2.8f, 2.8f), -0.7f, randomFloat(-1.8f, 1.8f)));
        transformation->add(std::make_shared<Rotate>(randomFloat(0.0f, 360.0f), 0.0f, 1.0f, 0.0f));
        transformation->add(std::make_shared<Scale>(randomFloat(0.05f, 0.09f)));
        DrawableObject* treeObject = new DrawableObject(tree, treeShader, transformation);
        treeObject->setMaterial(leafMaterial);
        addObject(treeObject);
    }

    for (int i = 0; i < 60; i++)
    {
        std::shared_ptr<TransformationComposite> transformation = std::make_shared<TransformationComposite>();
        transformation->add(std::make_shared<Translate>(randomFloat(-2.9f, 2.9f), -0.7f, randomFloat(-1.9f, 1.9f)));
        transformation->add(std::make_shared<Rotate>(randomFloat(0.0f, 360.0f), 0.0f, 1.0f, 0.0f));
        transformation->add(std::make_shared<Scale>(randomFloat(0.15f, 0.3f)));
        DrawableObject* bushObject = new DrawableObject(bush, bushShader, transformation);
        bushObject->setMaterial(leafMaterial);
        addObject(bushObject);
    }

    std::shared_ptr<TransformationComposite> clockTransformation = std::make_shared<TransformationComposite>();
    clockTransformation->add(std::make_shared<Translate>(0.0f, 0.4f, -2.1f));
    clockTransformation->add(std::make_shared<Scale>(0.4f, 0.4f, -0.4f));
    addObject(new DrawableObject(clock, clockShader, clockTransformation));

    // Fireflies = point lights with random movement
    for (int i = 0; i < fireflyCount; i++)
    {
        std::shared_ptr<RandomMovement> movement = std::make_shared<RandomMovement>(
            glm::vec3(-2.7f, -0.6f, -1.8f), glm::vec3(2.7f, -0.15f, 1.8f), randomFloat(0.003f, 0.008f));

        std::shared_ptr<TransformationComposite> transformation = std::make_shared<TransformationComposite>();
        transformation->add(movement);
        transformation->add(std::make_shared<Scale>(0.02f));

        DrawableObject* firefly = new DrawableObject(sphere, fireflyShader, transformation);
        addObject(firefly);
        fireflyObjects.push_back(firefly);
        fireflyMovements.push_back(movement);

        Light fireflyLight(POINT_LIGHT, glm::vec4(1.0f, 0.8f, 0.3f, 1.0f), glm::vec4(0.5f, 0.4f, 0.15f, 1.0f));
        fireflyLight.setAttenuation(1.0f, 3.0f, 20.0f);
        lights.push_back(fireflyLight);
    }

    // Moon = directional light, the model shows where the light comes from
    glm::vec3 moonPosition = glm::vec3(-4.0f, 2.5f, -12.0f);
    std::shared_ptr<TransformationComposite> moonTransformation = std::make_shared<TransformationComposite>();
    moonTransformation->add(std::make_shared<Translate>(moonPosition.x, moonPosition.y, moonPosition.z));
    moonTransformation->add(std::make_shared<Scale>(0.6f));
    addObject(new DrawableObject(moon, moonShader, moonTransformation));

    Light moonLight(DIRECTIONAL_LIGHT, glm::vec4(0.12f, 0.12f, 0.22f, 1.0f), glm::vec4(0.06f, 0.06f, 0.11f, 1.0f));
    moonLight.direction = glm::normalize(-moonPosition);
    lights.push_back(moonLight);

    // Street lamps with a bulb = point lights
    addLamp(lamp, lampShader, lampTexture, sphere, fireflyShader, -1.2f, 0.6f);
    addLamp(lamp, lampShader, lampTexture, sphere, fireflyShader, 1.5f, -0.8f);

    // Flashlight is the last light
    Light flashlight(SPOT_LIGHT, glm::vec4(0.8f, 0.85f, 1.0f, 1.0f), glm::vec4(0.4f, 0.425f, 0.5f, 1.0f));
    flashlight.setAttenuation(1.0f, 0.1f, 0.05f);
    flashlight.setCone(8.0f, 15.0f);
    lights.push_back(flashlight);

    for (ShaderProgram* shader : litShaders)
    {
        shader->setShaderProgram();
        shader->send("ambientStrength", 0.1f);
        shader->stop();
    }
}

void ForestScene::addLamp(Model* lamp, ShaderProgram* lampShader, Texture* lampTexture, Model* sphere, ShaderProgram* bulbShader, float x, float z)
{
    float size = 0.8f;

    std::shared_ptr<TransformationComposite> transformation = std::make_shared<TransformationComposite>();
    transformation->add(std::make_shared<Translate>(x, -0.7f, z));
    transformation->add(std::make_shared<Scale>(size));
    addObject(new DrawableObject(lamp, lampShader, transformation, lampTexture));

    // Bulb under the lampshade = small sphere with a constant shader + point light
    glm::vec3 bulbPosition = glm::vec3(x - 0.06f * size, -0.7f + 0.67f * size, z + 0.06f * size);

    std::shared_ptr<TransformationComposite> bulbTransformation = std::make_shared<TransformationComposite>();
    bulbTransformation->add(std::make_shared<Translate>(bulbPosition.x, bulbPosition.y, bulbPosition.z));
    bulbTransformation->add(std::make_shared<Scale>(0.025f));
    addObject(new DrawableObject(sphere, bulbShader, bulbTransformation));

    Light bulb(POINT_LIGHT, glm::vec4(1.0f, 0.75f, 0.4f, 1.0f), glm::vec4(0.3f, 0.22f, 0.12f, 1.0f));
    bulb.position = glm::vec4(bulbPosition, 1.0f);
    bulb.setAttenuation(1.0f, 1.0f, 3.0f);
    lights.push_back(bulb);
}

void ForestScene::catchFirefly(int index)
{
    removeObject(fireflyObjects[index]);
    fireflyObjects.erase(fireflyObjects.begin() + index);
    fireflyMovements.erase(fireflyMovements.begin() + index);
    lights.erase(lights.begin() + index);

    caughtFireflies++;
    printf("Firefly caught! %d / %d\n", caughtFireflies, fireflyCount);
    if (fireflyObjects.empty())
    {
        printf("All fireflies caught - you win!\n");
    }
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

    for (int i = 0; i < (int)fireflyMovements.size(); i++)
    {
        fireflyMovements[i]->update();
        lights[i].position = fireflyMovements[i]->getMatrix() * glm::vec4(0.0f, 0.0f, 0.0f, 1.0f);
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
        shader->send("spotMode", spotMode);
        shader->stop();
    }

    Scene::draw();
}

void ForestScene::onKey(int key)
{
    Light& flashlight = lights[lights.size() - 1];

    if (key == GLFW_KEY_F)
    {
        flashlightOn = 1 - flashlightOn;
        printf("Forest: flashlight %s\n", flashlightOn == 1 ? "on" : "off");
    }
    else if (key == GLFW_KEY_B)
    {
        // Phong vs. Blinn specular for the flashlight
        flashlight.useBlinn = 1 - flashlight.useBlinn;
        printf("Flashlight specular: %s\n", flashlight.useBlinn == 1 ? "Blinn" : "Phong");
    }
    else if (key == GLFW_KEY_G)
    {
        const char* spotNames[3] = { "hard edge", "linear from the center", "soft edge (alpha, beta)" };
        spotMode = (spotMode + 1) % 3;
        printf("Flashlight cone: %s\n", spotNames[spotMode]);
    }
    else if ((key == GLFW_KEY_EQUAL || key == GLFW_KEY_KP_ADD) && flashlight.outerAngle < 40.0f)
    {
        flashlight.setCone(flashlight.outerAngle * 0.6f + 1.2f, flashlight.outerAngle + 2.0f);
        printf("Flashlight angle: %.0f deg (inner %.1f deg)\n", flashlight.outerAngle, flashlight.innerAngle);
    }
    else if ((key == GLFW_KEY_MINUS || key == GLFW_KEY_KP_SUBTRACT) && flashlight.outerAngle > 6.0f)
    {
        flashlight.setCone(flashlight.outerAngle * 0.6f - 1.2f, flashlight.outerAngle - 2.0f);
        printf("Flashlight angle: %.0f deg (inner %.1f deg)\n", flashlight.outerAngle, flashlight.innerAngle);
    }
    else
    {
        Scene::onKey(key);
    }
}

void ForestScene::onClick(int id, glm::vec3 worldPosition)
{
    // Game: catch the fireflies by clicking on them (select mode)
    if (mode == 0)
    {
        for (int i = 0; i < (int)fireflyObjects.size(); i++)
        {
            if (fireflyObjects[i]->getID() == id)
            {
                catchFirefly(i);
                return;
            }
        }
    }

    Scene::onClick(id, worldPosition);
}

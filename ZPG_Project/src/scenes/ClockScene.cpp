#define _CRT_SECURE_NO_WARNINGS

#include <scenes/ClockScene.h>
#include <transformations/Scale.h>

#include <time.h>

ClockScene::ClockScene(Model* clock, ShaderProgram* clockShader)
{
    this->clockShader = clockShader;

    camera->setPosition(glm::vec3(0.0f, 0.0f, 2.5f), 90.0f, 270.0f);

    addObject(new DrawableObject(clock, clockShader, std::make_shared<Scale>(1.0f, 1.0f, -1.0f)));
}

void ClockScene::draw()
{
    time_t now = time(NULL);
    tm* localTime = localtime(&now);

    clockShader->setShaderProgram();
    clockShader->send("hours", (float)(localTime->tm_hour % 12));
    clockShader->send("minutes", (float)localTime->tm_min);
    clockShader->send("seconds", (float)localTime->tm_sec);
    clockShader->stop();

    Scene::draw();
}
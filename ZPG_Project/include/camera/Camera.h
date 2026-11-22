#pragma once

#include <observer/Subject.h>
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/mat4x4.hpp>

class Camera : public Subject
{
private:
    glm::vec3 eye;
    glm::vec3 target;
    glm::vec3 up;

    float alpha;
    float fi;

    float fov;
    float aspect;
    glm::vec2 resolution;
    float speed;

    void updateTarget();

public:
    Camera();

    void setPosition(glm::vec3 eye, float alpha, float fi);
    void setSpeed(float speed);
    void setFov(float fov);
    void setAspect(float aspect);
    void setResolution(int width, int height);

    float getFov();
    glm::vec2 getResolution();
    glm::vec3 getEye();
    glm::vec3 getTarget();
    glm::mat4 getCamera();
    glm::mat4 getProjection();

    void toFront(float deltaTime);
    void toBack(float deltaTime);
    void toLeft(float deltaTime);
    void toRight(float deltaTime);
    void rotate(float deltaAlpha, float deltaFi);
};
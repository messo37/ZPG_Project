#pragma once

#include <camera/Camera.h>

struct GLFWwindow;

class CameraController
{
private:
    GLFWwindow* window;
    double lastMouseX;
    double lastMouseY;

public:
    CameraController(GLFWwindow* window);

    void update(Camera* camera, float deltaTime);
};
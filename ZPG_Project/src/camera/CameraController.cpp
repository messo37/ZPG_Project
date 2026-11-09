#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include <camera/CameraController.h>

CameraController::CameraController(GLFWwindow* window)
{
    this->window = window;
    glfwGetCursorPos(window, &lastMouseX, &lastMouseY);
}

void CameraController::update(Camera* camera, float deltaTime)
{
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
    {
        camera->toFront(deltaTime);
    }
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
    {
        camera->toBack(deltaTime);
    }
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
    {
        camera->toLeft(deltaTime);
    }
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
    {
        camera->toRight(deltaTime);
    }

    float rotateSpeed = 60.0f * deltaTime;
    if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS)
    {
        camera->rotate(0.0f, -rotateSpeed);
    }
    if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS)
    {
        camera->rotate(0.0f, rotateSpeed);
    }
    if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS)
    {
        camera->rotate(-rotateSpeed, 0.0f);
    }
    if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS)
    {
        camera->rotate(rotateSpeed, 0.0f);
    }

    double mouseX, mouseY;
    glfwGetCursorPos(window, &mouseX, &mouseY);
    if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_RIGHT) == GLFW_PRESS)
    {
        float mouseSpeed = 0.2f;
        camera->rotate((float)(mouseY - lastMouseY) * mouseSpeed, (float)(mouseX - lastMouseX) * mouseSpeed);
    }
    lastMouseX = mouseX;
    lastMouseY = mouseY;
}
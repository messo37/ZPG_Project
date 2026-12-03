#include <transformations/DynamicRotate.h>
#include <GLFW/glfw3.h>
#include <glm/gtc/matrix_transform.hpp>

DynamicRotate::DynamicRotate(float speed, float axisX, float axisY, float axisZ) 
{
    this->speed = speed;
    axis = glm::vec3(axisX, axisY, axisZ);
}

glm::mat4 DynamicRotate::getMatrix() 
{
    // angle grows with time = rotation all the time
    float angle = speed * (float)glfwGetTime();
    return glm::rotate(glm::mat4(1.0f), glm::radians(angle), axis);
}
#include <transformations/Bounce.h>
#include <GLFW/glfw3.h>
#include <glm/gtc/matrix_transform.hpp>

Bounce::Bounce(float height, float speed, float phase)
{
    this->height = height;
    this->speed = speed;
    this->phase = phase;
}

glm::mat4 Bounce::getMatrix()
{
    float y = height * sin(glm::radians(speed * (float)glfwGetTime() + phase));
    return glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, y, 0.0f));
}

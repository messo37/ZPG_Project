#include <transformations/LineMovement.h>
#include <GLFW/glfw3.h>
#include <glm/gtc/matrix_transform.hpp>
#include <math.h>

LineMovement::LineMovement(glm::vec3 start, glm::vec3 end, float speed)
{
    this->start = start;
    this->end = end;
    this->speed = speed;
    this->startTime = (float)glfwGetTime();
}

glm::mat4 LineMovement::getMatrix()
{
    // t goes 0 -> 1 -> 0 -> 1 ...
    float t = fmod(((float)glfwGetTime() - startTime) * speed, 2.0f);
    if (t > 1.0f)
    {
        t = 2.0f - t;
    }

    // Parametric line: p(t) = A + t * (B - A), t in <0, 1>
    glm::vec3 position = start + t * (end - start);
    return glm::translate(glm::mat4(1.0f), position);
}

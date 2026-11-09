#include <transformations/Rotate.h>
#include <glm/gtc/matrix_transform.hpp>

Rotate::Rotate(float angle, float axisX, float axisY, float axisZ) 
{
    matrix = glm::rotate(glm::mat4(1.0f), glm::radians(angle), glm::vec3(axisX, axisY, axisZ));
}

glm::mat4 Rotate::getMatrix() 
{
    return matrix;
}
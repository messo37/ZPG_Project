#include <transformations/Scale.h>
#include <glm/gtc/matrix_transform.hpp>

Scale::Scale(float size) 
{
    matrix = glm::scale(glm::mat4(1.0f), glm::vec3(size));
}

Scale::Scale(float x, float y, float z) 
{
    matrix = glm::scale(glm::mat4(1.0f), glm::vec3(x, y, z));
}

glm::mat4 Scale::getMatrix() 
{
    return matrix;
}
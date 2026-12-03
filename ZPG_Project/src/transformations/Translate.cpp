#include <transformations/Translate.h>
#include <glm/gtc/matrix_transform.hpp>

Translate::Translate(float x, float y, float z) 
{
    matrix = glm::translate(glm::mat4(1.0f), glm::vec3(x, y, z));
}

glm::mat4 Translate::getMatrix() 
{
    return matrix;
}

void Translate::setTranslation(float x, float y, float z)
{
    matrix = glm::translate(glm::mat4(1.0f), glm::vec3(x, y, z));
}

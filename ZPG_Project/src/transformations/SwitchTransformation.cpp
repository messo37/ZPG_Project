#include <transformations/SwitchTransformation.h>

SwitchTransformation::SwitchTransformation(glm::mat4 matrix)
{
    this->matrix = matrix;
    enabled = false;
}

void SwitchTransformation::toggle()
{
    enabled = !enabled;
}

bool SwitchTransformation::isEnabled()
{
    return enabled;
}

glm::mat4 SwitchTransformation::getMatrix()
{
    if (enabled)
    {
        return matrix;
    }
    return glm::mat4(1.0f);
}

#include <transformations/SwitchTransformation.h>

// Matrix that can be switched on and off (identity when off), used for tests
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

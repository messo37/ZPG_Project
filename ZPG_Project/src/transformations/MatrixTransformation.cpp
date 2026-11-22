#include <transformations/MatrixTransformation.h>

MatrixTransformation::MatrixTransformation(glm::mat4 matrix)
{
    this->matrix = matrix;
}

glm::mat4 MatrixTransformation::getMatrix()
{
    return matrix;
}

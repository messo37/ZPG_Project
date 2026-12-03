#include <transformations/MatrixTransformation.h>

// Any 4x4 matrix as a transformation (used for copies of objects)
MatrixTransformation::MatrixTransformation(glm::mat4 matrix)
{
    this->matrix = matrix;
}

glm::mat4 MatrixTransformation::getMatrix()
{
    return matrix;
}

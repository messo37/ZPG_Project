#pragma once

#include <transformations/Transformation.h>

class MatrixTransformation : public Transformation
{
private:
    glm::mat4 matrix;

public:
    MatrixTransformation(glm::mat4 matrix);
    glm::mat4 getMatrix() override;
};

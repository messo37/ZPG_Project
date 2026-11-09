#pragma once

#include <transformations/Transformation.h>

class Rotate : public Transformation 
{
private:
    glm::mat4 matrix;

public:
    Rotate(float angle, float axisX, float axisY, float axisZ);
    glm::mat4 getMatrix() override;
};
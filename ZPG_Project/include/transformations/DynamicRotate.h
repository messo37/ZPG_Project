#pragma once

#include <transformations/Transformation.h>
#include <glm/vec3.hpp>

class DynamicRotate : public Transformation 
{
private:
    float speed;
    glm::vec3 axis;

public:
    DynamicRotate(float speed, float axisX, float axisY, float axisZ);
    glm::mat4 getMatrix() override;
};
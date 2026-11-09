#pragma once

#include <transformations/Transformation.h>

class Scale : public Transformation 
{
private:
    glm::mat4 matrix;

public:
    Scale(float size);
    Scale(float x, float y, float z);
    glm::mat4 getMatrix() override;
};
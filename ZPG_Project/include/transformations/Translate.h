#pragma once

#include <transformations/Transformation.h>

class Translate : public Transformation 
{
private:
    glm::mat4 matrix;

public:
    Translate(float x, float y, float z);
    void setTranslation(float x, float y, float z);
    glm::mat4 getMatrix() override;
};
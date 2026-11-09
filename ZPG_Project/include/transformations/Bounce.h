#pragma once

#include <transformations/Transformation.h>

class Bounce : public Transformation
{
private:
    float height;
    float speed;
    float phase;

public:
    Bounce(float height, float speed, float phase);
    glm::mat4 getMatrix() override;
};

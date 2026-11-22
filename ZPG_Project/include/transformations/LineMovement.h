#pragma once

#include <transformations/Transformation.h>
#include <glm/vec3.hpp>

class LineMovement : public Transformation
{
private:
    glm::vec3 A;
    glm::vec3 B;
    float t;
    float delta;

public:
    LineMovement(glm::vec3 A, glm::vec3 B, float delta);
    void update();
    glm::mat4 getMatrix() override;
};

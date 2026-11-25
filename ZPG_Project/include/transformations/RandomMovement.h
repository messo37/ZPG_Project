#pragma once

#include <transformations/Transformation.h>
#include <glm/vec3.hpp>

class RandomMovement : public Transformation
{
private:
    glm::vec3 minimum;
    glm::vec3 maximum;
    glm::vec3 A;
    glm::vec3 B;
    float t;
    float delta;

    glm::vec3 randomPoint();

public:
    RandomMovement(glm::vec3 minimum, glm::vec3 maximum, float delta);
    void update();
    glm::mat4 getMatrix() override;
};

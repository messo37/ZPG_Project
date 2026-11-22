#pragma once

#include <transformations/Transformation.h>
#include <glm/vec3.hpp>

class LineMovement : public Transformation
{
private:
    glm::vec3 start;
    glm::vec3 end;
    float speed;
    float startTime;

public:
    LineMovement(glm::vec3 start, glm::vec3 end, float speed);
    glm::mat4 getMatrix() override;
};

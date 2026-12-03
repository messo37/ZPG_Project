#include <transformations/LineMovement.h>
#include <glm/gtc/matrix_transform.hpp>

LineMovement::LineMovement(glm::vec3 A, glm::vec3 B, float delta)
{
    this->A = A;
    this->B = B;
    this->delta = delta;
    t = 0.0f;
}

void LineMovement::update()
{
    // t goes from 0 to 1 and back
    t += delta;
    if (t >= 1.0f || t <= 0.0f)
    {
        delta *= -1;
        t = glm::clamp(t, 0.0f, 1.0f);
    }
}

glm::mat4 LineMovement::getMatrix()
{
    // Parametric line: P(t) = A + (B - A) * t, t in <0, 1>
    glm::vec3 point = A + (B - A) * t;
    return glm::translate(glm::mat4(1.0f), point);
}

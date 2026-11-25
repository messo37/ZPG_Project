#include <transformations/RandomMovement.h>
#include <glm/gtc/matrix_transform.hpp>
#include <stdlib.h>

RandomMovement::RandomMovement(glm::vec3 minimum, glm::vec3 maximum, float delta)
{
    this->minimum = minimum;
    this->maximum = maximum;
    this->delta = delta;
    A = randomPoint();
    B = randomPoint();
    t = 0.0f;
}

glm::vec3 RandomMovement::randomPoint()
{
    glm::vec3 r = glm::vec3((float)rand() / RAND_MAX, (float)rand() / RAND_MAX, (float)rand() / RAND_MAX);
    return minimum + (maximum - minimum) * r;
}

void RandomMovement::update()
{
    t += delta;
    if (t >= 1.0f)
    {
        // Target reached, fly to a new random point
        A = B;
        B = randomPoint();
        t = 0.0f;
    }
}

glm::mat4 RandomMovement::getMatrix()
{
    // Parametric line: P(t) = A + (B - A) * t, t in <0, 1>
    glm::vec3 point = A + (B - A) * t;
    return glm::translate(glm::mat4(1.0f), point);
}

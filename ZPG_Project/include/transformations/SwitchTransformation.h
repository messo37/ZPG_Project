#pragma once

#include <transformations/Transformation.h>

class SwitchTransformation : public Transformation
{
private:
    glm::mat4 matrix;
    bool enabled;

public:
    SwitchTransformation(glm::mat4 matrix);
    void toggle();
    bool isEnabled();
    glm::mat4 getMatrix() override;
};

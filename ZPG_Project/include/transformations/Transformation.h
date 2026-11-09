#pragma once

#include <glm/mat4x4.hpp>

class Transformation 
{
public:
    virtual ~Transformation() {}
    virtual glm::mat4 getMatrix() = 0;
};
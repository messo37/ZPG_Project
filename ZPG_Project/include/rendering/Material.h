#pragma once

#include <rendering/ShaderProgram.h>
#include <glm/vec3.hpp>

// Material of an object for the Phong lighting model (lecture):
// I = ra * Ia + sum(rd * Id * (l . n) + rs * Is * (r . v)^h)
class Material
{
public:
    glm::vec3 ra; // ambient reflection coefficient
    glm::vec3 rd; // diffuse reflection coefficient
    glm::vec3 rs; // specular reflection coefficient
    float h;      // shininess

    Material();
    Material(glm::vec3 ra, glm::vec3 rd, glm::vec3 rs, float h);

    void send(ShaderProgram* shader);
};

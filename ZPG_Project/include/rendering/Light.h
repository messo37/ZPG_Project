#pragma once

#include <rendering/ShaderProgram.h>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>

// Same numbers as #define in the shaders
enum LightType
{
    POINT_LIGHT = 0,
    DIRECTIONAL_LIGHT = 1,
    SPOT_LIGHT = 2
};

class Light
{
public:
    int type;
    glm::vec4 position;
    glm::vec3 direction;
    glm::vec4 diffuse;
    glm::vec4 specular;
    float constantAttenuation;
    float linearAttenuation;
    float quadraticAttenuation;
    float innerAngle;
    float outerAngle;
    float shininess;
    int useBlinn;

    Light(int type, glm::vec4 diffuse, glm::vec4 specular);

    void setAttenuation(float constant, float linear, float quadratic);
    void setCone(float innerAngle, float outerAngle);
    void send(ShaderProgram* shader, int index);
};

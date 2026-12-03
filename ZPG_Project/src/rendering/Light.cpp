#include <rendering/Light.h>
#include <glm/glm.hpp>
#include <string>

Light::Light(int type, glm::vec4 diffuse, glm::vec4 specular)
{
    this->type = type;
    this->diffuse = diffuse;
    this->specular = specular;
    position = glm::vec4(0.0f, 0.0f, 0.0f, 1.0f);
    direction = glm::vec3(0.0f, -1.0f, 0.0f);
    constantAttenuation = 1.0f;
    linearAttenuation = 0.0f;
    quadraticAttenuation = 0.0f;
    innerAngle = 10.0f;
    outerAngle = 15.0f;
    useBlinn = 0;
}

void Light::setAttenuation(float constant, float linear, float quadratic)
{
    constantAttenuation = constant;
    linearAttenuation = linear;
    quadraticAttenuation = quadratic;
}

void Light::setCone(float innerAngle, float outerAngle)
{
    this->innerAngle = innerAngle;
    this->outerAngle = outerAngle;
}

// Sends the light to the shader as lights[index] (struct Light in the fragment shader)
void Light::send(ShaderProgram* shader, int index)
{
    std::string name = "lights[" + std::to_string(index) + "].";

    shader->send((name + "type").c_str(), type);
    shader->send((name + "position").c_str(), position);
    shader->send((name + "direction").c_str(), direction);
    shader->send((name + "diffuse").c_str(), diffuse);
    shader->send((name + "specular").c_str(), specular);
    shader->send((name + "constantAttenuation").c_str(), constantAttenuation);
    shader->send((name + "linearAttenuation").c_str(), linearAttenuation);
    shader->send((name + "quadraticAttenuation").c_str(), quadraticAttenuation);
    // cos of the angle, in the shader it is compared with dotLF
    shader->send((name + "innerCutoff").c_str(), glm::cos(glm::radians(innerAngle)));
    shader->send((name + "outerCutoff").c_str(), glm::cos(glm::radians(outerAngle)));
    shader->send((name + "useBlinn").c_str(), useBlinn);
}

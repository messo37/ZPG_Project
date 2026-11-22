#pragma once

#include <observer/Observer.h>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/mat3x3.hpp>
#include <glm/mat4x4.hpp>

class ShaderProgram : public Observer
{
private:
    unsigned int programID;

    glm::mat4 viewMatrix;
    glm::mat4 projectionMatrix;
    glm::vec3 cameraPosition;
    glm::vec3 cameraDirection;

public:
    ShaderProgram(const char* vertexFile, const char* fragmentFile);
    ~ShaderProgram();

    void setShaderProgram();
    void stop();

    void send(const char* name, const glm::mat4& matrix);
    void send(const char* name, const glm::mat3& matrix);
    void send(const char* name, const glm::vec4& vector);
    void send(const char* name, const glm::vec3& vector);
    void send(const char* name, float value);
    void send(const char* name, int value);

    void notify(Subject* subject) override;
};
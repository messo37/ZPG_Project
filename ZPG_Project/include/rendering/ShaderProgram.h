#pragma once

#include <observer/Observer.h>
#include <glm/vec3.hpp>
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

    void use();
    void stop();
    void setMatrix(const char* name, const glm::mat4& matrix);
    void setMatrix3(const char* name, const glm::mat3& matrix);
    void setVec3(const char* name, const glm::vec3& vector);
    void setFloat(const char* name, float value);
    void setInt(const char* name, int value);

    void notify(Subject* subject) override;
};
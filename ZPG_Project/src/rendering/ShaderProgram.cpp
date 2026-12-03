#include <glad/gl.h>
#include <rendering/ShaderProgram.h>
#include "Shader.h"
#include <camera/Camera.h>

#include <glm/gtc/type_ptr.hpp>
#include <iostream>

ShaderProgram::ShaderProgram(const char* vertexFile, const char* fragmentFile)
{
    viewMatrix = glm::mat4(1.0f);
    projectionMatrix = glm::mat4(1.0f);
    cameraPosition = glm::vec3(0.0f);
    cameraDirection = glm::vec3(0.0f, 0.0f, -1.0f);

    Shader vertexShader;
    vertexShader.load(vertexFile, GL_VERTEX_SHADER);

    Shader fragmentShader;
    fragmentShader.load(fragmentFile, GL_FRAGMENT_SHADER);

    // Shader program = vertex shader + fragment shader linked together
    programID = glCreateProgram();
    glAttachShader(programID, vertexShader.getID());
    glAttachShader(programID, fragmentShader.getID());
    glLinkProgram(programID);

    int success;
    glGetProgramiv(programID, GL_LINK_STATUS, &success);
    if (!success)
    {
        char infoLog[1024];
        glGetProgramInfoLog(programID, sizeof(infoLog), NULL, infoLog);
        std::cerr << "Shader program linking failed:\n" << infoLog << std::endl;
        exit(EXIT_FAILURE);
    }
}

ShaderProgram::~ShaderProgram()
{
    if (programID != 0)
    {
        glDeleteProgram(programID);
    }
}

// Use this program and send the camera matrices
void ShaderProgram::setShaderProgram()
{
    glUseProgram(programID);
    send("viewMatrix", viewMatrix);
    send("projectionMatrix", projectionMatrix);
    send("cameraPosition", cameraPosition);
    send("cameraDirection", cameraDirection);
}

void ShaderProgram::stop()
{
    glUseProgram(0);
}

void ShaderProgram::send(const char* name, const glm::mat4& matrix)
{
    GLint location = glGetUniformLocation(programID, name);
    if (location == -1)
    {
        std::cerr << "Uniform variable not found: " << name << std::endl;
        return;
    }
    // location, count, transpose, *value
    glUniformMatrix4fv(location, 1, GL_FALSE, glm::value_ptr(matrix));
}

void ShaderProgram::send(const char* name, const glm::mat3& matrix)
{
    GLint location = glGetUniformLocation(programID, name);
    if (location == -1)
    {
        return;
    }
    glUniformMatrix3fv(location, 1, GL_FALSE, glm::value_ptr(matrix));
}

void ShaderProgram::send(const char* name, const glm::vec4& vector)
{
    GLint location = glGetUniformLocation(programID, name);
    if (location == -1)
    {
        return;
    }
    glUniform4fv(location, 1, glm::value_ptr(vector));
}

void ShaderProgram::send(const char* name, const glm::vec3& vector)
{
    GLint location = glGetUniformLocation(programID, name);
    if (location == -1)
    {
        return;
    }
    glUniform3fv(location, 1, glm::value_ptr(vector));
}

void ShaderProgram::send(const char* name, float value)
{
    GLint location = glGetUniformLocation(programID, name);
    if (location == -1)
    {
        return;
    }
    glUniform1f(location, value);
}

void ShaderProgram::send(const char* name, int value)
{
    GLint location = glGetUniformLocation(programID, name);
    if (location == -1)
    {
        return;
    }
    glUniform1i(location, value);
}

// Observer: the camera has changed, keep its new matrices
void ShaderProgram::notify(Subject* subject)
{
    Camera* camera = dynamic_cast<Camera*>(subject);
    if (camera != nullptr)
    {
        viewMatrix = camera->getCamera();
        projectionMatrix = camera->getProjection();
        cameraPosition = camera->getEye();
        cameraDirection = camera->getTarget();
    }
}
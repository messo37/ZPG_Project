#include <glad/gl.h>
#include "Shader.h"

#include <fstream>
#include <sstream>
#include <string>
#include <iostream>

Shader::Shader() 
{
    shaderID = 0;
}

Shader::~Shader() 
{
    if (shaderID != 0) 
    {
        glDeleteShader(shaderID);
    }
}

void Shader::load(const char* filePath, unsigned int shaderType) 
{
    // Loading the contents of a file into a variable
    std::ifstream file(filePath);
    if (!file.is_open()) 
    {
        std::cerr << "Unable to open file " << filePath << std::endl;
        exit(EXIT_FAILURE);
    }

    std::stringstream buffer;
    buffer << file.rdbuf();
    std::string source = buffer.str();
    const char* sourceCode = source.c_str();

    // Set the shader source code
    shaderID = glCreateShader(shaderType);
    glShaderSource(shaderID, 1, &sourceCode, NULL);

    // Compile the shader source code
    glCompileShader(shaderID);

    // Check specialization/compilation status
    int success;
    glGetShaderiv(shaderID, GL_COMPILE_STATUS, &success);
    if (!success) 
    {
        char infoLog[1024];
        glGetShaderInfoLog(shaderID, sizeof(infoLog), NULL, infoLog);
        std::cerr << "Shader failed (" << filePath << "):\n" << infoLog << std::endl;
        exit(EXIT_FAILURE);
    }
}

unsigned int Shader::getID() 
{
    return shaderID;
}
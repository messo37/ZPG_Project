#pragma once

class Shader 
{
private:
    unsigned int shaderID;

public:
    Shader();
    ~Shader();

    void load(const char* filePath, unsigned int shaderType);
    unsigned int getID();
};
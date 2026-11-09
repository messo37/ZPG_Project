#pragma once

#include <rendering/Model.h>
#include <rendering/ShaderProgram.h>
#include <rendering/Texture.h>
#include <transformations/Transformation.h>
#include <memory>

class DrawableObject
{
private:
    Model* model;
    ShaderProgram* shaderProgram;
    std::shared_ptr<Transformation> transformation;
    Texture* texture;

public:
    DrawableObject(Model* model, ShaderProgram* shaderProgram, std::shared_ptr<Transformation> transformation, Texture* texture = nullptr);

    ShaderProgram* getShaderProgram();
    void setShaderProgram(ShaderProgram* shaderProgram);
    void draw();
};

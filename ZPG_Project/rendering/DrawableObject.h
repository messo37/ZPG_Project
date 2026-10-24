#pragma once

#include "Model.h"
#include "ShaderProgram.h"
#include "../transformations/Transformation.h"
#include <memory>

class DrawableObject
{
private:
    Model* model;
    ShaderProgram* shaderProgram;
    std::shared_ptr<Transformation> transformation;

public:
    DrawableObject(Model* model, ShaderProgram* shaderProgram, std::shared_ptr<Transformation> transformation);

    ShaderProgram* getShaderProgram();
    void setShaderProgram(ShaderProgram* shaderProgram);
    void draw();
};
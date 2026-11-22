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
    int id;

public:
    DrawableObject(Model* model, ShaderProgram* shaderProgram, std::shared_ptr<Transformation> transformation, Texture* texture = nullptr);

    ShaderProgram* getShaderProgram();
    void setShaderProgram(ShaderProgram* shaderProgram);
    int getID();
    glm::mat4 getMatrix();
    DrawableObject* createCopy(std::shared_ptr<Transformation> transformation);
    void setID(int id);
    void draw();
    void drawOutline(ShaderProgram* outlineShader);
};

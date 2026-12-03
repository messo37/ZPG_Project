#pragma once

#include <rendering/Model.h>
#include <rendering/ShaderProgram.h>
#include <rendering/Texture.h>
#include <rendering/Material.h>
#include <transformations/Transformation.h>
#include <memory>

class DrawableObject
{
private:
    Model* model;
    ShaderProgram* shaderProgram;
    std::shared_ptr<Transformation> transformation;
    Texture* texture;
    Material material;
    int id;

public:
    DrawableObject(Model* model, ShaderProgram* shaderProgram, std::shared_ptr<Transformation> transformation, Texture* texture = nullptr);

    ShaderProgram* getShaderProgram();
    void setShaderProgram(ShaderProgram* shaderProgram);
    int getID();
    glm::mat4 getMatrix();
    DrawableObject* createCopy(std::shared_ptr<Transformation> transformation);
    void setID(int id);
    void setMaterial(Material material);
    void draw();
    void drawOutline(ShaderProgram* outlineShader);
};

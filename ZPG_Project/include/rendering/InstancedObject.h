#pragma once

#include <rendering/Model.h>
#include <rendering/ShaderProgram.h>
#include <rendering/Material.h>
#include <glm/mat4x4.hpp>
#include <vector>

// Instancing (lecture 11, cv11): many copies of one model drawn with one draw call
// VBO1 = geometry of the model (in Model), VBO2 = model matrices of the instances
class InstancedObject
{
private:
    Model* model;
    ShaderProgram* shaderProgram;
    Material material;
    unsigned int VBO2;
    int instanceCount;

public:
    InstancedObject(Model* model, ShaderProgram* shaderProgram, const std::vector<glm::mat4>& modelMatrices);
    ~InstancedObject();

    void setModelMatrices(const std::vector<glm::mat4>& modelMatrices);
    void setMaterial(Material material);
    void draw();
};

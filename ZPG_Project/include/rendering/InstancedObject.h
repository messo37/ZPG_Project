#pragma once

#include <rendering/Model.h>
#include <rendering/ShaderProgram.h>
#include <rendering/Material.h>
#include <transformations/Transformation.h>
#include <glm/vec3.hpp>
#include <memory>
#include <vector>

// Instancing (lecture 11): many copies of one model drawn with one draw call
// VBO1 = geometry of the model (in Model), VBO2 = positions of the instances
class InstancedObject
{
private:
    Model* model;
    ShaderProgram* shaderProgram;
    std::shared_ptr<Transformation> transformation; // same for all instances (e.g. scale)
    Material material;
    unsigned int VBO2;
    int instanceCount;

public:
    InstancedObject(Model* model, ShaderProgram* shaderProgram, std::shared_ptr<Transformation> transformation, const std::vector<glm::vec3>& positions);
    ~InstancedObject();

    void setPositions(const std::vector<glm::vec3>& positions);
    void setMaterial(Material material);
    void draw();
};

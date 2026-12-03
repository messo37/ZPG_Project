#include <glad/gl.h>
#include <rendering/InstancedObject.h>

#include <glm/glm.hpp>

InstancedObject::InstancedObject(Model* model, ShaderProgram* shaderProgram, std::shared_ptr<Transformation> transformation, const std::vector<glm::vec3>& positions)
{
    this->model = model;
    this->shaderProgram = shaderProgram;
    this->transformation = transformation;
    instanceCount = 0;

    // VBO2 with the position of every instance
    glGenBuffers(1, &VBO2);
    setPositions(positions);
    model->setInstanceBuffer(VBO2);
}

InstancedObject::~InstancedObject()
{
    glDeleteBuffers(1, &VBO2);
}

void InstancedObject::setPositions(const std::vector<glm::vec3>& positions)
{
    instanceCount = (int)positions.size();
    glBindBuffer(GL_ARRAY_BUFFER, VBO2);
    glBufferData(GL_ARRAY_BUFFER, instanceCount * sizeof(glm::vec3), positions.data(), GL_DYNAMIC_DRAW);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
}

void InstancedObject::setMaterial(Material material)
{
    this->material = material;
}

void InstancedObject::draw()
{
    shaderProgram->setShaderProgram();
    glm::mat4 modelMatrix = transformation->getMatrix();
    glm::mat3 normalMatrix = glm::transpose(glm::inverse(glm::mat3(modelMatrix)));
    shaderProgram->send("modelMatrix", modelMatrix);
    shaderProgram->send("normalMatrix", normalMatrix);
    material.send(shaderProgram);

    // one draw call for all instances
    model->drawInstanced(instanceCount);
    shaderProgram->stop();
}

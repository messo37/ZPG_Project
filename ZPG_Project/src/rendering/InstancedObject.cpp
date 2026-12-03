#include <glad/gl.h>
#include <rendering/InstancedObject.h>

InstancedObject::InstancedObject(Model* model, ShaderProgram* shaderProgram, const std::vector<glm::mat4>& modelMatrices)
{
    this->model = model;
    this->shaderProgram = shaderProgram;
    instanceCount = 0;

    // VBO2 with the model matrix of every instance
    glGenBuffers(1, &VBO2);
    setModelMatrices(modelMatrices);
    model->setInstanceBuffer(VBO2);
}

InstancedObject::~InstancedObject()
{
    glDeleteBuffers(1, &VBO2);
}

void InstancedObject::setModelMatrices(const std::vector<glm::mat4>& modelMatrices)
{
    instanceCount = (int)modelMatrices.size();
    glBindBuffer(GL_ARRAY_BUFFER, VBO2);
    glBufferData(GL_ARRAY_BUFFER, instanceCount * sizeof(glm::mat4), modelMatrices.data(), GL_DYNAMIC_DRAW);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
}

void InstancedObject::setMaterial(Material material)
{
    this->material = material;
}

void InstancedObject::draw()
{
    shaderProgram->setShaderProgram();
    material.send(shaderProgram);

    // one draw call for all instances
    model->drawInstanced(instanceCount);
    shaderProgram->stop();
}

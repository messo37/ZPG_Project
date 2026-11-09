#include <rendering/DrawableObject.h>

#include <glm/glm.hpp>

DrawableObject::DrawableObject(Model* model, ShaderProgram* shaderProgram, std::shared_ptr<Transformation> transformation, Texture* texture)
{
    this->model = model;
    this->shaderProgram = shaderProgram;
    this->transformation = transformation;
    this->texture = texture;
}

ShaderProgram* DrawableObject::getShaderProgram()
{
    return shaderProgram;
}

void DrawableObject::setShaderProgram(ShaderProgram* shaderProgram)
{
    this->shaderProgram = shaderProgram;
}

void DrawableObject::draw()
{
    shaderProgram->use();
    glm::mat4 modelMatrix = transformation->getMatrix();
    glm::mat3 normalMatrix = glm::transpose(glm::inverse(glm::mat3(modelMatrix)));
    shaderProgram->setMatrix("modelMatrix", modelMatrix);
    shaderProgram->setMatrix3("normalMatrix", normalMatrix);
    if (texture != nullptr)
    {
        texture->bind();
        shaderProgram->setInt("textureUnitID", texture->getUnit());
    }
    model->draw();
    shaderProgram->stop();
}

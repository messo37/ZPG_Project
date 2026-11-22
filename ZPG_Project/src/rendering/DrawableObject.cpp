#include <glad/gl.h>
#include <rendering/DrawableObject.h>

#include <glm/glm.hpp>

DrawableObject::DrawableObject(Model* model, ShaderProgram* shaderProgram, std::shared_ptr<Transformation> transformation, Texture* texture)
{
    this->model = model;
    this->shaderProgram = shaderProgram;
    this->transformation = transformation;
    this->texture = texture;
    this->id = 0;
}

ShaderProgram* DrawableObject::getShaderProgram()
{
    return shaderProgram;
}

void DrawableObject::setShaderProgram(ShaderProgram* shaderProgram)
{
    this->shaderProgram = shaderProgram;
}

int DrawableObject::getID()
{
    return id;
}

glm::mat4 DrawableObject::getMatrix()
{
    return transformation->getMatrix();
}

DrawableObject* DrawableObject::createCopy(std::shared_ptr<Transformation> transformation)
{
    return new DrawableObject(model, shaderProgram, transformation, texture);
}

void DrawableObject::setID(int id)
{
    this->id = id;
}

void DrawableObject::draw()
{
    shaderProgram->setShaderProgram();
    glm::mat4 modelMatrix = transformation->getMatrix();
    glm::mat3 normalMatrix = glm::transpose(glm::inverse(glm::mat3(modelMatrix)));
    shaderProgram->send("modelMatrix", modelMatrix);
    shaderProgram->send("normalMatrix", normalMatrix);
    if (texture != nullptr)
    {
        texture->bind();
        shaderProgram->send("textureUnitID", texture->getUnit());
    }
    model->draw();
    shaderProgram->stop();
}

void DrawableObject::drawOutline(ShaderProgram* outlineShader)
{
    outlineShader->setShaderProgram();
    outlineShader->send("modelMatrix", transformation->getMatrix());

    glStencilMask(0x00);
    glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    glDepthFunc(GL_LEQUAL);
    model->draw();
    glDepthFunc(GL_LESS);
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    glStencilMask(0xFF);

    outlineShader->stop();
}

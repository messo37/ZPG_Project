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
    DrawableObject* copy = new DrawableObject(model, shaderProgram, transformation, texture);
    copy->setMaterial(material);
    return copy;
}

void DrawableObject::setID(int id)
{
    this->id = id;
}

void DrawableObject::setMaterial(Material material)
{
    this->material = material;
}

void DrawableObject::draw()
{
    shaderProgram->setShaderProgram();
    glm::mat4 modelMatrix = transformation->getMatrix();
    // Normal matrix N = (M^-1)^T, normals stay perpendicular after scaling
    glm::mat3 normalMatrix = glm::transpose(glm::inverse(glm::mat3(modelMatrix)));
    shaderProgram->send("modelMatrix", modelMatrix);
    shaderProgram->send("normalMatrix", normalMatrix);
    material.send(shaderProgram);
    if (texture != nullptr)
    {
        texture->bind();
        shaderProgram->send("textureUnitID", texture->getUnit());
    }
    model->draw();
    shaderProgram->stop();
}

// Highlight of the selected object: model drawn again as lines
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

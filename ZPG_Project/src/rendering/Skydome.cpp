#include <glad/gl.h>
#include <rendering/Skydome.h>

Skydome::Skydome(Model* model, ShaderProgram* shaderProgram, Texture* texture)
{
    this->model = model;
    this->shaderProgram = shaderProgram;
    this->texture = texture;
}

ShaderProgram* Skydome::getShaderProgram()
{
    return shaderProgram;
}

// Same as the skybox: drawn first, without writing to the depth buffer
void Skydome::draw()
{
    glDepthMask(GL_FALSE);
    shaderProgram->setShaderProgram();
    texture->bind();
    shaderProgram->send("textureUnitID", texture->getUnit());
    model->draw();
    shaderProgram->stop();
    glDepthMask(GL_TRUE);
}

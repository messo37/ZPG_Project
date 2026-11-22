#include <glad/gl.h>
#include <rendering/Skybox.h>

Skybox::Skybox(Model* model, ShaderProgram* shaderProgram, CubeMap* cubeMap)
{
    this->model = model;
    this->shaderProgram = shaderProgram;
    this->cubeMap = cubeMap;
}

ShaderProgram* Skybox::getShaderProgram()
{
    return shaderProgram;
}

void Skybox::draw()
{
    glDepthMask(GL_FALSE);
    shaderProgram->setShaderProgram();
    cubeMap->bind();
    shaderProgram->send("skybox", cubeMap->getUnit());
    model->draw();
    shaderProgram->stop();
    glDepthMask(GL_TRUE);
}

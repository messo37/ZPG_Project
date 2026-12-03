#include <glad/gl.h>
#include <rendering/Skybox.h>
#include <stdio.h>

Skybox::Skybox(Model* model, ShaderProgram* shaderProgram, CubeMap* cubeMap)
{
    this->model = model;
    this->shaderProgram = shaderProgram;
    this->cubeMap = cubeMap;
    followCamera = 1;
}

ShaderProgram* Skybox::getShaderProgram()
{
    return shaderProgram;
}

// 1 = skybox moves with the camera (only rotation of the view matrix),
// 0 = skybox stays in the world (whole view matrix), it is only a small cube
void Skybox::toggleFollowCamera()
{
    followCamera = 1 - followCamera;
    printf("Skybox: %s\n", followCamera == 1 ? "moves with the camera" : "stopped (stays in the world)");
}

void Skybox::draw()
{
    glDepthMask(GL_FALSE);
    shaderProgram->setShaderProgram();
    cubeMap->bind();
    shaderProgram->send("skybox", cubeMap->getUnit());
    shaderProgram->send("followCamera", followCamera);
    model->draw();
    shaderProgram->stop();
    glDepthMask(GL_TRUE);
}

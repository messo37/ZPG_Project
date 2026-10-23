#include "DrawableObject.h"

DrawableObject::DrawableObject(Model* model, ShaderProgram* shaderProgram, std::shared_ptr<Transformation> transformation)
{
    this->model = model;
    this->shaderProgram = shaderProgram;
    this->transformation = transformation;
}

ShaderProgram* DrawableObject::getShaderProgram()
{
    return shaderProgram;
}

void DrawableObject::draw()
{
    shaderProgram->use();
    shaderProgram->setMatrix("modelMatrix", transformation->getMatrix());
    model->draw();
    shaderProgram->stop();
}
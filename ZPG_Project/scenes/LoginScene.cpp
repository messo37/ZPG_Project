#include "LoginScene.h"
#include "../transformations/TransformationComposite.h"
#include "../transformations/DynamicRotate.h"
#include "../transformations/Scale.h"

LoginScene::LoginScene(Model* login, ShaderProgram* shaderProgram)
{
    std::shared_ptr<TransformationComposite> transformation = std::make_shared<TransformationComposite>();
    transformation->add(std::make_shared<DynamicRotate>(45.0f, 0.0f, 1.0f, 0.0f));
    transformation->add(std::make_shared<Scale>(0.9f));
    addObject(new DrawableObject(login, shaderProgram, transformation));
}
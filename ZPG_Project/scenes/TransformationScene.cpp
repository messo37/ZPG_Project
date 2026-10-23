#include "TransformationScene.h"
#include "../transformations/TransformationComposite.h"
#include "../transformations/Translate.h"
#include "../transformations/Rotate.h"
#include "../transformations/DynamicRotate.h"
#include "../transformations/Scale.h"

TransformationScene::TransformationScene(Model* square, ShaderProgram* shaderProgram) 
{
    std::shared_ptr<TransformationComposite> transformation1 = std::make_shared<TransformationComposite>();
    transformation1->add(std::make_shared<Translate>(-0.5f, 0.5f, 0.0f));
    transformation1->add(std::make_shared<Scale>(0.3f));

    std::shared_ptr<TransformationComposite> transformation2 = std::make_shared<TransformationComposite>();
    transformation2->add(std::make_shared<Translate>(0.5f, 0.5f, 0.0f));
    transformation2->add(std::make_shared<Rotate>(45.0f, 0.0f, 0.0f, 1.0f));
    transformation2->add(std::make_shared<Scale>(0.3f));

    std::shared_ptr<TransformationComposite> transformation3 = std::make_shared<TransformationComposite>();
    transformation3->add(std::make_shared<Translate>(0.0f, -0.4f, 0.0f));
    transformation3->add(std::make_shared<DynamicRotate>(90.0f, 0.0f, 0.0f, 1.0f));
    transformation3->add(std::make_shared<Scale>(0.3f));

    addObject(new DrawableObject(square, shaderProgram, transformation1));
    addObject(new DrawableObject(square, shaderProgram, transformation2));
    addObject(new DrawableObject(square, shaderProgram, transformation3));
}
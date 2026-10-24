#include "SolarSystemScene.h"
#include "../transformations/TransformationComposite.h"
#include "../transformations/Translate.h"
#include "../transformations/DynamicRotate.h"
#include "../transformations/Scale.h"

SolarSystemScene::SolarSystemScene(Model* sun, Model* earth, Model* moon, ShaderProgram* sunShader, ShaderProgram* earthShader, ShaderProgram* moonShader)
{
    std::shared_ptr<TransformationComposite> sunTransformation = std::make_shared<TransformationComposite>();
    sunTransformation->add(std::make_shared<DynamicRotate>(50.0f, 0.0f, 1.0f, 0.0f));
    sunTransformation->add(std::make_shared<Scale>(0.25f));
    addObject(new DrawableObject(sun, sunShader, sunTransformation));

    std::shared_ptr<TransformationComposite> earthOrbit = std::make_shared<TransformationComposite>();
    earthOrbit->add(std::make_shared<DynamicRotate>(20.0f, 0.0f, 0.0f, 1.0f));
    earthOrbit->add(std::make_shared<Translate>(0.65f, 0.0f, 0.0f));

    std::shared_ptr<TransformationComposite> earthTransformation = std::make_shared<TransformationComposite>();
    earthTransformation->add(earthOrbit);
    earthTransformation->add(std::make_shared<DynamicRotate>(60.0f, 0.0f, 1.0f, 0.0f));
    earthTransformation->add(std::make_shared<Scale>(0.09f));
    addObject(new DrawableObject(earth, earthShader, earthTransformation));

    std::shared_ptr<TransformationComposite> moonTransformation = std::make_shared<TransformationComposite>();
    moonTransformation->add(earthOrbit);
    moonTransformation->add(std::make_shared<DynamicRotate>(120.0f, 0.0f, 0.0f, 1.0f));
    moonTransformation->add(std::make_shared<Translate>(0.17f, 0.0f, 0.0f));
    moonTransformation->add(std::make_shared<DynamicRotate>(120.0f, 0.0f, 1.0f, 0.0f));
    moonTransformation->add(std::make_shared<Scale>(0.035f));
    addObject(new DrawableObject(moon, moonShader, moonTransformation));
}
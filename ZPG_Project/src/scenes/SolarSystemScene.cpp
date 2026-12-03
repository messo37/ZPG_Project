#include <scenes/SolarSystemScene.h>
#include <transformations/TransformationComposite.h>
#include <transformations/Translate.h>
#include <transformations/DynamicRotate.h>
#include <transformations/Scale.h>
#include <transformations/Rotate.h>

SolarSystemScene::SolarSystemScene(Model* sun, Model* earth, Model* moon, Model* spaceship, ShaderProgram* sunShader, ShaderProgram* earthShader, ShaderProgram* moonShader)
{
    // Composite: Earth = orbit around the Sun * own rotation * scale,
    // Moon = Earth orbit * orbit around the Earth * own rotation * scale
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
    moonTransformation->add(std::make_shared<DynamicRotate>(40.0f, 0.0f, 0.0f, 1.0f));
    moonTransformation->add(std::make_shared<Translate>(0.17f, 0.0f, 0.0f));
    moonTransformation->add(std::make_shared<DynamicRotate>(120.0f, 0.0f, 1.0f, 0.0f));
    moonTransformation->add(std::make_shared<Scale>(0.035f));
    addObject(new DrawableObject(moon, moonShader, moonTransformation));

    std::shared_ptr<TransformationComposite> spaceshipTransformation = std::make_shared<TransformationComposite>();
    spaceshipTransformation->add(earthOrbit);
    spaceshipTransformation->add(std::make_shared<DynamicRotate>(-80.0f, 0.0f, 0.0f, 1.0f));
    spaceshipTransformation->add(std::make_shared<Translate>(0.0f, 0.25f, 0.0f));
    spaceshipTransformation->add(std::make_shared<Rotate>(90.0f, 0.0f, 1.0f, 0.0f));
    spaceshipTransformation->add(std::make_shared<Scale>(0.02f));
    addObject(new DrawableObject(spaceship, earthShader, spaceshipTransformation));
}
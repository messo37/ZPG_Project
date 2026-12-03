#include <scenes/TexturedScene.h>
#include <transformations/TransformationComposite.h>
#include <transformations/Translate.h>
#include <transformations/Scale.h>
#include <transformations/DynamicRotate.h>

TexturedScene::TexturedScene(Model* plain, Model* shrek, Model* fiona, Model* toilet, ShaderProgram* textureShader,
    Texture* woodTexture, Texture* shrekTexture, Texture* fionaTexture, Texture* toiletTexture, Skybox* skybox)
{
    camera->setPosition(glm::vec3(0.0f, 1.5f, 6.0f), 100.0f, 270.0f);
    setSkybox(skybox);

    std::shared_ptr<TransformationComposite> floorTransformation = std::make_shared<TransformationComposite>();
    floorTransformation->add(std::make_shared<Scale>(4.0f, 1.0f, 3.0f));
    // Materials: ra, rd, rs, h (wooden floor is matte, the toilet is glossy ceramics)
    DrawableObject* floor = new DrawableObject(plain, textureShader, floorTransformation, woodTexture);
    floor->setMaterial(Material(glm::vec3(1.0f), glm::vec3(1.0f), glm::vec3(0.3f), 16.0f));
    addObject(floor);

    std::shared_ptr<TransformationComposite> shrekTransformation = std::make_shared<TransformationComposite>();
    shrekTransformation->add(std::make_shared<Translate>(-2.2f, 0.0f, 0.5f));
    addObject(new DrawableObject(shrek, textureShader, shrekTransformation, shrekTexture));

    std::shared_ptr<TransformationComposite> toiletTransformation = std::make_shared<TransformationComposite>();
    toiletTransformation->add(std::make_shared<Translate>(0.0f, 0.0f, -1.0f));
    toiletTransformation->add(std::make_shared<Scale>(0.8f));
    DrawableObject* toiletObject = new DrawableObject(toilet, textureShader, toiletTransformation, toiletTexture);
    toiletObject->setMaterial(Material(glm::vec3(1.0f), glm::vec3(1.0f), glm::vec3(1.0f), 128.0f));
    addObject(toiletObject);

    std::shared_ptr<TransformationComposite> fionaTransformation = std::make_shared<TransformationComposite>();
    fionaTransformation->add(std::make_shared<Translate>(2.2f, 0.0f, 0.5f));
    fionaTransformation->add(std::make_shared<DynamicRotate>(30.0f, 0.0f, 1.0f, 0.0f));
    addObject(new DrawableObject(fiona, textureShader, fionaTransformation, fionaTexture));

    Light lamp(POINT_LIGHT, glm::vec4(1.0f, 1.0f, 1.0f, 1.0f), glm::vec4(0.3f, 0.3f, 0.3f, 1.0f));
    lamp.position = glm::vec4(0.0f, 6.0f, 6.0f, 1.0f);
    lamp.setAttenuation(1.0f, 0.02f, 0.002f);

    Light sun(DIRECTIONAL_LIGHT, glm::vec4(0.3f, 0.3f, 0.25f, 1.0f), glm::vec4(0.09f, 0.09f, 0.075f, 1.0f));
    sun.direction = glm::vec3(-0.3f, -1.0f, -0.5f);

    textureShader->setShaderProgram();
    lamp.send(textureShader, 0);
    sun.send(textureShader, 1);
    textureShader->send("numberOfLights", 2);
    textureShader->stop();
}

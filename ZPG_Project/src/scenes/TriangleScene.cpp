#include <scenes/TriangleScene.h>
#include <GLFW/glfw3.h>
#include <stdio.h>

TriangleScene::TriangleScene(Model* triangle, ShaderProgram* shaderProgram) 
{
    translate = std::make_shared<Translate>(0.5f, 0.0f, 0.0f);
    rotate = std::make_shared<Rotate>(90.0f, 0.0f, 0.0f, 1.0f);
    transformation = std::make_shared<TransformationComposite>();

    addObject(new DrawableObject(triangle, shaderProgram, std::make_shared<TransformationComposite>()));
    addObject(new DrawableObject(triangle, shaderProgram, transformation));

    rotateFirst = true;
    setOrder();
}

void TriangleScene::setOrder() 
{
    transformation->clear();

    if (rotateFirst) 
    {
        transformation->add(translate);
        transformation->add(rotate);
        printf("Triangle: rotation, then translation (M = T * R)\n");
    }
    else 
    {
        transformation->add(rotate);
        transformation->add(translate);
        printf("Triangle: translation, then rotation (M = R * T)\n");
    }
}

void TriangleScene::onKey(int key) 
{
    if (key == GLFW_KEY_T) 
    {
        rotateFirst = !rotateFirst;
        setOrder();
    }
    else
    {
        Scene::onKey(key);
    }
}
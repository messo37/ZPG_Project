#include <scenes/Scene.h>

Scene::Scene()
{
    camera = new Camera();
    skybox = nullptr;
}

Scene::~Scene()
{
    for (DrawableObject* object : objects)
    {
        delete object;
    }
    delete camera;
}

void Scene::addObject(DrawableObject* object)
{
    objects.push_back(object);
    camera->attach(object->getShaderProgram());
}

void Scene::setSkybox(Skybox* skybox)
{
    this->skybox = skybox;
    camera->attach(skybox->getShaderProgram());
}

Camera* Scene::getCamera()
{
    return camera;
}

void Scene::draw()
{
    if (skybox != nullptr)
    {
        skybox->draw();
    }

    for (DrawableObject* object : objects)
    {
        object->draw();
    }
}
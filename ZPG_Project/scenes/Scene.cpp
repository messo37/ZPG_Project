#include "Scene.h"

Scene::Scene()
{
    camera = new Camera();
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

Camera* Scene::getCamera()
{
    return camera;
}

void Scene::draw()
{
    for (DrawableObject* object : objects)
    {
        object->draw();
    }
}
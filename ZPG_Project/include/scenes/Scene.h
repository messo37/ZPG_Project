#pragma once

#include <rendering/DrawableObject.h>
#include <rendering/Skybox.h>
#include <camera/Camera.h>
#include <vector>

class Scene
{
protected:
    std::vector<DrawableObject*> objects;
    Camera* camera;
    Skybox* skybox;

public:
    Scene();
    virtual ~Scene();

    void addObject(DrawableObject* object);
    void setSkybox(Skybox* skybox);
    Camera* getCamera();

    virtual void draw();
    virtual void onKey(int key) {}
};
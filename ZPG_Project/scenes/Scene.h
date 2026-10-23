#pragma once

#include "../rendering/DrawableObject.h"
#include "../camera/Camera.h"
#include <vector>

class Scene
{
protected:
    std::vector<DrawableObject*> objects;
    Camera* camera;

public:
    Scene();
    virtual ~Scene();

    void addObject(DrawableObject* object);
    Camera* getCamera();

    virtual void draw();
    virtual void onKey(int key) {}
};
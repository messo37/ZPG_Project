#pragma once

#include <rendering/DrawableObject.h>
#include <rendering/Skybox.h>
#include <rendering/Skydome.h>
#include <camera/Camera.h>
#include <transformations/LineMovement.h>
#include <memory>
#include <glm/vec3.hpp>
#include <vector>

class Scene
{
protected:
    std::vector<DrawableObject*> objects;
    Camera* camera;
    Skybox* skybox;
    Skydome* skydome;
    ShaderProgram* outlineShader;
    DrawableObject* selectedObject;

    int mode;
    int pointCount;
    glm::vec3 pointA;
    std::vector<DrawableObject*> movingObjects;
    std::vector<std::shared_ptr<LineMovement>> movements;

    void insertCopy(glm::vec3 position);
    void insertMovingCopy(glm::vec3 start, glm::vec3 end);
    bool isMoving(DrawableObject* object);

public:
    Scene();
    virtual ~Scene();

    void addObject(DrawableObject* object);
    void removeObject(DrawableObject* object);
    DrawableObject* findObject(int id);
    void setSkybox(Skybox* skybox);
    void setSkydome(Skydome* skydome);
    void setOutlineShader(ShaderProgram* outlineShader);
    Camera* getCamera();

    virtual void draw();
    virtual void onKey(int key);
    virtual void onClick(int id, glm::vec3 worldPosition);
};

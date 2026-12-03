#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include <scenes/Scene.h>
#include <transformations/TransformationComposite.h>
#include <transformations/Translate.h>
#include <transformations/LineMovement.h>
#include <transformations/MatrixTransformation.h>
#include <stdio.h>

Scene::Scene()
{
    camera = new Camera();
    skybox = nullptr;
    skydome = nullptr;
    outlineShader = nullptr;
    selectedObject = nullptr;
    mode = 0;
    pointCount = 0;
    pointA = glm::vec3(0.0f);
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
    // Stencil buffer has 8 bits -> IDs 1..255, 0 = background
    for (int id = 1; id < 256; id++)
    {
        if (findObject(id) == nullptr)
        {
            object->setID(id);
            break;
        }
    }
    if (object->getID() == 0)
    {
        printf("Warning: no free ID, object cannot be selected\n");
    }

    // Shader of the object observes the camera (Observer)
    objects.push_back(object);
    camera->attach(object->getShaderProgram());
}

void Scene::removeObject(DrawableObject* object)
{
    for (int i = 0; i < (int)objects.size(); i++)
    {
        if (objects[i] == object)
        {
            objects.erase(objects.begin() + i);
            break;
        }
    }

    for (int i = 0; i < (int)movingObjects.size(); i++)
    {
        if (movingObjects[i] == object)
        {
            movingObjects.erase(movingObjects.begin() + i);
            movements.erase(movements.begin() + i);
            break;
        }
    }

    if (selectedObject == object)
    {
        selectedObject = nullptr;
    }
    delete object;
}

DrawableObject* Scene::findObject(int id)
{
    if (id == 0)
    {
        return nullptr;
    }

    for (DrawableObject* object : objects)
    {
        if (object->getID() == id)
        {
            return object;
        }
    }
    return nullptr;
}

void Scene::setSkybox(Skybox* skybox)
{
    this->skybox = skybox;
    camera->attach(skybox->getShaderProgram());
}

void Scene::setSkydome(Skydome* skydome)
{
    this->skydome = skydome;
    camera->attach(skydome->getShaderProgram());
}

void Scene::setOutlineShader(ShaderProgram* outlineShader)
{
    this->outlineShader = outlineShader;
    camera->attach(outlineShader);
}

Camera* Scene::getCamera()
{
    return camera;
}

void Scene::draw()
{
    for (std::shared_ptr<LineMovement> movement : movements)
    {
        movement->update();
    }

    // Skybox / skydome first, they do not write to the depth buffer
    if (skybox != nullptr)
    {
        glStencilFunc(GL_ALWAYS, 0, 0xFF);
        skybox->draw();
    }
    if (skydome != nullptr)
    {
        glStencilFunc(GL_ALWAYS, 0, 0xFF);
        skydome->draw();
    }

    // Picking: ID of the object is written to the stencil buffer
    for (DrawableObject* object : objects)
    {
        glStencilFunc(GL_ALWAYS, object->getID(), 0xFF);
        object->draw();
    }

    // Selected object is highlighted
    if (selectedObject != nullptr && outlineShader != nullptr)
    {
        selectedObject->drawOutline(outlineShader);
    }
}

// I = mode: 0 select, 1 insert copy, 2 moving copy; O = stop skybox; DELETE = delete selected object
void Scene::onKey(int key)
{
    if (key == GLFW_KEY_I)
    {
        const char* modeNames[3] = { "select (click on moving object = delete)", "insert copy of selected object", "moving copy (click point A and point B)" };
        mode = (mode + 1) % 3;
        pointCount = 0;
        printf("Mode: %s\n", modeNames[mode]);
    }
    else if (key == GLFW_KEY_O && skybox != nullptr)
    {
        skybox->toggleFollowCamera();
    }
    else if (key == GLFW_KEY_DELETE && selectedObject != nullptr)
    {
        printf("Deleted object with ID %d\n", selectedObject->getID());
        removeObject(selectedObject);
    }
}

// id = stencil index of the clicked object, worldPosition = clicked point (unProject)
void Scene::onClick(int id, glm::vec3 worldPosition)
{
    if (mode == 0)
    {
        DrawableObject* object = findObject(id);
        if (object != nullptr && isMoving(object))
        {
            printf("Moving object with ID %d deleted\n", id);
            removeObject(object);
            return;
        }

        selectedObject = object;
        if (selectedObject != nullptr)
        {
            printf("Selected object with ID %d\n", id);
        }
        return;
    }

    if (id == 0)
    {
        printf("Nothing clicked\n");
        return;
    }
    if (selectedObject == nullptr)
    {
        printf("Select an object first (press I to switch to select mode)\n");
        return;
    }

    if (mode == 1)
    {
        insertCopy(worldPosition);
    }
    else if (mode == 2)
    {
        if (pointCount == 0)
        {
            pointA = worldPosition;
            pointCount = 1;
            printf("Point A [%f, %f, %f]\n", pointA.x, pointA.y, pointA.z);
        }
        else
        {
            printf("Point B [%f, %f, %f]\n", worldPosition.x, worldPosition.y, worldPosition.z);
            insertMovingCopy(pointA, worldPosition);
            pointCount = 0;
        }
    }
}

void Scene::insertCopy(glm::vec3 position)
{
    // Rotation and scale of the selected object, translation removed (4th column)
    glm::mat4 matrix = selectedObject->getMatrix();
    matrix[3] = glm::vec4(0.0f, 0.0f, 0.0f, 1.0f);

    std::shared_ptr<TransformationComposite> transformation = std::make_shared<TransformationComposite>();
    transformation->add(std::make_shared<Translate>(position.x, position.y, position.z));
    transformation->add(std::make_shared<MatrixTransformation>(matrix));

    DrawableObject* object = selectedObject->createCopy(transformation);
    addObject(object);
    printf("Copy of object %d inserted with ID %d at [%f, %f, %f]\n", selectedObject->getID(), object->getID(), position.x, position.y, position.z);
}

void Scene::insertMovingCopy(glm::vec3 start, glm::vec3 end)
{
    // Copy moves along the line from start to end (LineMovement)
    glm::mat4 matrix = selectedObject->getMatrix();
    matrix[3] = glm::vec4(0.0f, 0.0f, 0.0f, 1.0f);

    std::shared_ptr<LineMovement> movement = std::make_shared<LineMovement>(start, end, 0.01f);

    std::shared_ptr<TransformationComposite> transformation = std::make_shared<TransformationComposite>();
    transformation->add(movement);
    transformation->add(std::make_shared<MatrixTransformation>(matrix));

    DrawableObject* object = selectedObject->createCopy(transformation);
    addObject(object);
    movingObjects.push_back(object);
    movements.push_back(movement);
    printf("Moving copy of object %d inserted with ID %d\n", selectedObject->getID(), object->getID());
}

bool Scene::isMoving(DrawableObject* object)
{
    for (DrawableObject* moving : movingObjects)
    {
        if (moving == object)
        {
            return true;
        }
    }
    return false;
}

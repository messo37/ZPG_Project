#define _CRT_SECURE_NO_WARNINGS

#include <scenes/ClassroomScene.h>
#include <transformations/TransformationComposite.h>
#include <transformations/Translate.h>
#include <transformations/Rotate.h>
#include <transformations/Scale.h>

#include <GLFW/glfw3.h>
#include <stdio.h>
#include <time.h>

ClassroomScene::ClassroomScene(ShaderProgram* shader, ShaderProgram* clockShader, Model* clock,
    Model* shrek, Model* fiona, Texture* shrekTexture, Texture* fionaTexture, Skybox* skybox)
{
    this->shader = shader;
    this->clockShader = clockShader;
    flashlightOn = 0;

    camera->setPosition(glm::vec3(3.2f, 1.7f, 7.0f), 98.0f, 220.0f);
    setSkybox(skybox);

    // Ceiling lights built into the ceiling = 4 point lights
    for (int i = 0; i < 4; i++)
    {
        Light ceilingLight(POINT_LIGHT, glm::vec4(0.4f, 0.4f, 0.4f, 1.0f), glm::vec4(0.1f, 0.1f, 0.1f, 1.0f));
        ceilingLight.position = glm::vec4(i < 2 ? -1.2f : 1.2f, 2.5f, i % 2 == 0 ? 2.0f : 5.2f, 1.0f);
        ceilingLight.setAttenuation(1.0f, 0.09f, 0.032f);
        lights.push_back(ceilingLight);
    }

    Light sun(DIRECTIONAL_LIGHT, glm::vec4(0.25f, 0.25f, 0.2f, 1.0f), glm::vec4(0.075f, 0.075f, 0.06f, 1.0f));
    sun.direction = glm::vec3(-0.5f, -0.8f, -0.3f);
    lights.push_back(sun);

    // Flashlight is the last light
    Light flashlight(SPOT_LIGHT, glm::vec4(0.8f, 0.85f, 1.0f, 1.0f), glm::vec4(0.24f, 0.255f, 0.3f, 1.0f));
    flashlight.setAttenuation(1.0f, 0.09f, 0.032f);
    flashlight.setCone(10.0f, 18.0f);
    lights.push_back(flashlight);

    Model* classroom = loadModel("resources/models/eb408/eb408.obj");
    Model* door = loadModel("resources/models/eb408/door.obj");
    Model* doorFrame = loadModel("resources/models/eb408/doorframe.obj");
    Model* whiteboard = loadModel("resources/models/eb408/whiteboard.obj");
    Model* bookcase = loadModel("resources/models/furniture/bookcaseOpen.obj");
    Model* books = loadModel("resources/models/furniture/books.obj");
    Model* plant = loadModel("resources/models/furniture/pottedPlant.obj");
    Model* trashcan = loadModel("resources/models/furniture/trashcan.obj");
    table = loadModel("resources/models/eb408/table.obj");
    chair = loadModel("resources/models/eb408/chair.obj");
    screen = loadModel("resources/models/furniture/computerScreen.obj");
    keyboard = loadModel("resources/models/furniture/computerKeyboard.obj");
    mouse = loadModel("resources/models/furniture/computerMouse.obj");

    Texture* classroomTexture = loadTexture("resources/models/eb408/eb408.png", 5);
    Texture* doorTexture = loadTexture("resources/models/eb408/door.png", 6);
    Texture* whiteboardTexture = loadTexture("resources/models/eb408/whiteboard_zpg.png", 7);
    furnitureTexture = loadTexture("resources/models/furniture/furniture_palette.png", 8);
    tableTexture = loadTexture("resources/models/eb408/table.png", 9);
    chairTexture = loadTexture("resources/models/eb408/chair.png", 10);

    addObject(new DrawableObject(classroom, shader, std::make_shared<Scale>(1.0f), classroomTexture));

    std::shared_ptr<Translate> doorPlace = std::make_shared<Translate>(-2.45f, 0.0f, 7.8f);
    addObject(new DrawableObject(door, shader, doorPlace, doorTexture));
    addObject(new DrawableObject(doorFrame, shader, doorPlace, doorTexture));

    addObject(new DrawableObject(whiteboard, shader, std::make_shared<Translate>(-3.75f, 0.0f, 2.5f), whiteboardTexture));

    std::shared_ptr<TransformationComposite> clockTransformation = std::make_shared<TransformationComposite>();
    clockTransformation->add(std::make_shared<Translate>(-3.75f, 2.75f, 2.5f));
    clockTransformation->add(std::make_shared<Rotate>(90.0f, 0.0f, 1.0f, 0.0f));
    clockTransformation->add(std::make_shared<Scale>(0.3f, 0.3f, -0.3f));
    addObject(new DrawableObject(clock, clockShader, clockTransformation));

    for (int row = 0; row < 3; row++)
    {
        for (int column = 0; column < 3; column++)
        {
            addDesk(-1.4f + row * 1.7f, 1.2f + column * 1.8f, 90.0f);
        }
    }
    addDesk(-2.6f, 1.1f, -90.0f);

    std::shared_ptr<TransformationComposite> room = std::make_shared<TransformationComposite>();
    room->add(std::make_shared<Scale>(2.0f));
    addFurniture(plant, room, 1.72f, 0.0f, 3.65f, 0.0f);
    addFurniture(trashcan, room, -0.5f, 0.0f, 3.65f, 0.0f);
    addFurniture(bookcase, room, 1.2f, 0.0f, 3.75f, 180.0f);
    addFurniture(books, room, 1.3f, 0.13f, 3.72f, 180.0f);
    addFurniture(books, room, 1.45f, 0.37f, 3.72f, 180.0f);
    addFurniture(books, room, 1.25f, 0.61f, 3.72f, 180.0f);

    std::shared_ptr<TransformationComposite> shrekTransformation = std::make_shared<TransformationComposite>();
    shrekTransformation->add(std::make_shared<Translate>(-3.0f, 0.0f, 4.2f));
    shrekTransformation->add(std::make_shared<Rotate>(60.0f, 0.0f, 1.0f, 0.0f));
    shrekTransformation->add(std::make_shared<Scale>(0.9f));
    addObject(new DrawableObject(shrek, shader, shrekTransformation, shrekTexture));

    std::shared_ptr<TransformationComposite> fionaTransformation = std::make_shared<TransformationComposite>();
    fionaTransformation->add(std::make_shared<Translate>(-3.0f, 0.0f, 6.8f));
    fionaTransformation->add(std::make_shared<Rotate>(120.0f, 0.0f, 1.0f, 0.0f));
    fionaTransformation->add(std::make_shared<Scale>(0.9f));
    addObject(new DrawableObject(fiona, shader, fionaTransformation, fionaTexture));
}

ClassroomScene::~ClassroomScene()
{
    for (Model* model : models)
    {
        delete model;
    }
    for (Texture* texture : textures)
    {
        delete texture;
    }
}

Model* ClassroomScene::loadModel(const char* fileName)
{
    Model* model = new Model();
    model->loadObj(fileName);
    models.push_back(model);
    return model;
}

Texture* ClassroomScene::loadTexture(const char* fileName, int unit)
{
    Texture* texture = new Texture(fileName, unit);
    textures.push_back(texture);
    return texture;
}

void ClassroomScene::addItem(Model* model, Texture* texture, std::shared_ptr<Transformation> place, float x, float y, float z, float angle)
{
    std::shared_ptr<TransformationComposite> transformation = std::make_shared<TransformationComposite>();
    transformation->add(place);
    transformation->add(std::make_shared<Translate>(x, y, z));
    transformation->add(std::make_shared<Rotate>(angle, 0.0f, 1.0f, 0.0f));
    addObject(new DrawableObject(model, shader, transformation, texture));
}

void ClassroomScene::addFurniture(Model* model, std::shared_ptr<Transformation> place, float x, float y, float z, float angle)
{
    addItem(model, furnitureTexture, place, x, y, z, angle);
}

void ClassroomScene::addDesk(float x, float z, float angle)
{
    std::shared_ptr<TransformationComposite> place = std::make_shared<TransformationComposite>();
    place->add(std::make_shared<Translate>(x, 0.0f, z));
    place->add(std::make_shared<Rotate>(angle, 0.0f, 1.0f, 0.0f));

    addItem(table, tableTexture, place, 0.0f, 0.0f, 0.0f, 0.0f);
    addStudent(place, 0.0f);
    addItem(chair, chairTexture, place, -0.45f, 0.0f, 0.6f, 180.0f);
    addItem(chair, chairTexture, place, 0.45f, 0.0f, 0.6f, 180.0f);
}

void ClassroomScene::addStudent(std::shared_ptr<Transformation> place, float x)
{
    std::shared_ptr<TransformationComposite> small = std::make_shared<TransformationComposite>();
    small->add(place);
    small->add(std::make_shared<Translate>(x, 0.67f, 0.0f));
    small->add(std::make_shared<Scale>(2.0f));

    addFurniture(screen, small, -0.1965f, 0.0f, -0.076f, 180.0f);
    addFurniture(keyboard, small, -0.141f, 0.0f, 0.068f, 180.0f);
    addFurniture(mouse, small, 0.2f, 0.0f, -0.02f, 0.0f);
}

void ClassroomScene::draw()
{
    time_t now = time(NULL);
    tm* localTime = localtime(&now);

    clockShader->setShaderProgram();
    clockShader->send("hours", (float)(localTime->tm_hour % 12));
    clockShader->send("minutes", (float)localTime->tm_min);
    clockShader->send("seconds", (float)localTime->tm_sec);
    clockShader->stop();

    Light& flashlight = lights[lights.size() - 1];
    flashlight.position = glm::vec4(camera->getEye(), 1.0f);
    flashlight.direction = camera->getTarget();

    int numberOfLights = (int)lights.size();
    if (flashlightOn == 0)
    {
        numberOfLights--;
    }

    shader->setShaderProgram();
    for (int i = 0; i < numberOfLights; i++)
    {
        lights[i].send(shader, i);
    }
    shader->send("numberOfLights", numberOfLights);
    shader->send("ambientStrength", flashlightOn == 1 ? 0.03f : 0.25f);
    shader->stop();

    Scene::draw();
}

void ClassroomScene::onKey(int key)
{
    if (key == GLFW_KEY_F)
    {
        flashlightOn = 1 - flashlightOn;

        // Flashlight on = night (ceiling lights dimmed, sun -> moon)
        if (flashlightOn == 1)
        {
            for (int i = 0; i < 4; i++)
            {
                lights[i].diffuse = glm::vec4(0.04f, 0.04f, 0.06f, 1.0f);
                lights[i].specular = glm::vec4(0.01f, 0.01f, 0.015f, 1.0f);
            }
            lights[4].diffuse = glm::vec4(0.03f, 0.03f, 0.08f, 1.0f);
            lights[4].specular = glm::vec4(0.01f, 0.01f, 0.024f, 1.0f);
        }
        else
        {
            for (int i = 0; i < 4; i++)
            {
                lights[i].diffuse = glm::vec4(0.4f, 0.4f, 0.4f, 1.0f);
                lights[i].specular = glm::vec4(0.1f, 0.1f, 0.1f, 1.0f);
            }
            lights[4].diffuse = glm::vec4(0.25f, 0.25f, 0.2f, 1.0f);
            lights[4].specular = glm::vec4(0.075f, 0.075f, 0.06f, 1.0f);
        }

        printf("Classroom: flashlight %s\n", flashlightOn == 1 ? "on (night)" : "off (day)");
    }
    else
    {
        Scene::onKey(key);
    }
}

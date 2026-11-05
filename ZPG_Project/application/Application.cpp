#include <glad/gl.h>
#include <GLFW/glfw3.h>

#include "Application.h"
#include "../scenes/TransformationScene.h"
#include "../scenes/TriangleScene.h"
#include "../scenes/ForestScene.h"
#include "../scenes/LoginScene.h"
#include "../scenes/SolarSystemScene.h"
#include "../scenes/LightingSpheresScene.h"
#include "../scenes/ClockScene.h"

#include "../models/square.h"
#include "../models/triangle.h"
#include "../models/plain.h"
#include "../models/tree.h"
#include "../models/bushes.h"
#include "../models/login.h"
#include "../models/sphere.h"
#include "../models/sun.h"
#include "../models/earth.h"
#include "../models/moon.h"
#include "../models/spaceship.h"
#include "../models/clock.h"

#include <stdlib.h>
#include <stdio.h>

static void error_callback(int error, const char* description)
{
    fputs(description, stderr);
}

void Application::key_callback(GLFWwindow* window, int key, int scancode, int action, int mods)
{
    if (action != GLFW_PRESS)
    {
        return;
    }

    Application* app = (Application*)glfwGetWindowUserPointer(window);
    app->onKey(key);
}

void Application::window_size_callback(GLFWwindow* window, int width, int height)
{
    Application* app = (Application*)glfwGetWindowUserPointer(window);
    app->onResize(width, height);
}

Application::Application()
{
    window = nullptr;
    width = 0;
    height = 0;
    cameraController = nullptr;
    colorShader = nullptr;
    normalShader = nullptr;
    treeShader = nullptr;
    bushShader = nullptr;
    constantShader = nullptr;
    lambertShader = nullptr;
    phongShader = nullptr;
    blinnShader = nullptr;
    sunShader = nullptr;
    earthShader = nullptr;
    moonShader = nullptr;
    clockShader = nullptr;
    squareModel = nullptr;
    triangleModel = nullptr;
    plainModel = nullptr;
    treeModel = nullptr;
    bushesModel = nullptr;
    loginModel = nullptr;
    sphereModel = nullptr;
    sunModel = nullptr;
    earthModel = nullptr;
    moonModel = nullptr;
    spaceshipModel = nullptr;
    wallClockModel = nullptr;
    currentScene = 0;
}

Application::~Application()
{
    for (Scene* scene : scenes)
    {
        delete scene;
    }

    delete squareModel;
    delete triangleModel;
    delete plainModel;
    delete treeModel;
    delete bushesModel;
    delete loginModel;
    delete sphereModel;
    delete sunModel;
    delete earthModel;
    delete moonModel;
    delete spaceshipModel;
    delete wallClockModel;
    delete colorShader;
    delete normalShader;
    delete treeShader;
    delete bushShader;
    delete constantShader;
    delete lambertShader;
    delete phongShader;
    delete blinnShader;
    delete sunShader;
    delete earthShader;
    delete moonShader;
    delete clockShader;
    delete cameraController;

    if (window != nullptr)
    {
        glfwDestroyWindow(window);
    }
    glfwTerminate();
}

void Application::initialize()
{
    glfwSetErrorCallback(error_callback);

    if (!glfwInit())
    {
        exit(EXIT_FAILURE);
    }

    window = glfwCreateWindow(1600, 1600, "ZPG - DRA0190", NULL, NULL);
    if (!window)
    {
        glfwTerminate();
        exit(EXIT_FAILURE);
    }

    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);

    // Initialize GLAD and load OpenGL function pointers
    if (!gladLoadGL((GLADloadfunc)glfwGetProcAddress))
    {
        fprintf(stderr, "Failed to initialize GLAD\n");
        exit(EXIT_FAILURE);
    }

    glfwSetWindowUserPointer(window, this);
    glfwSetKeyCallback(window, key_callback);
    glfwSetFramebufferSizeCallback(window, window_size_callback);

    glfwGetFramebufferSize(window, &width, &height);
    glViewport(0, 0, width, height);

    glEnable(GL_DEPTH_TEST); //Do depth comparisons and update the depth buffer.

    cameraController = new CameraController(window);
}

void Application::createShaders()
{
    colorShader = new ShaderProgram("shaders/basic/basic.vert", "shaders/basic/basic.frag");
    normalShader = new ShaderProgram("shaders/basic/basic.vert", "shaders/basic/normal.frag");

    treeShader = new ShaderProgram("shaders/forest/tree.vert", "shaders/forest/forest.frag");
    bushShader = new ShaderProgram("shaders/forest/bush.vert", "shaders/forest/forest.frag");

    constantShader = new ShaderProgram("shaders/lighting_spheres/lighting.vert", "shaders/lighting_spheres/constant.frag");
    lambertShader = new ShaderProgram("shaders/lighting_spheres/lighting.vert", "shaders/lighting_spheres/lambert.frag");
    phongShader = new ShaderProgram("shaders/lighting_spheres/lighting.vert", "shaders/lighting_spheres/phong.frag");
    blinnShader = new ShaderProgram("shaders/lighting_spheres/lighting.vert", "shaders/lighting_spheres/blinn.frag");

    sunShader = new ShaderProgram("shaders/solar_system/solar.vert", "shaders/solar_system/constant.frag");
    earthShader = new ShaderProgram("shaders/solar_system/solar.vert", "shaders/solar_system/phong.frag");
    moonShader = new ShaderProgram("shaders/solar_system/solar.vert", "shaders/solar_system/blinn.frag");

    clockShader = new ShaderProgram("shaders/clock/clock.vert", "shaders/clock/clock.frag");
}

void Application::createModels()
{
    squareModel = new Model();
    squareModel->create(square, sizeof(square), 6, -1, 3);

    triangleModel = new Model();
    triangleModel->create(triangle, sizeof(triangle), 6, -1, 3);

    plainModel = new Model();
    plainModel->create(plain, sizeof(plain), 6, 3, -1);

    treeModel = new Model();
    treeModel->create(tree, sizeof(tree), 6, 3, -1);

    bushesModel = new Model();
    bushesModel->create(bushes, sizeof(bushes), 6, 3, -1);

    loginModel = new Model();
    loginModel->create(login, sizeof(login), 6, 3, -1);

    sphereModel = new Model();
    sphereModel->create(sphere, sizeof(sphere), 6, 3, -1);

    sunModel = new Model();
    sunModel->create(sun, sizeof(sun), 9, 6, 3);

    earthModel = new Model();
    earthModel->create(earth, sizeof(earth), 9, 6, 3);

    moonModel = new Model();
    moonModel->create(moon, sizeof(moon), 9, 6, 3);

    spaceshipModel = new Model();
    spaceshipModel->create(spaceship, sizeof(spaceship), 9, 6, 3);

    wallClockModel = new Model();
    wallClockModel->create(clockModel, sizeof(clockModel), 9, 3, 6);
}

void Application::createScenes()
{
    scenes.push_back(new TransformationScene(squareModel, colorShader));
    scenes.push_back(new TriangleScene(triangleModel, colorShader));
    scenes.push_back(new ForestScene(treeModel, bushesModel, plainModel, wallClockModel, normalShader, treeShader, bushShader, clockShader));
    scenes.push_back(new LoginScene(loginModel, normalShader));
    scenes.push_back(new SolarSystemScene(sunModel, earthModel, moonModel, spaceshipModel, sunShader, earthShader, moonShader));
    scenes.push_back(new LightingSpheresScene(sphereModel, constantShader, lambertShader, phongShader, blinnShader));
    scenes.push_back(new ClockScene(wallClockModel, clockShader));

    printf("Keys: 1 = transformations, 2 = triangle, 3 = forest, 4 = login, 5 = solar system, 6 = lighting spheres, 7 = clock, ESC = exit\n");
    printf("Keys: T = swap order (triangle), L = change shader (lighting spheres)\n");
    printf("Camera: W/S/A/D = move, arrows or right mouse button = look around\n");

    setScene(0);
}

void Application::onKey(int key)
{
    if (key == GLFW_KEY_ESCAPE)
    {
        glfwSetWindowShouldClose(window, GL_TRUE);
    }
    else if (key >= GLFW_KEY_1 && key < GLFW_KEY_1 + (int)scenes.size())
    {
        setScene(key - GLFW_KEY_1);
    }
    else
    {
        scenes[currentScene]->onKey(key);
    }
}

void Application::setScene(int index)
{
    currentScene = index;
    if (height > 0)
    {
        scenes[currentScene]->getCamera()->setAspect((float)width / (float)height);
    }
}

void Application::onResize(int width, int height)
{
    this->width = width;
    this->height = height;
    glViewport(0, 0, width, height);

    if (height > 0)
    {
        scenes[currentScene]->getCamera()->setAspect((float)width / (float)height);
    }
}

void Application::run()
{
    float lastTime = (float)glfwGetTime();

    while (!glfwWindowShouldClose(window))
    {
        float currentTime = (float)glfwGetTime();
        float deltaTime = currentTime - lastTime;
        lastTime = currentTime;

        cameraController->update(scenes[currentScene]->getCamera(), deltaTime);

        // Clear color and depth buffer
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        scenes[currentScene]->draw();

        glfwSwapBuffers(window);
        glfwPollEvents();
    }
}
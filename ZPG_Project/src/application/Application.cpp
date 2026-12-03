#include <glad/gl.h>
#include <GLFW/glfw3.h>

#include <application/Application.h>
#include <scenes/TransformationScene.h>
#include <scenes/TriangleScene.h>
#include <scenes/ForestScene.h>
#include <scenes/LoginScene.h>
#include <scenes/SolarSystemScene.h>
#include <scenes/LightingSpheresScene.h>
#include <scenes/ClockScene.h>
#include <scenes/TexturedScene.h>
#include <scenes/ClassroomScene.h>
#include <scenes/BezierScene.h>

#include <resources/models/square.h>
#include <resources/models/triangle.h>
#include <resources/models/plain.h>
#include <resources/models/tree.h>
#include <resources/models/bushes.h>
#include <resources/models/login.h>
#include <resources/models/sphere.h>
#include <resources/models/sun.h>
#include <resources/models/earth.h>
#include <resources/models/moon.h>
#include <resources/models/spaceship.h>
#include <resources/models/clock.h>
#include <resources/models/plain_uv.h>

#include <glm/gtc/matrix_transform.hpp>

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

void Application::mouse_button_callback(GLFWwindow* window, int button, int action, int mods)
{
    if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_PRESS)
    {
        double xpos, ypos;
        glfwGetCursorPos(window, &xpos, &ypos);

        Application* app = (Application*)glfwGetWindowUserPointer(window);
        app->onClick(xpos, ypos);
    }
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
    groundShader = nullptr;
    fireflyShader = nullptr;
    constantShader = nullptr;
    lambertShader = nullptr;
    phongShader = nullptr;
    blinnShader = nullptr;
    sunShader = nullptr;
    earthShader = nullptr;
    moonShader = nullptr;
    clockShader = nullptr;
    textureShader = nullptr;
    skyboxShader = nullptr;
    skydomeShader = nullptr;
    classroomShader = nullptr;
    outlineShader = nullptr;
    lampShader = nullptr;
    bezierGroundShader = nullptr;
    bezierTreeShader = nullptr;
    bezierBushShader = nullptr;
    pointShader = nullptr;
    trailShader = nullptr;
    shipShader = nullptr;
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
    plainUvModel = nullptr;
    shrekModel = nullptr;
    fionaModel = nullptr;
    toiletModel = nullptr;
    skyboxModel = nullptr;
    skydomeModel = nullptr;
    lampModel = nullptr;
    treeInstancedModel = nullptr;
    bushInstancedModel = nullptr;
    trailModel = nullptr;
    polygonModel = nullptr;
    woodTexture = nullptr;
    shrekTexture = nullptr;
    fionaTexture = nullptr;
    toiletTexture = nullptr;
    lampTexture = nullptr;
    skyCubeMap = nullptr;
    skybox = nullptr;
    skydome = nullptr;
    skydomeTexture = nullptr;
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
    delete plainUvModel;
    delete shrekModel;
    delete fionaModel;
    delete toiletModel;
    delete skyboxModel;
    delete skydomeModel;
    delete lampModel;
    delete treeInstancedModel;
    delete bushInstancedModel;
    delete trailModel;
    delete polygonModel;
    delete woodTexture;
    delete shrekTexture;
    delete fionaTexture;
    delete toiletTexture;
    delete lampTexture;
    delete skyCubeMap;
    delete skybox;
    delete skydome;
    delete skydomeTexture;
    delete colorShader;
    delete normalShader;
    delete treeShader;
    delete bushShader;
    delete groundShader;
    delete fireflyShader;
    delete constantShader;
    delete lambertShader;
    delete phongShader;
    delete blinnShader;
    delete sunShader;
    delete earthShader;
    delete moonShader;
    delete clockShader;
    delete textureShader;
    delete skyboxShader;
    delete skydomeShader;
    delete classroomShader;
    delete outlineShader;
    delete lampShader;
    delete bezierGroundShader;
    delete bezierTreeShader;
    delete bezierBushShader;
    delete pointShader;
    delete trailShader;
    delete shipShader;
    delete cameraController;

    if (window != nullptr)
    {
        glfwDestroyWindow(window);
    }
    glfwTerminate();
}

void Application::initialization()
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
    glfwSetMouseButtonCallback(window, mouse_button_callback);
    glfwSetFramebufferSizeCallback(window, window_size_callback);

    glfwGetFramebufferSize(window, &width, &height);
    glViewport(0, 0, width, height);

    glEnable(GL_DEPTH_TEST); //Do depth comparisons and update the depth buffer.
    glEnable(GL_TEXTURE_CUBE_MAP_SEAMLESS);
    glEnable(GL_STENCIL_TEST);
    glStencilOp(GL_KEEP, GL_KEEP, GL_REPLACE);

    int textureUnits;
    glGetIntegerv(GL_MAX_TEXTURE_IMAGE_UNITS, &textureUnits);
    printf("Texture units: %d\n", textureUnits);

    cameraController = new CameraController(window);
}

void Application::createShaders()
{
    colorShader = new ShaderProgram("resources/shaders/basic/basic.vert", "resources/shaders/basic/basic.frag");
    normalShader = new ShaderProgram("resources/shaders/basic/basic.vert", "resources/shaders/basic/normal.frag");

    treeShader = new ShaderProgram("resources/shaders/forest/tree.vert", "resources/shaders/forest/forest.frag");
    bushShader = new ShaderProgram("resources/shaders/forest/bush.vert", "resources/shaders/forest/forest.frag");
    groundShader = new ShaderProgram("resources/shaders/forest/ground.vert", "resources/shaders/forest/forest.frag");
    fireflyShader = new ShaderProgram("resources/shaders/lighting_spheres/lighting.vert", "resources/shaders/forest/firefly.frag");

    constantShader = new ShaderProgram("resources/shaders/lighting_spheres/lighting.vert", "resources/shaders/lighting_spheres/constant.frag");
    lambertShader = new ShaderProgram("resources/shaders/lighting_spheres/lighting.vert", "resources/shaders/lighting_spheres/lambert.frag");
    phongShader = new ShaderProgram("resources/shaders/lighting_spheres/lighting.vert", "resources/shaders/lighting_spheres/phong.frag");
    blinnShader = new ShaderProgram("resources/shaders/lighting_spheres/lighting.vert", "resources/shaders/lighting_spheres/blinn.frag");

    sunShader = new ShaderProgram("resources/shaders/solar_system/solar.vert", "resources/shaders/solar_system/constant.frag");
    earthShader = new ShaderProgram("resources/shaders/solar_system/solar.vert", "resources/shaders/solar_system/phong.frag");
    moonShader = new ShaderProgram("resources/shaders/solar_system/solar.vert", "resources/shaders/solar_system/blinn.frag");

    clockShader = new ShaderProgram("resources/shaders/clock/clock.vert", "resources/shaders/clock/clock.frag");

    textureShader = new ShaderProgram("resources/shaders/textured/textured.vert", "resources/shaders/textured/textured.frag");
    skyboxShader = new ShaderProgram("resources/shaders/skybox/skybox.vert", "resources/shaders/skybox/skybox.frag");
    skydomeShader = new ShaderProgram("resources/shaders/skydome/skydome.vert", "resources/shaders/skydome/skydome.frag");
    classroomShader = new ShaderProgram("resources/shaders/textured/textured.vert", "resources/shaders/textured/textured.frag");
    outlineShader = new ShaderProgram("resources/shaders/outline/outline.vert", "resources/shaders/outline/outline.frag");
    lampShader = new ShaderProgram("resources/shaders/textured/textured.vert", "resources/shaders/textured/textured.frag");

    bezierGroundShader = new ShaderProgram("resources/shaders/forest/ground.vert", "resources/shaders/forest/forest.frag");
    bezierTreeShader = new ShaderProgram("resources/shaders/bezier/tree_instanced.vert", "resources/shaders/forest/forest.frag");
    bezierBushShader = new ShaderProgram("resources/shaders/bezier/bush_instanced.vert", "resources/shaders/forest/forest.frag");
    pointShader = new ShaderProgram("resources/shaders/bezier/point.vert", "resources/shaders/bezier/trail.frag");
    trailShader = new ShaderProgram("resources/shaders/bezier/trail_instanced.vert", "resources/shaders/bezier/trail.frag");
    shipShader = new ShaderProgram("resources/shaders/solar_system/solar.vert", "resources/shaders/forest/forest.frag");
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

    plainUvModel = new Model();
    plainUvModel->create(plainUv, sizeof(plainUv), 8, 3, -1, 6);

    shrekModel = new Model();
    shrekModel->loadObj("resources/models/shrek/shrek.obj");

    fionaModel = new Model();
    fionaModel->loadObj("resources/models/shrek/fiona.obj");

    toiletModel = new Model();
    toiletModel->loadObj("resources/models/shrek/toiled.obj");

    skyboxModel = new Model();
    skyboxModel->loadObj("resources/models/skybox.obj");

    skydomeModel = new Model();
    skydomeModel->loadObj("resources/models/skydome.obj");

    // Separate models for instancing (instance VBO is bound to the VAO)
    treeInstancedModel = new Model();
    treeInstancedModel->create(tree, sizeof(tree), 6, 3, -1);

    bushInstancedModel = new Model();
    bushInstancedModel->create(bushes, sizeof(bushes), 6, 3, -1);

    trailModel = new Model();
    trailModel->create(sphere, sizeof(sphere), 6, 3, -1);

    polygonModel = new Model();
    polygonModel->create(sphere, sizeof(sphere), 6, 3, -1);

    lampModel = new Model();
    lampModel->loadObj("resources/models/furniture/lampRoundFloor.obj");
}

void Application::createTextures()
{
    woodTexture = new Texture("resources/textures/wooden_fence.jpg", 0);
    shrekTexture = new Texture("resources/models/shrek/shrek.png", 1);
    fionaTexture = new Texture("resources/models/shrek/fiona.png", 2);
    toiletTexture = new Texture("resources/models/shrek/toiled.jpg", 3);
    lampTexture = new Texture("resources/models/furniture/lamp_palette.png", 11);

    skyCubeMap = new CubeMap("resources/textures/skybox", 4);
    skybox = new Skybox(skyboxModel, skyboxShader, skyCubeMap);

    // Skydome: hemisphere with one sky texture (scene 0)
    skydomeTexture = new Texture("resources/textures/skydome.jpg", 12);
    skydome = new Skydome(skydomeModel, skydomeShader, skydomeTexture);
}

void Application::createScenes()
{
    scenes.push_back(new TransformationScene(squareModel, colorShader));
    scenes.push_back(new TriangleScene(triangleModel, colorShader));
    scenes.push_back(new ForestScene(treeModel, bushesModel, plainModel, wallClockModel, sphereModel, moonModel, lampModel,
        groundShader, treeShader, bushShader, clockShader, fireflyShader, sunShader, lampShader, lampTexture));
    scenes.push_back(new LoginScene(loginModel, normalShader));
    scenes.push_back(new SolarSystemScene(sunModel, earthModel, moonModel, spaceshipModel, sunShader, earthShader, moonShader));
    scenes.push_back(new LightingSpheresScene(sphereModel, constantShader, lambertShader, phongShader, blinnShader));
    scenes.push_back(new ClockScene(wallClockModel, clockShader));
    scenes.push_back(new TexturedScene(plainUvModel, shrekModel, fionaModel, toiletModel, textureShader,
        woodTexture, shrekTexture, fionaTexture, toiletTexture, skybox));
    scenes.push_back(new ClassroomScene(classroomShader, clockShader, wallClockModel,
        shrekModel, fionaModel, shrekTexture, fionaTexture, skybox));

    BezierScene* bezierScene = new BezierScene(plainModel, treeInstancedModel, bushInstancedModel, sphereModel, trailModel, polygonModel, spaceshipModel,
        bezierGroundShader, bezierTreeShader, bezierBushShader, pointShader, trailShader, shipShader);
    bezierScene->setSkydome(skydome);
    scenes.push_back(bezierScene);

    for (Scene* scene : scenes)
    {
        scene->setOutlineShader(outlineShader);
    }

    printf("Keys: 1 = transformations, 2 = triangle, 3 = forest, 4 = login, 5 = solar system, 6 = lighting spheres, 7 = clock, 8 = textures, 9 = classroom EB408, 0 = Bezier curves + instancing, ESC = exit\n");
    printf("Keys: T = swap order (triangle), L = change shader (lighting spheres), F = flashlight (forest), G = flashlight cone type, +/- = flashlight angle, B = Phong/Blinn (forest)\n");
    printf("Tests (lighting spheres): N = normals, K = deform spheres, H = shininess 1/32, X = specular check, P = wide FOV, M = matrix with w = 5, U = attenuation\n");
    printf("Camera: W/S/A/D = move, arrows or right mouse button = look around\n");
    printf("Mouse (all scenes): left click = select, DELETE = delete selected, I = mode (select / insert copy / moving copy A-B), O = stop/start skybox (scenes 8, 9)\n");
    printf("Bezier (scene 0): click a control point, then click on the ground = move it, E/Q = up/down, C = continuity C0/G1/C1\n");
    printf("Game (forest): find the fireflies with the flashlight and catch them by clicking (select mode)\n");

    setScene(0);
}

void Application::onKey(int key)
{
    if (key == GLFW_KEY_ESCAPE)
    {
        glfwSetWindowShouldClose(window, GL_TRUE);
    }
    else if (key == GLFW_KEY_0 && (int)scenes.size() >= 10)
    {
        setScene(9);
    }
    else if (key >= GLFW_KEY_1 && key < GLFW_KEY_1 + (int)scenes.size() && key <= GLFW_KEY_9)
    {
        setScene(key - GLFW_KEY_1);
    }
    else
    {
        scenes[currentScene]->onKey(key);
    }
}

void Application::onClick(double xpos, double ypos)
{
    Camera* camera = scenes[currentScene]->getCamera();

    // Window coordinates -> framebuffer pixels
    int windowWidth, windowHeight;
    glfwGetWindowSize(window, &windowWidth, &windowHeight);
    GLint x = (GLint)(xpos * camera->getResolution().x / windowWidth);
    GLint y = (GLint)(ypos * camera->getResolution().y / windowHeight);
    int newy = (int)camera->getResolution().y - y;

    GLbyte color[4];
    GLfloat depth;
    GLuint index;

    glReadPixels(x, newy, 1, 1, GL_RGBA, GL_UNSIGNED_BYTE, color);
    glReadPixels(x, newy, 1, 1, GL_DEPTH_COMPONENT, GL_FLOAT, &depth);
    glReadPixels(x, newy, 1, 1, GL_STENCIL_INDEX, GL_UNSIGNED_INT, &index);

    printf("Clicked on pixel %d, %d, color %02hhx%02hhx%02hhx%02hhx, depth %f, stencil index %u\n",
        x, y, color[0], color[1], color[2], color[3], depth, index);

    // Screen space -> world space
    glm::vec3 screenX = glm::vec3(x, newy, depth);
    glm::mat4 view = camera->getCamera();
    glm::mat4 projection = camera->getProjection();
    glm::vec4 viewPort = glm::vec4(0, 0, camera->getResolution().x, camera->getResolution().y);
    glm::vec3 pos = glm::unProject(screenX, view, projection, viewPort);

    printf("unProject [%f, %f, %f]\n", pos.x, pos.y, pos.z);

    scenes[currentScene]->onClick(index, pos);
}

void Application::setScene(int index)
{
    currentScene = index;
    if (height > 0)
    {
        scenes[currentScene]->getCamera()->setResolution(width, height);
    }
}

void Application::onResize(int width, int height)
{
    this->width = width;
    this->height = height;
    glViewport(0, 0, width, height);

    if (height > 0)
    {
        scenes[currentScene]->getCamera()->setResolution(width, height);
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

        // Clear color, depth and stencil buffer
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);

        scenes[currentScene]->draw();

        glfwSwapBuffers(window);
        glfwPollEvents();
    }
}
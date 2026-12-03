#pragma once

#include <rendering/Model.h>
#include <rendering/ShaderProgram.h>
#include <rendering/Texture.h>
#include <rendering/CubeMap.h>
#include <rendering/Skybox.h>
#include <scenes/Scene.h>
#include <camera/CameraController.h>
#include <vector>

struct GLFWwindow;

class Application
{
private:
    GLFWwindow* window;
    int width;
    int height;
    CameraController* cameraController;

    ShaderProgram* colorShader;
    ShaderProgram* normalShader;
    ShaderProgram* treeShader;
    ShaderProgram* bushShader;
    ShaderProgram* groundShader;
    ShaderProgram* fireflyShader;

    ShaderProgram* constantShader;
    ShaderProgram* lambertShader;
    ShaderProgram* phongShader;
    ShaderProgram* blinnShader;

    ShaderProgram* sunShader;
    ShaderProgram* earthShader;
    ShaderProgram* moonShader;

    ShaderProgram* clockShader;

    ShaderProgram* textureShader;
    ShaderProgram* skyboxShader;
    ShaderProgram* skydomeShader;
    ShaderProgram* classroomShader;
    ShaderProgram* outlineShader;
    ShaderProgram* lampShader;
    ShaderProgram* bezierGroundShader;
    ShaderProgram* bezierTreeShader;
    ShaderProgram* bezierBushShader;
    ShaderProgram* pointShader;
    ShaderProgram* trailShader;
    ShaderProgram* shipShader;

    Model* squareModel;
    Model* triangleModel;
    Model* plainModel;
    Model* treeModel;
    Model* bushesModel;
    Model* loginModel;
    Model* sphereModel;
    Model* sunModel;
    Model* earthModel;
    Model* moonModel;
    Model* spaceshipModel;
    Model* wallClockModel;
    Model* plainUvModel;
    Model* shrekModel;
    Model* fionaModel;
    Model* toiletModel;
    Model* skyboxModel;
    Model* skydomeModel;
    Model* lampModel;
    Model* treeInstancedModel;
    Model* bushInstancedModel;
    Model* trailModel;
    Model* polygonModel;

    Texture* woodTexture;
    Texture* shrekTexture;
    Texture* fionaTexture;
    Texture* toiletTexture;
    Texture* lampTexture;
    CubeMap* skyCubeMap;
    Skybox* skybox;
    Skydome* skydome;
    Texture* skydomeTexture;

    std::vector<Scene*> scenes;
    int currentScene;

    static void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods);
    static void window_size_callback(GLFWwindow* window, int width, int height);
    static void mouse_button_callback(GLFWwindow* window, int button, int action, int mods);
    void onKey(int key);
    void onClick(double xpos, double ypos);
    void onResize(int width, int height);
    void setScene(int index);

public:
    Application();
    ~Application();

    void initialization();
    void createShaders();
    void createModels();
    void createTextures();
    void createScenes();
    void run();
};
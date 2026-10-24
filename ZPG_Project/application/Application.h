#pragma once

#include "../rendering/Model.h"
#include "../rendering/ShaderProgram.h"
#include "../scenes/Scene.h"
#include "../camera/CameraController.h"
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

    ShaderProgram* constantShader;
    ShaderProgram* lambertShader;
    ShaderProgram* phongShader;
    ShaderProgram* blinnShader;

    ShaderProgram* sunShader;
    ShaderProgram* earthShader;
    ShaderProgram* moonShader;

    ShaderProgram* clockShader;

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

    std::vector<Scene*> scenes;
    int currentScene;

    static void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods);
    static void window_size_callback(GLFWwindow* window, int width, int height);
    void onKey(int key);
    void onResize(int width, int height);
    void setScene(int index);

public:
    Application();
    ~Application();

    void initialize();
    void createShaders();
    void createModels();
    void createScenes();
    void run();
};
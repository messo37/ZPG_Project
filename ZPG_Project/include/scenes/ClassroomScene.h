#pragma once

#include <scenes/Scene.h>
#include <rendering/Light.h>
#include <transformations/Transformation.h>
#include <memory>
#include <vector>

class ClassroomScene : public Scene
{
private:
    ShaderProgram* shader;
    ShaderProgram* clockShader;
    int flashlightOn;
    std::vector<Light> lights;

    std::vector<Model*> models;
    std::vector<Texture*> textures;

    Model* table;
    Model* chair;
    Model* screen;
    Model* keyboard;
    Model* mouse;
    Texture* furnitureTexture;
    Texture* tableTexture;
    Texture* chairTexture;

    Model* loadModel(const char* fileName);
    Texture* loadTexture(const char* fileName, int unit);
    void addItem(Model* model, Texture* texture, std::shared_ptr<Transformation> place, float x, float y, float z, float angle);
    void addFurniture(Model* model, std::shared_ptr<Transformation> place, float x, float y, float z, float angle);
    void addDesk(float x, float z, float angle);
    void addStudent(std::shared_ptr<Transformation> place, float x);

public:
    ClassroomScene(ShaderProgram* shader, ShaderProgram* clockShader, Model* clock,
        Model* shrek, Model* fiona, Texture* shrekTexture, Texture* fionaTexture, Skybox* skybox);
    ~ClassroomScene();

    void draw() override;
    void onKey(int key) override;
};

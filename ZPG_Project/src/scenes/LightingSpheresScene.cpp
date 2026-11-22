#include <scenes/LightingSpheresScene.h>
#include <transformations/TransformationComposite.h>
#include <transformations/Translate.h>
#include <transformations/Scale.h>

#include <GLFW/glfw3.h>
#include <glm/gtc/matrix_transform.hpp>
#include <stdio.h>

LightingSpheresScene::LightingSpheresScene(Model* sphere, ShaderProgram* constantShader, ShaderProgram* lambertShader, ShaderProgram* phongShader, ShaderProgram* blinnShader)
{
    shaders[0] = constantShader;
    shaders[1] = lambertShader;
    shaders[2] = phongShader;
    shaders[3] = blinnShader;

    shaderNames[0] = "Constant";
    shaderNames[1] = "Lambert";
    shaderNames[2] = "Phong";
    shaderNames[3] = "Blinn";

    for (int i = 0; i < 4; i++)
    {
        camera->attach(shaders[i]);
    }

    setView(false);

    normalMode = 0;
    specularCheck = 1;
    shininess = 32.0f;
    attenuationMode = 0;

    glm::mat4 deformationMatrix = glm::rotate(glm::mat4(1.0f), glm::radians(45.0f), glm::vec3(0.0f, 0.0f, 1.0f));
    deformationMatrix = glm::scale(deformationMatrix, glm::vec3(1.0f, 0.4f, 1.0f));
    deformation = std::make_shared<SwitchTransformation>(deformationMatrix);

    glm::mat4 homogeneousMatrix = glm::mat4(
        1.0f, 0.0f, 0.0f, 0.0f,
        0.0f, 1.0f, 0.0f, 0.0f,
        0.0f, 0.0f, 1.0f, 0.0f,
        0.0f, 0.0f, 0.0f, 5.0f
    );
    homogeneousTest = std::make_shared<SwitchTransformation>(homogeneousMatrix);

    glm::vec3 positions[4] =
    {
        glm::vec3(-1.5f, 0.0f, 0.0f),
        glm::vec3(1.5f, 0.0f, 0.0f),
        glm::vec3(0.0f, -1.5f, 0.0f),
        glm::vec3(0.0f, 1.5f, 0.0f)
    };

    for (int i = 0; i < 4; i++)
    {
        std::shared_ptr<TransformationComposite> transformation = std::make_shared<TransformationComposite>();
        transformation->add(homogeneousTest);
        transformation->add(std::make_shared<Translate>(positions[i].x, positions[i].y, positions[i].z));
        transformation->add(deformation);
        transformation->add(std::make_shared<Scale>(0.5f));
        addObject(new DrawableObject(sphere, constantShader, transformation));
    }

    currentShader = 0;
}

void LightingSpheresScene::setShader(int index)
{
    currentShader = index;
    for (DrawableObject* object : objects)
    {
        object->setShaderProgram(shaders[currentShader]);
    }
    printf("Lighting spheres: %s shader\n", shaderNames[currentShader]);
}

void LightingSpheresScene::setView(bool distorted)
{
    this->distorted = distorted;
    if (distorted)
    {
        camera->setPosition(glm::vec3(0.0f, 0.0f, 0.6f), 90.0f, 270.0f);
        camera->setFov(150.0f);
        printf("Test 4: distorted view (FOV 150, camera near the light)\n");
    }
    else
    {
        camera->setPosition(glm::vec3(0.0f, 0.0f, 5.0f), 90.0f, 270.0f);
        camera->setFov(60.0f);
        printf("Test 4: normal view (FOV 60)\n");
    }
}

void LightingSpheresScene::updateUniforms()
{
    for (int i = 0; i < 4; i++)
    {
        shaders[i]->setShaderProgram();
        shaders[i]->send("normalMode", normalMode);
        shaders[i]->send("specularCheck", specularCheck);
        shaders[i]->send("shininess", shininess);
        shaders[i]->stop();
    }
}

void LightingSpheresScene::setAttenuation(int mode)
{
    float c[5] = { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f };
    float l[5] = { 0.1f, 0.09f, 0.3f, 0.3f, 3.0f };
    float q[5] = { 0.01f, 0.032f, 0.3f, 3.0f, 0.3f };

    attenuationMode = mode;
    for (int i = 0; i < 4; i++)
    {
        shaders[i]->setShaderProgram();
        shaders[i]->send("constantAttenuation", c[mode]);
        shaders[i]->send("linearAttenuation", l[mode]);
        shaders[i]->send("quadraticAttenuation", q[mode]);
        shaders[i]->stop();
    }
    printf("Attenuation: 1 / (%.2f + %.2f * d + %.3f * d^2)\n", c[mode], l[mode], q[mode]);
}

void LightingSpheresScene::onKey(int key)
{
    if (key == GLFW_KEY_L)
    {
        setShader((currentShader + 1) % 4);
    }
    else if (key == GLFW_KEY_N)
    {
        const char* modeNames[3] = { "normal matrix", "model matrix", "no transformation" };
        normalMode = (normalMode + 1) % 3;
        updateUniforms();
        printf("Test 1: normals with %s\n", modeNames[normalMode]);
    }
    else if (key == GLFW_KEY_K)
    {
        deformation->toggle();
        printf("Test 1: rotation + non-uniform scale %s\n", deformation->isEnabled() ? "on" : "off");
    }
    else if (key == GLFW_KEY_H)
    {
        if (shininess == 32.0f)
        {
            shininess = 1.0f;
            camera->setPosition(glm::vec3(4.5f, 0.0f, 0.0f), 90.0f, 180.0f);
            printf("Test 2: shininess 1, sphere between the light and the camera\n");
        }
        else
        {
            shininess = 32.0f;
            setView(false);
            printf("Test 2: shininess 32, normal view\n");
        }
        updateUniforms();
    }
    else if (key == GLFW_KEY_X)
    {
        specularCheck = 1 - specularCheck;
        updateUniforms();
        printf("Test 2: specular check (dot(l, n) < 0) %s\n", specularCheck == 1 ? "on" : "off");
    }
    else if (key == GLFW_KEY_P)
    {
        setView(!distorted);
    }
    else if (key == GLFW_KEY_U)
    {
        setAttenuation((attenuationMode + 1) % 5);
    }
    else if (key == GLFW_KEY_M)
    {
        homogeneousTest->toggle();
        printf("Test 5: matrix with w = 5 %s\n", homogeneousTest->isEnabled() ? "on" : "off");
    }
    else
    {
        Scene::onKey(key);
    }
}

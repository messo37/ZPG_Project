#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include <scenes/BezierScene.h>
#include <transformations/TransformationComposite.h>
#include <transformations/Scale.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <stdio.h>
#include <stdlib.h>

// Number of instances (one draw call for each model)
static const int TREE_COUNT = 1000;
static const int GRASS_COUNT = 10000;

static float randomFloat(float min, float max)
{
    return min + (max - min) * ((float)rand() / RAND_MAX);
}

// Model matrices of the instances: random position, rotation and scale
static std::vector<glm::mat4> randomModelMatrices(int count, float area, float minScale, float maxScale)
{
    std::vector<glm::mat4> matrices;
    for (int i = 0; i < count; i++)
    {
        glm::mat4 M = glm::translate(glm::mat4(1.0f), glm::vec3(randomFloat(-area, area), 0.0f, randomFloat(-area, area)));
        M = glm::rotate(M, glm::radians(randomFloat(0.0f, 360.0f)), glm::vec3(0.0f, 1.0f, 0.0f));
        M = glm::scale(M, glm::vec3(randomFloat(minScale, maxScale)));
        matrices.push_back(M);
    }
    return matrices;
}

// Model matrix of a small sphere on the path
static glm::mat4 pointMatrix(glm::vec3 position, float size)
{
    glm::mat4 M = glm::translate(glm::mat4(1.0f), position);
    return glm::scale(M, glm::vec3(size));
}

BezierScene::BezierScene(Model* ground, Model* tree, Model* bush, Model* sphere, Model* pathSphere, Model* polygonSphere, Model* ship,
    ShaderProgram* groundShader, ShaderProgram* treeShader, ShaderProgram* bushShader,
    ShaderProgram* pointShader, ShaderProgram* trailShader, ShaderProgram* shipShader)
{
    selectedPoint = -1;
    continuity = 2;

    camera->setPosition(glm::vec3(0.0f, 16.0f, 60.0f), 102.0f, 270.0f);
    camera->setSpeed(10.0f);

    // Sun = directional light for the ground, trees, grass and ships
    Light sun(DIRECTIONAL_LIGHT, glm::vec4(0.9f, 0.9f, 0.85f, 1.0f), glm::vec4(0.2f, 0.2f, 0.2f, 1.0f));
    sun.direction = glm::vec3(-0.4f, -1.0f, -0.3f);
    for (ShaderProgram* shader : { groundShader, treeShader, bushShader, shipShader })
    {
        camera->attach(shader);
        shader->setShaderProgram();
        sun.send(shader, 0);
        shader->send("numberOfLights", 1);
        shader->send("ambientStrength", 0.35f);
        shader->stop();
    }

    // Materials: ra, rd, rs, h
    Material grassMaterial(glm::vec3(1.0f), glm::vec3(1.0f), glm::vec3(0.2f), 16.0f);
    Material leafMaterial(glm::vec3(1.0f), glm::vec3(1.0f), glm::vec3(0.5f), 16.0f);

    std::shared_ptr<TransformationComposite> groundTransformation = std::make_shared<TransformationComposite>();
    groundTransformation->add(std::make_shared<Scale>(50.0f, 1.0f, 50.0f));
    DrawableObject* groundObject = new DrawableObject(ground, groundShader, groundTransformation);
    groundObject->setMaterial(grassMaterial);
    addObject(groundObject);

    // Instancing: all trees in one draw call, all grass in one draw call
    srand(7);
    InstancedObject* trees = new InstancedObject(tree, treeShader, randomModelMatrices(TREE_COUNT, 48.0f, 0.4f, 0.6f));
    trees->setMaterial(leafMaterial);
    instancedObjects.push_back(trees);

    InstancedObject* grass = new InstancedObject(bush, bushShader, randomModelMatrices(GRASS_COUNT, 48.0f, 1.0f, 2.0f));
    grass->setMaterial(grassMaterial);
    instancedObjects.push_back(grass);
    printf("Instancing: %d trees and %d grass models, 2 draw calls\n", TREE_COUNT, GRASS_COUNT);

    // 1) One cubic Bezier curve given by 4 control points (open, there and back)
    addCurve({ glm::vec3(-14.0f, 2.0f, 28.0f), glm::vec3(-7.0f, 10.0f, 34.0f), glm::vec3(7.0f, 10.0f, 22.0f), glm::vec3(14.0f, 2.0f, 28.0f) },
        false, 0.004f, sphere, ship, pointShader, shipShader);

    // 2) Closed Bezier spline made of 4 cubic segments, joints on a circle
    std::vector<glm::vec3> spline;
    float radius = 18.0f;
    float handle = radius * 0.5523f;
    float heights[4] = { 7.0f, 11.0f, 7.0f, 11.0f };
    for (int k = 0; k < 4; k++)
    {
        float angle = glm::radians(90.0f * k);
        glm::vec3 joint = glm::vec3(radius * cos(angle), heights[k], radius * sin(angle) - 5.0f);
        glm::vec3 tangent = glm::vec3(-sin(angle), 0.0f, cos(angle));
        spline.push_back(joint);                     // P3k (joint)
        spline.push_back(joint + tangent * handle);  // P3k+1
        spline.push_back(glm::vec3(0.0f));           // P3k+2, computed below
    }
    for (int k = 0; k < 4; k++)
    {
        // C1 (lecture 10): P3 - P2 = Q1 - Q0, so P2 = 2 * Q0 - Q1
        int next = (k + 1) % 4;
        spline[3 * k + 2] = 2.0f * spline[3 * next] - spline[3 * next + 1];
    }
    addCurve(spline, true, 0.003f, sphere, ship, pointShader, shipShader);

    pointShader->setShaderProgram();
    pointShader->send("objectColor", glm::vec3(0.2f, 0.5f, 1.0f));
    pointShader->stop();

    // Path of both curves = many small spheres, one draw call (instancing)
    curvePath = new InstancedObject(pathSphere, trailShader, std::vector<glm::mat4>());
    controlPolygon = new InstancedObject(polygonSphere, trailShader, std::vector<glm::mat4>());
    camera->attach(trailShader);
    updatePath();
}

BezierScene::~BezierScene()
{
    for (InstancedObject* object : instancedObjects)
    {
        delete object;
    }
    delete curvePath;
    delete controlPolygon;
}

void BezierScene::addCurve(std::vector<glm::vec3> points, bool closed, float delta, Model* sphere, Model* ship, ShaderProgram* pointShader, ShaderProgram* shipShader)
{
    std::shared_ptr<BezierSpline> curve = std::make_shared<BezierSpline>(points, closed, delta);
    curves.push_back(curve);

    // Control points = small spheres, they can be selected and moved
    for (int i = 0; i < (int)points.size(); i++)
    {
        std::shared_ptr<Translate> translation = std::make_shared<Translate>(points[i].x, points[i].y, points[i].z);
        std::shared_ptr<TransformationComposite> transformation = std::make_shared<TransformationComposite>();
        transformation->add(translation);
        transformation->add(std::make_shared<Scale>(0.4f));

        DrawableObject* object = new DrawableObject(sphere, pointShader, transformation);
        addObject(object);
        pointObjects.push_back(object);
        pointTranslations.push_back(translation);
        pointCurve.push_back((int)curves.size() - 1);
        pointIndex.push_back(i);
    }

    // Spaceship moving along the curve, rotated by the tangent vector
    std::shared_ptr<TransformationComposite> shipTransformation = std::make_shared<TransformationComposite>();
    shipTransformation->add(curve);
    shipTransformation->add(std::make_shared<Scale>(1.5f));
    DrawableObject* shipObject = new DrawableObject(ship, shipShader, shipTransformation);
    shipObject->setMaterial(Material(glm::vec3(1.0f), glm::vec3(1.0f), glm::vec3(1.0f), 64.0f)); // glossy metal
    addObject(shipObject);
}

void BezierScene::updatePointObjects()
{
    for (int k = 0; k < (int)pointObjects.size(); k++)
    {
        glm::vec3 p = curves[pointCurve[k]]->getPoint(pointIndex[k]);
        pointTranslations[k]->setTranslation(p.x, p.y, p.z);
    }
}

void BezierScene::updatePath()
{
    std::vector<glm::mat4> pathMatrices;
    std::vector<glm::mat4> polygonMatrices;

    for (std::shared_ptr<BezierSpline> curve : curves)
    {
        // Points on the curve P(t)
        int samples = 60 * curve->getSegmentCount();
        for (int i = 0; i <= samples; i++)
        {
            float t = (float)curve->getSegmentCount() * i / samples;
            pathMatrices.push_back(pointMatrix(curve->getPosition(t), 0.12f));
        }

        // Control polygon = lines between the control points, P(t) = A + (B - A) * t
        int n = curve->getPointCount();
        int lines = (curve->getSegmentCount() * 3 == n) ? n : n - 1;
        for (int i = 0; i < lines; i++)
        {
            glm::vec3 a = curve->getPoint(i);
            glm::vec3 b = curve->getPoint((i + 1) % n);
            for (int j = 1; j < 10; j++)
            {
                polygonMatrices.push_back(pointMatrix(a + (b - a) * (j / 10.0f), 0.05f));
            }
        }
    }
    curvePath->setModelMatrices(pathMatrices);
    controlPolygon->setModelMatrices(polygonMatrices);
}

// Handle "changedHandle" next to the point "joint" was moved, update the other handle
void BezierScene::keepContinuity(int curve, int joint, int changedHandle)
{
    int n = curves[curve]->getPointCount();
    int other = (changedHandle == (joint + 1) % n) ? (joint - 1 + n) % n : (joint + 1) % n;

    glm::vec3 P = curves[curve]->getPoint(joint);
    glm::vec3 changed = curves[curve]->getPoint(changedHandle);
    glm::vec3 oldOther = curves[curve]->getPoint(other);

    if (continuity == 2)
    {
        // C1: same tangent vector (direction and length), other = 2 * P - changed
        curves[curve]->setPoint(other, 2.0f * P - changed);
    }
    else if (continuity == 1)
    {
        // G1: same direction of the tangent, the other handle keeps its length
        float length = glm::length(oldOther - P);
        curves[curve]->setPoint(other, P + glm::normalize(P - changed) * length);
    }
    // C0: only the joint point is common, the handles are independent
}

void BezierScene::movePoint(int point, glm::vec3 position)
{
    int c = pointCurve[point];
    int i = pointIndex[point];
    std::shared_ptr<BezierSpline> curve = curves[c];
    int n = curve->getPointCount();
    bool closed = curve->getSegmentCount() * 3 == n;

    if (closed && i % 3 == 0)
    {
        // Joint point: both handles move together with it
        glm::vec3 shift = position - curve->getPoint(i);
        curve->setPoint((i + 1) % n, curve->getPoint((i + 1) % n) + shift);
        curve->setPoint((i - 1 + n) % n, curve->getPoint((i - 1 + n) % n) + shift);
        curve->setPoint(i, position);
    }
    else
    {
        // Handle point: keep the chosen continuity in its joint
        curve->setPoint(i, position);
        if (closed)
        {
            int joint = (i % 3 == 1) ? i - 1 : (i + 1) % n;
            keepContinuity(c, joint, i);
        }
    }

    updatePointObjects();
    updatePath();
    printf("Control point %d of curve %d moved to [%.1f, %.1f, %.1f]\n", i, c, position.x, position.y, position.z);
}

void BezierScene::draw()
{
    for (std::shared_ptr<BezierSpline> curve : curves)
    {
        curve->update();
    }

    Scene::draw();

    // Instanced objects have stencil index 0 (they can not be selected)
    glStencilFunc(GL_ALWAYS, 0, 0xFF);
    for (InstancedObject* object : instancedObjects)
    {
        object->draw();
    }
    curvePath->draw();
    controlPolygon->draw();
}

void BezierScene::onKey(int key)
{
    if (key == GLFW_KEY_C)
    {
        const char* names[3] = { "C0 (only common point)", "G1 (same tangent direction)", "C1 (same tangent vector)" };
        continuity = (continuity + 1) % 3;

        // Apply to all joints of the closed spline (curves[1])
        int n = curves[1]->getPointCount();
        for (int j = 0; j < n; j += 3)
        {
            keepContinuity(1, j, (j - 1 + n) % n);
        }
        updatePointObjects();
        updatePath();
        printf("Spline continuity: %s\n", names[continuity]);
    }
    else if (key == GLFW_KEY_DELETE && selectedPoint >= 0)
    {
        // Control points belong to the curve, they can only be moved
        printf("Control points can not be deleted\n");
    }
    else if ((key == GLFW_KEY_E || key == GLFW_KEY_Q) && selectedPoint >= 0)
    {
        glm::vec3 p = curves[pointCurve[selectedPoint]]->getPoint(pointIndex[selectedPoint]);
        p.y += (key == GLFW_KEY_E) ? 0.5f : -0.5f;
        movePoint(selectedPoint, p);
    }
    else
    {
        Scene::onKey(key);
    }
}

void BezierScene::onClick(int id, glm::vec3 worldPosition)
{
    if (mode != 0)
    {
        Scene::onClick(id, worldPosition);
        return;
    }

    // Click on a control point = select it
    for (int k = 0; k < (int)pointObjects.size(); k++)
    {
        if (pointObjects[k]->getID() == id)
        {
            selectedPoint = k;
            Scene::onClick(id, worldPosition);
            printf("Selected control point %d of curve %d (click on the ground = move, E/Q = up/down)\n", pointIndex[k], pointCurve[k]);
            return;
        }
    }

    // Next click = new position of the selected point (unProject, height stays)
    if (selectedPoint >= 0 && id != 0)
    {
        glm::vec3 p = curves[pointCurve[selectedPoint]]->getPoint(pointIndex[selectedPoint]);
        movePoint(selectedPoint, glm::vec3(worldPosition.x, p.y, worldPosition.z));
        return;
    }

    if (id == 0)
    {
        selectedPoint = -1;
    }
    Scene::onClick(id, worldPosition);
}

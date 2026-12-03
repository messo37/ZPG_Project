#pragma once

#include <scenes/Scene.h>
#include <rendering/InstancedObject.h>
#include <rendering/Light.h>
#include <transformations/BezierSpline.h>
#include <transformations/Translate.h>
#include <memory>
#include <vector>

class BezierScene : public Scene
{
private:
    // Instancing: trees, grass, points on the curves and the control polygon
    std::vector<InstancedObject*> instancedObjects;
    InstancedObject* curvePath;
    InstancedObject* controlPolygon;

    // curves[0] = one cubic Bezier curve, curves[1] = closed Bezier spline
    std::vector<std::shared_ptr<BezierSpline>> curves;

    // Control points drawn as small spheres
    std::vector<DrawableObject*> pointObjects;
    std::vector<std::shared_ptr<Translate>> pointTranslations;
    std::vector<int> pointCurve;
    std::vector<int> pointIndex;
    int selectedPoint;

    // continuity in the joints of the closed spline: 0 = C0, 1 = G1, 2 = C1
    int continuity;

    void addCurve(std::vector<glm::vec3> points, bool closed, float delta, Model* sphere, Model* ship, ShaderProgram* pointShader, ShaderProgram* shipShader);
    void movePoint(int point, glm::vec3 position);
    void keepContinuity(int curve, int joint, int changedHandle);
    void updatePointObjects();
    void updatePath();

public:
    BezierScene(Model* ground, Model* tree, Model* bush, Model* sphere, Model* pathSphere, Model* polygonSphere, Model* ship,
        ShaderProgram* groundShader, ShaderProgram* treeShader, ShaderProgram* bushShader,
        ShaderProgram* pointShader, ShaderProgram* trailShader, ShaderProgram* shipShader);
    ~BezierScene();

    void draw() override;
    void onKey(int key) override;
    void onClick(int id, glm::vec3 worldPosition) override;
};

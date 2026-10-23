#pragma once

#include "Scene.h"
#include "../transformations/TransformationComposite.h"
#include "../transformations/Translate.h"
#include "../transformations/Rotate.h"

class TriangleScene : public Scene 
{
private:
    std::shared_ptr<TransformationComposite> transformation;
    std::shared_ptr<Translate> translate;
    std::shared_ptr<Rotate> rotate;
    bool rotateFirst;

    void setOrder();

public:
    TriangleScene(Model* triangle, ShaderProgram* shaderProgram);
    void onKey(int key) override;
};
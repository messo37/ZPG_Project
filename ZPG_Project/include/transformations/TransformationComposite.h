#pragma once

#include <transformations/Transformation.h>
#include <memory>
#include <vector>

class TransformationComposite : public Transformation 
{
private:
    std::vector<std::shared_ptr<Transformation>> transformations;

public:
    void add(std::shared_ptr<Transformation> transformation);
    void clear();
    glm::mat4 getMatrix() override;
};
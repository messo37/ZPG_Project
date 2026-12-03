#include <transformations/TransformationComposite.h>

void TransformationComposite::add(std::shared_ptr<Transformation> transformation) 
{
    transformations.push_back(transformation);
}

void TransformationComposite::clear() 
{
    transformations.clear();
}

// Composite: M = M1 * M2 * ... (the last transformation is applied first)
glm::mat4 TransformationComposite::getMatrix() 
{
    glm::mat4 M = glm::mat4(1.0f); // construct identity matrix

    for (std::shared_ptr<Transformation>& transformation : transformations) 
    {
        M = M * transformation->getMatrix();
    }

    return M;
}
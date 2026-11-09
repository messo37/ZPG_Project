#include <transformations/CompositeTest.h>
#include <transformations/TransformationComposite.h>
#include <transformations/Translate.h>
#include <transformations/Rotate.h>
#include <transformations/Scale.h>

#include <glm/vec4.hpp>
#include <stdio.h>

void runCompositeTest() 
{
    glm::vec4 A = glm::vec4(1.0f, 1.0f, 0.0f, 1.0f);

    std::shared_ptr<Translate> translate = std::make_shared<Translate>(1.0f, 0.0f, 0.0f);
    std::shared_ptr<Rotate> rotate = std::make_shared<Rotate>(90.0f, 0.0f, 0.0f, 1.0f);

    std::shared_ptr<TransformationComposite> rotateFirst = std::make_shared<TransformationComposite>();
    rotateFirst->add(translate);
    rotateFirst->add(rotate);

    std::shared_ptr<TransformationComposite> translateFirst = std::make_shared<TransformationComposite>();
    translateFirst->add(rotate);
    translateFirst->add(translate);

    std::shared_ptr<TransformationComposite> group = std::make_shared<TransformationComposite>();
    group->add(std::make_shared<Scale>(2.0f));
    group->add(rotateFirst);

    glm::vec4 A1 = rotateFirst->getMatrix() * A;
    glm::vec4 A2 = translateFirst->getMatrix() * A;
    glm::vec4 A3 = group->getMatrix() * A;

    printf("Composite test\n");
    printf("A = [%.1f, %.1f]\n", A.x, A.y);
    printf("Rotation, then translation (M = T * R): [%.1f, %.1f]\n", A1.x, A1.y);
    printf("Translation, then rotation (M = R * T): [%.1f, %.1f]\n", A2.x, A2.y);
    printf("Scale 2x, composite in composite:       [%.1f, %.1f]\n\n", A3.x, A3.y);
}
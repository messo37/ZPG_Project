#pragma once

#include <transformations/Transformation.h>
#include <glm/vec3.hpp>
#include <glm/mat4x4.hpp>
#include <glm/mat4x3.hpp>
#include <vector>

// Movement along a Bezier spline (lecture 10)
// Spline = cubic Bezier curves joined together, 4 control points = one cubic
// Open curve: points P0..P3n, segment s uses P3s, P3s+1, P3s+2, P3s+3
// Closed curve: points P0..P3n-1, the last segment ends in P0
class BezierSpline : public Transformation
{
private:
    std::vector<glm::vec3> points;
    bool closed;
    float t;      // parameter of the whole spline, t in <0, number of segments>
    float delta;  // change of t in one frame
    glm::mat4 A;  // Bezier matrix

    glm::mat4x3 getB(int segment);

public:
    BezierSpline(std::vector<glm::vec3> points, bool closed, float delta);

    int getSegmentCount();
    int getPointCount();
    glm::vec3 getPoint(int index);
    void setPoint(int index, glm::vec3 point);

    glm::vec3 getPosition(float globalT);
    glm::vec3 getTangent(float globalT);

    void update();
    glm::mat4 getMatrix() override;
};

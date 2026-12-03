#include <transformations/BezierSpline.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <math.h>

BezierSpline::BezierSpline(std::vector<glm::vec3> points, bool closed, float delta)
{
    this->points = points;
    this->closed = closed;
    this->delta = delta;
    t = 0.0f;

    // Bezier matrix of the cubic curve (lecture 10)
    A = glm::mat4(glm::vec4(-1.0, 3.0, -3.0, 1.0),
                  glm::vec4(3.0, -6.0, 3.0, 0),
                  glm::vec4(-3.0, 3.0, 0, 0),
                  glm::vec4(1, 0, 0, 0));
}

int BezierSpline::getSegmentCount()
{
    if (closed)
    {
        return (int)points.size() / 3;
    }
    return ((int)points.size() - 1) / 3;
}

int BezierSpline::getPointCount()
{
    return (int)points.size();
}

glm::vec3 BezierSpline::getPoint(int index)
{
    return points[index];
}

void BezierSpline::setPoint(int index, glm::vec3 point)
{
    points[index] = point;
}

// B = 4 control points of one segment
glm::mat4x3 BezierSpline::getB(int segment)
{
    int n = (int)points.size();
    int i = segment * 3;
    return glm::mat4x3(points[i % n], points[(i + 1) % n], points[(i + 2) % n], points[(i + 3) % n]);
}

glm::vec3 BezierSpline::getPosition(float globalT)
{
    // integer part of globalT = segment, the rest = t in <0, 1> of this segment
    int segment = glm::min((int)globalT, getSegmentCount() - 1);
    float t = globalT - segment;

    // P(t) = [t^3, t^2, t, 1] * A * B^T
    glm::vec4 p = glm::vec4(t * t * t, t * t, t, 1.0f);
    glm::vec3 point = p * A * glm::transpose(getB(segment));
    return point;
}

glm::vec3 BezierSpline::getTangent(float globalT)
{
    int segment = glm::min((int)globalT, getSegmentCount() - 1);
    float t = globalT - segment;

    // Derivative (tangent vector): P'(t) = [3t^2, 2t, 1, 0] * A * B^T
    glm::vec4 p = glm::vec4(3.0f * t * t, 2.0f * t, 1.0f, 0.0f);
    return p * A * glm::transpose(getB(segment));
}

void BezierSpline::update()
{
    float segments = (float)getSegmentCount();
    t += delta;

    if (closed)
    {
        // closed curve: start again from the beginning
        if (t >= segments)
        {
            t -= segments;
        }
    }
    else if (t >= segments || t <= 0.0f)
    {
        // open curve: there and back
        delta *= -1;
        t = glm::clamp(t, 0.0f, segments);
    }
}

glm::mat4 BezierSpline::getMatrix()
{
    glm::vec3 point = getPosition(t);

    // Direction of the movement = tangent vector P'(t)
    glm::vec3 tangent = getTangent(t);
    if (delta < 0.0f)
    {
        tangent = -tangent;
    }

    // Rotation angle from the tangent vector (lecture 10: phi = atan2(P'y, P'x)),
    // here in the XZ plane, the model looks along +z
    float phi = atan2(tangent.x, tangent.z);

    glm::mat4 M = glm::translate(glm::mat4(1.0f), point);
    M = glm::rotate(M, phi, glm::vec3(0.0f, 1.0f, 0.0f));
    return M;
}

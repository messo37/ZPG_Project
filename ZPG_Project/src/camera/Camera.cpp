#include <camera/Camera.h>

#include <glm/gtc/matrix_transform.hpp>
#include <math.h>

Camera::Camera()
{
    up = glm::vec3(0.0f, 1.0f, 0.0f);
    fov = 60.0f;
    aspect = 1.0f;
    resolution = glm::vec2(1.0f, 1.0f);
    speed = 1.5f;
    setPosition(glm::vec3(0.0f, 0.0f, 2.0f), 90.0f, 270.0f);
}

void Camera::updateTarget()
{
    float a = glm::radians(alpha);
    float f = glm::radians(fi);

    target.x = sin(a) * cos(f);
    target.z = sin(a) * sin(f);
    target.y = cos(a);
}

void Camera::setPosition(glm::vec3 eye, float alpha, float fi)
{
    this->eye = eye;
    this->alpha = alpha;
    this->fi = fi;
    updateTarget();
    notifyAll();
}

void Camera::setSpeed(float speed)
{
    this->speed = speed;
}

void Camera::setFov(float fov)
{
    this->fov = fov;
    notifyAll();
}

void Camera::setAspect(float aspect)
{
    this->aspect = aspect;
    notifyAll();
}

void Camera::setResolution(int width, int height)
{
    resolution = glm::vec2((float)width, (float)height);
    setAspect((float)width / (float)height);
}

glm::vec2 Camera::getResolution()
{
    return resolution;
}

float Camera::getFov()
{
    return fov;
}

glm::vec3 Camera::getEye()
{
    return eye;
}

glm::vec3 Camera::getTarget()
{
    return target;
}

glm::mat4 Camera::getCamera()
{
    return glm::lookAt(eye, eye + target, up);
}

glm::mat4 Camera::getProjection()
{
    return glm::perspective(glm::radians(fov), aspect, 0.1f, 100.0f);
}

void Camera::toFront(float deltaTime)
{
    eye += glm::normalize(target) * speed * deltaTime;
    notifyAll();
}

void Camera::toBack(float deltaTime)
{
    eye -= glm::normalize(target) * speed * deltaTime;
    notifyAll();
}

void Camera::toLeft(float deltaTime)
{
    eye -= glm::normalize(glm::cross(target, up)) * speed * deltaTime;
    notifyAll();
}

void Camera::toRight(float deltaTime)
{
    eye += glm::normalize(glm::cross(target, up)) * speed * deltaTime;
    notifyAll();
}

void Camera::rotate(float deltaAlpha, float deltaFi)
{
    alpha += deltaAlpha;
    fi += deltaFi;

    if (alpha < 1.0f)
    {
        alpha = 1.0f;
    }
    if (alpha > 179.0f)
    {
        alpha = 179.0f;
    }

    updateTarget();
    notifyAll();
}
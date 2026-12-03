#version 330 core

layout (location = 0) in vec3 position;
layout (location = 3) in vec2 vt;

uniform mat4 viewMatrix = mat4(1.0);
uniform mat4 projectionMatrix = mat4(1.0);

out vec2 uv;

void main()
{
    uv = vt;
    // Only rotation of the camera, the dome moves together with the camera
    mat4 viewRotation = mat4(mat3(viewMatrix));
    gl_Position = projectionMatrix * viewRotation * vec4(position, 1.0);
}

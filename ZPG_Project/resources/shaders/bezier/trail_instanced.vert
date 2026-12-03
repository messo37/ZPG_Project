#version 330 core

// Instancing (lecture 11): vp = vertex position, ip = instance position
layout (location = 0) in vec3 vp;
layout (location = 4) in vec3 ip;

uniform mat4 modelMatrix = mat4(1.0); // same for all instances (scale)
uniform mat4 viewMatrix = mat4(1.0);
uniform mat4 projectionMatrix = mat4(1.0);

void main()
{
    vec3 worldPosition = vec3(modelMatrix * vec4(vp, 1.0)) + ip;
    gl_Position = projectionMatrix * viewMatrix * vec4(worldPosition, 1.0);
}

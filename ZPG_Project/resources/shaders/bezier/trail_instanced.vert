#version 330 core

// Instancing (lecture 11, cv11): vp = vertex position, instanceMatrix = model matrix of this instance
layout (location = 0) in vec3 vp;
layout (location = 4) in mat4 instanceMatrix;

uniform mat4 viewMatrix = mat4(1.0);
uniform mat4 projectionMatrix = mat4(1.0);

void main()
{
    gl_Position = projectionMatrix * viewMatrix * instanceMatrix * vec4(vp, 1.0);
}

#version 330 core

layout (location = 0) in vec3 position;

uniform mat4 viewMatrix = mat4(1.0);
uniform mat4 projectionMatrix = mat4(1.0);

out vec3 texCoord;

void main()
{
    texCoord = position;
    mat4 viewRotation = mat4(mat3(viewMatrix));
    gl_Position = projectionMatrix * viewRotation * vec4(position, 1.0);
}

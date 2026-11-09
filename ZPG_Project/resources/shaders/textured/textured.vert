#version 330 core

layout (location = 0) in vec3 position;
layout (location = 1) in vec3 normal;
layout (location = 3) in vec2 vertexUV;

uniform mat4 modelMatrix = mat4(1.0);
uniform mat4 viewMatrix = mat4(1.0);
uniform mat4 projectionMatrix = mat4(1.0);
uniform mat3 normalMatrix = mat3(1.0);

out vec3 worldPosition;
out vec3 worldNormal;
out vec2 uv;

void main()
{
    vec4 pos = modelMatrix * vec4(position, 1.0);
    worldPosition = pos.xyz / pos.w;
    worldNormal = normalize(normalMatrix * normal);
    uv = vertexUV;
    gl_Position = projectionMatrix * viewMatrix * pos;
}

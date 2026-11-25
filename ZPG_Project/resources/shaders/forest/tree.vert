#version 330 core

layout (location = 0) in vec3 position;
layout (location = 1) in vec3 normal;

out vec3 vertexColor;
out vec3 worldPosition;
out vec3 worldNormal;

uniform mat4 modelMatrix = mat4(1.0);
uniform mat4 viewMatrix = mat4(1.0);
uniform mat4 projectionMatrix = mat4(1.0);
uniform mat3 normalMatrix = mat3(1.0);

void main()
{
    if (gl_VertexID > 36443)
    {
        vertexColor = vec3(0.25, 0.6, 0.1);
    }
    else
    {
        vertexColor = vec3(0.4, 0.25, 0.1);
    }

    vec4 pos = modelMatrix * vec4(position, 1.0);
    worldPosition = pos.xyz / pos.w;
    worldNormal = normalize(normalMatrix * normal);
    gl_Position = projectionMatrix * viewMatrix * pos;
}
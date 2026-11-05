#version 330 core

layout (location = 0) in vec3 position;
layout (location = 1) in vec3 normal;
layout (location = 2) in vec3 color;

uniform mat4 modelMatrix = mat4(1.0);
uniform mat4 viewMatrix = mat4(1.0);
uniform mat4 projectionMatrix = mat4(1.0);

uniform float hours = 0.0;
uniform float minutes = 0.0;
uniform float seconds = 0.0;

out vec3 vertexColor;

bool isColor(vec3 c)
{
    return distance(color, c) < 0.1;
}

mat4 rotateZ(float angle)
{
    float c = cos(radians(angle));
    float s = sin(radians(angle));
    return mat4(c, s, 0.0, 0.0,
               -s, c, 0.0, 0.0,
               0.0, 0.0, 1.0, 0.0,
               0.0, 0.0, 0.0, 1.0);
}

void main()
{
    mat4 handMatrix = mat4(1.0);

    if (isColor(vec3(1.0, 0.0, 0.0)))
    {
        handMatrix = rotateZ(-seconds * 6.0);
    }
    else if (isColor(vec3(0.0, 1.0, 0.0)))
    {
        handMatrix = rotateZ(-(minutes * 6.0 + seconds * 0.1));
    }
    else if (isColor(vec3(0.0, 0.0, 1.0)))
    {
        handMatrix = rotateZ(-(hours * 30.0 + minutes * 0.5));
    }

    vertexColor = color;
    if (isColor(vec3(1.0, 1.0, 0.0)))
    {
        vertexColor = vec3(5.0, 195.0, 222.0) / 255.0;
    }
    else if (isColor(vec3(0.0, 0.0, 0.0)) && length(position.xy) > 0.85)
    {
        vertexColor = vec3(0.5, 0.5, 0.5);
    }

    gl_Position = projectionMatrix * viewMatrix * modelMatrix * handMatrix * vec4(position, 1.0);
}
#version 330 core

in vec3 vertexNormal;

out vec4 FragColor;

void main()
{
    FragColor = vec4(abs(vertexNormal), 1.0);
}
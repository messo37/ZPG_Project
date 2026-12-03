#version 330 core

uniform vec3 objectColor = vec3(0.9, 0.9, 0.8);

out vec4 FragColor;

void main()
{
    FragColor = vec4(objectColor, 1.0);
}

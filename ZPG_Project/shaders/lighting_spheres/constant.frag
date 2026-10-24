#version 330 core

out vec4 FragColor;

void main()
{
    vec3 objectColor = vec3(0.385, 0.647, 0.812);
    vec3 ambient = 0.1 * objectColor;

    FragColor = vec4(ambient, 1.0);
}
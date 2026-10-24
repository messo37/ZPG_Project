#version 330 core

in vec3 vertexColor;

out vec4 FragColor;

void main()
{
    vec3 ambientLight = vec3(1.0, 1.0, 1.0);
    vec3 objectColor = vertexColor;

    vec3 ambient = ambientLight * objectColor;
    FragColor = vec4(ambient, 1.0);
}
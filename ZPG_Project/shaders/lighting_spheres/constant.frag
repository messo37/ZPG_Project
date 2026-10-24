#version 330 core

out vec4 FragColor;

void main()
{
    vec3 ambientLight = vec3(1.0, 1.0, 1.0);
    vec3 objectColor = vec3(0.385, 0.647, 0.812);

    vec3 ambient = ambientLight * objectColor;
    FragColor = vec4(ambient, 1.0);
}
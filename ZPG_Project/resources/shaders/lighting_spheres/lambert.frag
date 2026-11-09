#version 330 core

in vec3 worldPosition;
in vec3 worldNormal;

uniform vec3 lightPosition = vec3(0.0, 0.0, 0.0);

out vec4 FragColor;

float calculateAttenuation(float distance)
{
    float kc = 1.0;
    float kl = 0.1;
    float kq = 0.01;
    float attenuation = 1.0 / (kc + kl * distance + kq * distance * distance);
    return clamp(attenuation, 0.0, 1.0);
}

float calculateDiffuse(vec3 lightDir, vec3 normal)
{
    float dotLN = dot(normalize(lightDir), normalize(normal));
    return max(dotLN, 0.0);
}

void main()
{
    vec3 lightDir = lightPosition - worldPosition;

    vec3 objectColor = vec3(0.385, 0.647, 0.812);
    vec3 ambient = 0.1 * objectColor;

    float attenuation = calculateAttenuation(length(lightDir));
    float diff = calculateDiffuse(lightDir, worldNormal);

    vec3 color = ambient + attenuation * diff * objectColor;
    FragColor = vec4(color, 1.0);
}
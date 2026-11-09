#version 330 core

in vec3 worldPosition;
in vec3 worldNormal;

uniform vec3 lightPosition = vec3(0.0, 0.0, 0.0);
uniform vec3 cameraPosition = vec3(0.0, 0.0, 0.0);
uniform float shininess = 32.0;
uniform int specularCheck = 1;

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

float calculateSpecular(vec3 lightDir, vec3 normal, vec3 viewDir)
{
    if (specularCheck == 1 && dot(lightDir, normal) < 0.0)
    {
        return 0.0;
    }

    vec3 halfwayDir = normalize(normalize(lightDir) + normalize(viewDir));
    return pow(max(dot(normalize(normal), halfwayDir), 0.0), shininess);
}

void main()
{
    vec3 lightDir = lightPosition - worldPosition;
    vec3 viewDir = cameraPosition - worldPosition;

    vec3 objectColor = vec3(0.385, 0.647, 0.812);
    vec3 ambient = 0.1 * objectColor;
    vec3 lightColor = vec3(1.0, 1.0, 1.0);

    float attenuation = calculateAttenuation(length(lightDir));
    float diff = calculateDiffuse(lightDir, worldNormal);
    float spec = calculateSpecular(lightDir, worldNormal, viewDir);

    // I = Ia + Id + Is
    vec3 color = ambient + attenuation * (diff * objectColor + spec * lightColor);
    FragColor = vec4(color, 1.0);
}
#version 330 core

#define FIREFLY_COUNT 10

in vec3 vertexColor;
in vec3 worldPosition;
in vec3 worldNormal;

uniform vec3 lightPositions[FIREFLY_COUNT];
uniform vec3 cameraPosition = vec3(0.0, 0.0, 0.0);
uniform vec3 cameraDirection = vec3(0.0, 0.0, -1.0);
uniform int flashlightOn = 1;

out vec4 FragColor;

float calculateAttenuation(float distance, float kc, float kl, float kq)
{
    float attenuation = 1.0 / (kc + kl * distance + kq * distance * distance);
    return clamp(attenuation, 0.0, 1.0);
}

float calculateDiffuse(vec3 lightDir, vec3 normal)
{
    float dotLN = dot(normalize(lightDir), normalize(normal));
    return max(dotLN, 0.0);
}

float calculateFlashlight(vec3 lightDir)
{
    float innerCutoff = cos(radians(8.0));
    float outerCutoff = cos(radians(15.0));
    float theta = dot(normalize(-lightDir), normalize(cameraDirection));
    return clamp((theta - outerCutoff) / (innerCutoff - outerCutoff), 0.0, 1.0);
}

void main()
{
    vec3 objectColor = vertexColor;
    vec3 fireflyColor = vec3(1.0, 0.9, 0.4);

    vec3 color = 0.15 * objectColor;

    for (int i = 0; i < FIREFLY_COUNT; i++)
    {
        vec3 lightDir = lightPositions[i] - worldPosition;
        float attenuation = calculateAttenuation(length(lightDir), 1.0, 3.0, 20.0);
        color += attenuation * calculateDiffuse(lightDir, worldNormal) * objectColor * fireflyColor;
    }

    if (flashlightOn == 1)
    {
        vec3 lightDir = cameraPosition - worldPosition;
        float attenuation = calculateAttenuation(length(lightDir), 1.0, 0.1, 0.05);
        color += calculateFlashlight(lightDir) * attenuation * calculateDiffuse(lightDir, worldNormal) * objectColor;
    }

    FragColor = vec4(color, 1.0);
}

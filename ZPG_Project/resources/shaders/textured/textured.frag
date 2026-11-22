#version 330 core

in vec3 worldPosition;
in vec3 worldNormal;
in vec2 uv;

uniform sampler2D textureUnitID;
uniform vec3 lightPosition = vec3(0.0, 6.0, 6.0);
uniform vec3 lightColor = vec3(1.0, 1.0, 1.0);
uniform vec3 cameraPosition = vec3(0.0, 0.0, 0.0);
uniform vec3 cameraDirection = vec3(0.0, 0.0, -1.0);
uniform int flashlightOn = 0;
uniform vec3 flashlightColor = vec3(0.8, 0.85, 1.0);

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

float calculateSpecular(vec3 lightDir, vec3 normal, vec3 viewDir)
{
    if (dot(lightDir, normal) < 0.0)
    {
        return 0.0;
    }

    float shininess = 32.0;
    vec3 reflectDir = reflect(-normalize(lightDir), normalize(normal));
    return pow(max(dot(normalize(viewDir), reflectDir), 0.0), shininess);
}

float calculateFlashlight(vec3 lightDir)
{
    float innerCutoff = cos(radians(10.0));
    float outerCutoff = cos(radians(18.0));
    float theta = dot(normalize(-lightDir), normalize(cameraDirection));
    return clamp((theta - outerCutoff) / (innerCutoff - outerCutoff), 0.0, 1.0);
}

void main()
{
    vec3 lightDir = lightPosition - worldPosition;
    vec3 viewDir = cameraPosition - worldPosition;

    vec3 objectColor = texture(textureUnitID, uv).rgb;
    vec3 ambient = 0.2 * objectColor * lightColor;

    float attenuation = calculateAttenuation(length(lightDir), 1.0, 0.02, 0.002);
    float diff = calculateDiffuse(lightDir, worldNormal);
    float spec = calculateSpecular(lightDir, worldNormal, viewDir);

    // I = Ia + Id + Is
    vec3 color = ambient + attenuation * (diff * objectColor + 0.3 * spec) * lightColor;

    if (flashlightOn == 1)
    {
        vec3 flashDir = cameraPosition - worldPosition;
        float flashAttenuation = calculateAttenuation(length(flashDir), 1.0, 0.09, 0.032);
        float flashDiff = calculateDiffuse(flashDir, worldNormal);
        float flashSpec = calculateSpecular(flashDir, worldNormal, viewDir);
        color += calculateFlashlight(flashDir) * flashAttenuation * (flashDiff * objectColor + 0.3 * flashSpec) * flashlightColor;
    }

    FragColor = vec4(color, 1.0);
}

#version 330 core

in vec3 worldPosition;
in vec3 worldNormal;
in vec2 uv;

uniform sampler2D textureUnitID;
uniform vec3 lightPosition = vec3(0.0, 6.0, 6.0);
uniform vec3 cameraPosition = vec3(0.0, 0.0, 0.0);

out vec4 FragColor;

float calculateAttenuation(float distance)
{
    float kc = 1.0;
    float kl = 0.02;
    float kq = 0.002;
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

void main()
{
    vec3 lightDir = lightPosition - worldPosition;
    vec3 viewDir = cameraPosition - worldPosition;

    vec3 objectColor = texture(textureUnitID, uv).rgb;
    vec3 ambient = 0.2 * objectColor;
    vec3 lightColor = vec3(1.0, 1.0, 1.0);

    float attenuation = calculateAttenuation(length(lightDir));
    float diff = calculateDiffuse(lightDir, worldNormal);
    float spec = calculateSpecular(lightDir, worldNormal, viewDir);

    // I = Ia + Id + Is
    vec3 color = ambient + attenuation * (diff * objectColor + 0.3 * spec * lightColor);
    FragColor = vec4(color, 1.0);
}

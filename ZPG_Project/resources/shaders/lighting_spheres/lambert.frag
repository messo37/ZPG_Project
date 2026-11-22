#version 330 core

in vec3 worldPosition;
in vec3 worldNormal;

uniform vec3 lightPosition = vec3(0.0, 0.0, 0.0);
uniform float constantAttenuation = 1.0;
uniform float linearAttenuation = 0.1;
uniform float quadraticAttenuation = 0.01;

out vec4 FragColor;

// Point light attenuation calculation
float attenuation(float d, float c, float l, float q)
{
    // d = distance from the light to the fragment
    // c = constant attenuation factor
    // l = linear attenuation factor
    // q = quadratic attenuation factor
    float att = 1.0 / (c + l * d + q * d * d);
    return clamp(att, 0.0, 1.0);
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

    float att = attenuation(length(lightDir), constantAttenuation, linearAttenuation, quadraticAttenuation);
    float diff = calculateDiffuse(lightDir, worldNormal);

    vec3 color = ambient + att * diff * objectColor;
    FragColor = vec4(color, 1.0);
}
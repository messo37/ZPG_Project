#version 330 core

#define MAX_LIGHTS 4
#define POINT_LIGHT 0
#define DIRECTIONAL_LIGHT 1
#define SPOT_LIGHT 2

struct Light
{
    int type;
    vec4 position;
    vec3 direction;
    vec4 diffuse;
    vec4 specular;
    float constantAttenuation;
    float linearAttenuation;
    float quadraticAttenuation;
    float innerCutoff;
    float outerCutoff;
};

in vec3 worldPosition;
in vec3 worldNormal;
in vec2 uv;

uniform sampler2D textureUnitID;
uniform Light lights[MAX_LIGHTS];
uniform int numberOfLights = 0;
uniform float ambientStrength = 0.2;
uniform vec3 cameraPosition = vec3(0.0, 0.0, 0.0);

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

float calculateSpotlight(vec3 lightDir, Light light)
{
    float alpha = light.outerCutoff;
    float beta = light.innerCutoff;
    float dotLF = dot(normalize(-lightDir), normalize(light.direction));
    float intens = (dotLF - alpha) / (beta - alpha);
    intens = clamp(intens, 0.0, 1.0);
    return intens;
}

vec3 calculateLight(Light light, vec3 objectColor, vec3 viewDir)
{
    vec3 lightDir;
    float att = 1.0;

    if (light.type == DIRECTIONAL_LIGHT)
    {
        // Only direction, no position and no attenuation
        lightDir = -light.direction;
    }
    else
    {
        lightDir = light.position.xyz - worldPosition;
        att = attenuation(length(lightDir), light.constantAttenuation, light.linearAttenuation, light.quadraticAttenuation);
    }

    if (light.type == SPOT_LIGHT)
    {
        att *= calculateSpotlight(lightDir, light);
    }

    float diff = calculateDiffuse(lightDir, worldNormal);
    float spec = calculateSpecular(lightDir, worldNormal, viewDir);
    return att * (diff * objectColor * light.diffuse.rgb + spec * light.specular.rgb);
}

void main()
{
    vec3 objectColor = texture(textureUnitID, uv).rgb;
    vec3 viewDir = cameraPosition - worldPosition;

    // I = Ia + sum(Id + Is) for all lights
    vec3 color = ambientStrength * objectColor;

    for (int i = 0; i < numberOfLights; i++)
    {
        color += calculateLight(lights[i], objectColor, viewDir);
    }

    FragColor = vec4(color, 1.0);
}

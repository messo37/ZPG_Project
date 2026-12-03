#version 330 core

#define MAX_LIGHTS 16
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
    int useBlinn;
};

// Material of the object (lecture): ra, rd, rs = reflection coefficients, h = shininess
struct Material
{
    vec3 ra;
    vec3 rd;
    vec3 rs;
    float h;
};

in vec3 worldPosition;
in vec3 worldNormal;
in vec2 uv;

uniform sampler2D textureUnitID;
uniform Light lights[MAX_LIGHTS];
uniform Material material;
uniform int numberOfLights = 0;
uniform float ambientStrength = 0.2; // Ia
uniform vec3 cameraPosition = vec3(0.0, 0.0, 0.0);

// 0 = hard edge, 1 = linear from the center, 2 = soft edge (alpha, beta)
uniform int spotMode = 2;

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

float calculateSpecular(vec3 lightDir, vec3 normal, vec3 viewDir, float h, int useBlinn)
{
    if (dot(lightDir, normal) < 0.0)
    {
        return 0.0;
    }

    if (useBlinn == 1)
    {
        // Blinn: halfway vector between the light and the view direction
        vec3 halfwayDir = normalize(normalize(lightDir) + normalize(viewDir));
        return pow(max(dot(normalize(normal), halfwayDir), 0.0), h);
    }

    // Phong: reflected light vector
    vec3 reflectDir = reflect(-normalize(lightDir), normalize(normal));
    return pow(max(dot(normalize(viewDir), reflectDir), 0.0), h);
}

float calculateSpotlight(vec3 lightDir, Light light)
{
    float alpha = light.outerCutoff;
    float beta = light.innerCutoff;
    float dotLF = dot(normalize(-lightDir), normalize(light.direction));
    float intens;

    if (spotMode == 0)
    {
        // Hard edge of the cone
        intens = dotLF > alpha ? 1.0 : 0.0;
    }
    else if (spotMode == 1)
    {
        // Linear fading from the center to the edge
        intens = (dotLF - alpha) / (1.0 - alpha);
    }
    else
    {
        // Soft edge between the outer (alpha) and inner (beta) angle
        intens = (dotLF - alpha) / (beta - alpha);
    }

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
    float spec = calculateSpecular(lightDir, worldNormal, viewDir, material.h, light.useBlinn);
    // Id = rd * diffuse light * (l . n), Is = rs * specular light * (r . v)^h
    vec3 diffuse = material.rd * diff * objectColor * light.diffuse.rgb;
    vec3 specular = material.rs * spec * light.specular.rgb;
    return att * (diffuse + specular);
}

void main()
{
    vec3 objectColor = texture(textureUnitID, uv).rgb;
    vec3 viewDir = cameraPosition - worldPosition;

    // Phong: I = ra * Ia + sum(rd * Id + rs * Is) for all lights
    vec3 color = material.ra * ambientStrength * objectColor;

    for (int i = 0; i < numberOfLights; i++)
    {
        color += calculateLight(lights[i], objectColor, viewDir);
    }

    FragColor = vec4(color, 1.0);
}

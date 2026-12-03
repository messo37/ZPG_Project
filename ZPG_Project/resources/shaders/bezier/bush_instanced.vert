#version 330 core

// Instancing (lecture 11): vp = vertex position, vn = vertex normal, ip = instance position
layout (location = 0) in vec3 vp;
layout (location = 1) in vec3 vn;
layout (location = 4) in vec3 ip;

out vec3 vertexColor;
out vec3 worldPosition;
out vec3 worldNormal;

uniform mat4 modelMatrix = mat4(1.0); // same for all instances (scale)
uniform mat3 normalMatrix = mat3(1.0);
uniform mat4 viewMatrix = mat4(1.0);
uniform mat4 projectionMatrix = mat4(1.0);

void main()
{
    vertexColor = vec3(0.3, 0.65, 0.1);

    // worldPosition = vp + ip (every instance has its own position)
    worldPosition = vec3(modelMatrix * vec4(vp, 1.0)) + ip;
    worldNormal = normalize(normalMatrix * vn);
    gl_Position = projectionMatrix * viewMatrix * vec4(worldPosition, 1.0);
}

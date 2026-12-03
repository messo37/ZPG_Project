#version 330 core

// Instancing (lecture 11, cv11): vp = vertex position, vn = vertex normal,
// instanceMatrix = model matrix of this instance (from VBO2)
layout (location = 0) in vec3 vp;
layout (location = 1) in vec3 vn;
layout (location = 4) in mat4 instanceMatrix;

out vec3 vertexColor;
out vec3 worldPosition;
out vec3 worldNormal;

uniform mat4 viewMatrix = mat4(1.0);
uniform mat4 projectionMatrix = mat4(1.0);

void main()
{
    // trunk is brown, leaves are green
    if (gl_VertexID > 36443)
    {
        vertexColor = vec3(0.25, 0.6, 0.1);
    }
    else
    {
        vertexColor = vec3(0.4, 0.25, 0.1);
    }

    // Every instance has its own model matrix (position, rotation, scale)
    mat4 modelMatrix = instanceMatrix;
    mat3 normalMatrix = transpose(inverse(mat3(modelMatrix)));

    worldPosition = vec3(modelMatrix * vec4(vp, 1.0));
    worldNormal = normalize(normalMatrix * vn);
    gl_Position = projectionMatrix * viewMatrix * vec4(worldPosition, 1.0);
}

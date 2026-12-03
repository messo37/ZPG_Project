#version 330 core

in vec2 uv;

uniform sampler2D textureUnitID;

out vec4 FragColor;

// Constant shader for the sky (no lighting)
void main()
{
    FragColor = texture(textureUnitID, uv);
}

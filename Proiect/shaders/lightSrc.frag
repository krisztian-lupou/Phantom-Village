#version 410 core

in vec2 TexCoords;
out vec4 fColor;

uniform sampler2D sunTexture;

void main() 
{    
    fColor = texture(sunTexture, TexCoords);
}

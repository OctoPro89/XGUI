#version 330 core
in vec2 TexCoord;
out vec4 FragColor;

uniform sampler2D textAtlas;
uniform vec4 color;

void main()
{
    vec4 sampled = texture(textAtlas, TexCoord);
    FragColor = sampled * color;

    if (FragColor.a < 0.1)
        discard;
}

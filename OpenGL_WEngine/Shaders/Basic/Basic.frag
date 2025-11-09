#version 450 core

in vec4 vertexColor;
in vec4 vertPos;
in vec2 texCoord;


// uniform float ourColor;
uniform sampler2D texture1;
uniform sampler2D texture2;


out vec4 fragColor;

void main() {
    fragColor = mix(texture(texture1, texCoord), texture(texture2, vec2(texCoord.x, texCoord.y)), .2f) * vertexColor;
}

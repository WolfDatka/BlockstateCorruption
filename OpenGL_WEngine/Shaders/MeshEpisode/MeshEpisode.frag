#version 450 core

in vec2 texCoord;

uniform sampler2D diffTex0;
uniform sampler2D diffTex1;
uniform sampler2D diffTex2;
uniform sampler2D specTex0;
uniform sampler2D specTex1;


out vec4 fragColor;

void main() {
    fragColor = texture(diffTex0, texCoord);
}

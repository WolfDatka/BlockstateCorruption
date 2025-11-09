#version 450 core

in vec3 normal;
in vec3 fragPos;
in vec2 texCoord;


uniform sampler2D diffTex0;
uniform sampler2D diffTex1;
uniform sampler2D diffTex2;
uniform sampler2D specTex0;
uniform sampler2D specTex1;

uniform vec3 lightColor;
uniform vec3 lightSrcPos;

uniform vec3 viewPos;


out vec4 fragColor;

void main() {
    vec4 baseColor = texture(diffTex0, texCoord);
    float specularStrength = texture(specTex0, texCoord).r;
    vec3 norm = normalize(normal);

    // Ambient
    float ambientStrength = .1f;
    vec3 amibent = baseColor.xyz * ambientStrength;

    // Diffuse
    vec3 lightDir = normalize(lightSrcPos - fragPos);
    float diff = max(dot(norm, lightDir), 0.f);
    vec3 diffuse = diff * baseColor.xyz;

    // Specular
    float shininess = 32;
    vec3 viewDir = normalize(viewPos - fragPos);
    vec3 reflectDir = reflect(-lightDir, norm);
    float spec = pow(max(dot(viewDir, reflectDir), 0.f), shininess);
    vec3 specular = specularStrength * spec * lightColor;

    fragColor = vec4((amibent + diffuse + specular) * lightColor, baseColor.w);
}

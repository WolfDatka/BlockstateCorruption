#version 450 core

in vec3 normal;
in vec3 fragPos;


uniform vec3 objectColor;
uniform vec3 lightColor;
uniform vec3 lightSrcPos;

uniform vec3 viewPos;


out vec4 fragColor;

void main() {
    float ambientStrength = .1f;
    float specularStrength = .5f;
    vec3 lightDir = normalize(lightSrcPos - fragPos);

    vec3 amibent = lightColor * ambientStrength;

    vec3 diffuse = max(dot(normal, lightDir), 0.f) * lightColor;

    vec3 viewDir = normalize(viewPos - fragPos);
    vec3 reflectDir = reflect(-lightDir, normal);
    vec3 specular = specularStrength * pow(max(dot(viewDir, reflectDir), 0.0), 32) * lightColor;

    vec3 result = (amibent + diffuse + specular) * objectColor;
    fragColor = vec4(result, 1.f);
}

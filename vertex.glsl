#version 330 core

layout(location = 0) in vec3 position;
layout(location = 1) in vec2 texCoord;
layout(location = 2) in vec3 normal;

uniform mat4 MVP;
uniform mat4 M;

out vec2 vTexCoord;
out vec3 vNormal;

void main() {
    gl_Position = MVP * vec4(position, 1.0);
    vTexCoord = texCoord;
    vNormal = mat3(transpose(inverse(M))) * normal;
}

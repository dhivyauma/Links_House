#version 330 core

in vec2 vTexCoord;
in vec3 vNormal;

uniform sampler2D texSampler;

out vec4 fragColor;

void main() {
    vec3 lightDir = normalize(vec3(0.3, 1.0, 0.5));
    float ambient = 0.5;
    float diffuse = max(dot(normalize(vNormal), lightDir), 0.0) * 0.6;
    float light = ambient + diffuse;

    vec4 texColor = texture(texSampler, vTexCoord);
    fragColor = vec4(texColor.rgb * light, texColor.a);
}

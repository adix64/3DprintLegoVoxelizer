#version 330
uniform sampler2D texture1;
in vec2 texcoord;
in vec3 world_normal;
layout(location = 0) out vec4 out_color;
void main() {
    vec3 N = normalize(world_normal);
    float light = 0.55 + 0.45 * max(dot(N, normalize(vec3(0.4, 0.8, 0.6))), 0.0);
    out_color = vec4(texture(texture1, vec2(texcoord.x, 1.0 - texcoord.y)).rgb * light, 1.0);
}

#version 330
uniform vec3 uColor;
uniform vec3 eye_pos;
in vec3 world_pos;
in vec3 world_normal;
in vec3 vcolor;
layout(location = 0) out vec4 out_color;
void main() {
    vec3 N = normalize(world_normal);
    vec3 L = normalize(vec3(0.4, 0.8, 0.6));
    vec3 V = normalize(eye_pos - world_pos);
    float diffuse = max(dot(N, L), 0.0);
    float fill = max(dot(N, normalize(vec3(-0.7, 0.2, -0.4))), 0.0);
    float spec = pow(max(dot(N, normalize(L + V)), 0.0), 32.0);
    vec3 lit = vcolor * (0.48 + 0.52 * diffuse + 0.16 * fill) + vec3(0.1 * spec);
    out_color = vec4(lit * uColor, 1.0);
}

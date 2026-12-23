#version 330 core
in vec2 v_uv;
uniform sampler2D texture0;
uniform vec4 tint;
out vec4 frag_color;

void main() {
    frag_color = texture(texture0, v_uv) * tint;
}

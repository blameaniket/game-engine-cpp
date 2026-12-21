#version 330 core

in vec2 v_uv;

uniform sampler2D u_texture;
uniform vec4 tint = vec4(1.0, 1.0, 1.0, 1.0);

out vec4 frag_color;

void main() {
    frag_color = texture(u_texture, v_uv) * tint;
}

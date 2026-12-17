#version 330 core

in vec2 v_uv;

uniform sampler2D u_glyph_atlas;
uniform vec4 text_color = vec4(1.0, 1.0, 1.0, 1.0);

out vec4 frag_color;

void main() {
    float alpha = texture(u_glyph_atlas, v_uv).r;
    frag_color = vec4(text_color.rgb, text_color.a * alpha);
}

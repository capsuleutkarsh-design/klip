// KLIP Video Editor effect shader (GPL-3.0). Shared preamble, keep in sync across KLIP effects
uniform sampler2D tex_in;
uniform vec2 resolution_in;
uniform float time_in;

in vec2 ove_texcoord;
out vec4 frag_color;

const float PI = 3.14159265359;

vec2 Px() { return 1.0 / max(resolution_in, vec2(1.0)); }
float Aspect() { return resolution_in.y > 0.0 ? resolution_in.x / resolution_in.y : 16.0 / 9.0; }
float Luma(vec3 c) { return dot(c, vec3(0.2126, 0.7152, 0.0722)); }
float Hash(vec2 p) { return fract(sin(dot(p, vec2(127.1, 311.7))) * 43758.5453); }

bool InFrame(vec2 uv) {
    return all(greaterThanEqual(uv, vec2(0.0))) && all(lessThanEqual(uv, vec2(1.0)));
}

// Mirrored repeat, for effects that sample beyond the frame
vec2 Mirror(vec2 uv) { return 1.0 - abs(1.0 - mod(uv, 2.0)); }

// Colors arrive premultiplied by alpha; grade on straight color, then premultiply again
vec3 Straight(vec4 c) { return c.a > 0.0 ? c.rgb / c.a : vec3(0.0); }

uniform sampler2D map_in;
uniform bool map_in_enabled;
uniform bool bottom_origin_in;

void main(void) {
    if (!map_in_enabled) {
        frag_color = texture(tex_in, ove_texcoord);
        return;
    }
    // Each map pixel stores the source position (red = x, green = y) to fetch from
    vec2 st = texture(map_in, ove_texcoord).rg;
    if (bottom_origin_in) st.y = 1.0 - st.y;   // Nuke convention; KLIP's y = 0 is the top
    frag_color = InFrame(st) ? texture(tex_in, st) : vec4(0.0);
}

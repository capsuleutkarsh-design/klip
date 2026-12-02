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

uniform float exposure_in;
uniform float contrast_in;
uniform float saturation_in;
uniform float temperature_in;
uniform float tint_in;
uniform float gamma_in;

void main(void) {
    vec4 src = texture(tex_in, ove_texcoord);
    vec3 c = Straight(src);

    c *= exp2(exposure_in);
    // Contrast in display (gamma 2.2) space around middle grey, like most editors' sliders;
    // in linear light it would blow out highlights
    vec3 d = pow(max(c, vec3(0.0)), vec3(1.0 / 2.2));
    d = (d - 0.46) * contrast_in + 0.46;
    c = pow(max(d, vec3(0.0)), vec3(2.2));
    // White balance: warm/cool and green/magenta
    c *= vec3(1.0 + 0.3 * temperature_in, 1.0 - 0.3 * tint_in, 1.0 - 0.3 * temperature_in);
    c = mix(vec3(Luma(c)), c, saturation_in);
    c = pow(max(c, vec3(0.0)), vec3(1.0 / max(gamma_in, 0.01)));

    frag_color = vec4(c * src.a, src.a);
}

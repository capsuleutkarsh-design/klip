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

uniform float threshold_in;
uniform float intensity_in;
uniform float radius_in;
uniform vec4 tint_in;

const int TAPS = 48;

void main(void) {
    vec4 src = texture(tex_in, ove_texcoord);
    vec2 px = radius_in * Px();
    vec3 sum = vec3(0.0);
    float weights = 0.0;
    for (int i = 0; i < TAPS; i++) {
        // Golden-angle spiral, weighted toward the center
        float r = (float(i) + 0.5) / float(TAPS);
        float t = float(i) * 2.39996323;
        vec3 c = texture(tex_in, ove_texcoord + vec2(cos(t), sin(t)) * r * px).rgb;
        // Only the light above the threshold blooms
        float l = Luma(c);
        float excess = max(l - threshold_in, 0.0) / max(l, 0.0001);
        float w = 1.0 - r;
        sum += c * excess * w;
        weights += w;
    }
    vec3 glow = sum / weights * tint_in.rgb * intensity_in;
    float glow_a = clamp(max(glow.r, max(glow.g, glow.b)), 0.0, 1.0);
    frag_color = vec4(src.rgb + glow, max(src.a, glow_a));
}

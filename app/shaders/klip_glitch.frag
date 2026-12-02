// KLIP Video Editor transition shader (GPL-3.0). Shared preamble, keep in sync across klip_*.frag
uniform sampler2D out_block_in;
uniform sampler2D in_block_in;
uniform bool out_block_in_enabled;
uniform bool in_block_in_enabled;
uniform int curve_in;
uniform float ove_tprog_all;
uniform vec2 resolution_in;

in vec2 ove_texcoord;
out vec4 frag_color;

const float PI = 3.14159265359;

float Curve(float x) {
    if (curve_in == 1) return x * x;
    if (curve_in == 2) return sqrt(x);
    return x;
}

bool InFrame(vec2 uv) {
    return all(greaterThanEqual(uv, vec2(0.0))) && all(lessThanEqual(uv, vec2(1.0)));
}

// Outgoing (A) and incoming (B) clips; transparent outside the frame or when a side is missing
vec4 SampleA(vec2 uv) { return (out_block_in_enabled && InFrame(uv)) ? texture(out_block_in, uv) : vec4(0.0); }
vec4 SampleB(vec2 uv) { return (in_block_in_enabled && InFrame(uv)) ? texture(in_block_in, uv) : vec4(0.0); }

// Mirrored repeat, for effects that sample beyond the frame (zoom, spin)
vec2 Mirror(vec2 uv) { return 1.0 - abs(1.0 - mod(uv, 2.0)); }

float Aspect() { return resolution_in.y > 0.0 ? resolution_in.x / resolution_in.y : 16.0 / 9.0; }

// Direction combo: Left, Right, Up, Down (y = 0 is the top of the frame)
vec2 DirectionVector(int d) {
    if (d == 1) return vec2(1.0, 0.0);
    if (d == 2) return vec2(0.0, -1.0);
    if (d == 3) return vec2(0.0, 1.0);
    return vec2(-1.0, 0.0);
}

float Hash(vec2 p) { return fract(sin(dot(p, vec2(127.1, 311.7))) * 43758.5453); }

uniform float intensity_in;

vec4 Split(bool b, vec2 uv, float split) {
    vec4 l = b ? SampleB(uv + vec2(split, 0.0)) : SampleA(uv + vec2(split, 0.0));
    vec4 m = b ? SampleB(uv) : SampleA(uv);
    vec4 r = b ? SampleB(uv - vec2(split, 0.0)) : SampleA(uv - vec2(split, 0.0));
    return vec4(l.r, m.g, r.b, m.a);
}

void main(void) {
    float p = Curve(ove_tprog_all);
    float amt = intensity_in * sin(PI * p);
    float step_t = floor(p * 24.0);          // glitch pattern changes ~24 times per transition
    vec2 uv = ove_texcoord;

    // Horizontal block shifts on random bands
    float band = floor(uv.y * 18.0);
    if (Hash(vec2(band, step_t)) < 0.35 * amt) {
        uv.x += (Hash(vec2(band, step_t + 7.0)) - 0.5) * 0.25 * amt;
    }
    uv.x = fract(uv.x);

    // Flicker between A and B, more B as the transition goes on
    bool use_b = Hash(vec2(step_t, 3.0)) < p;
    vec4 c = Split(use_b, uv, 0.02 * amt);

    // Faint scanlines while glitching
    c.rgb *= 1.0 - 0.15 * amt * step(0.5, fract(ove_texcoord.y * resolution_in.y * 0.5));
    frag_color = c;
}

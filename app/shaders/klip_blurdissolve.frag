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

uniform float amount_in;

const int TAPS = 32;

vec4 Blurred(bool b, float radius) {
    vec2 px = radius / max(resolution_in, vec2(1.0));
    vec4 sum = vec4(0.0);
    for (int i = 0; i < TAPS; i++) {
        // Golden-angle spiral covers the disc evenly
        float r = sqrt((float(i) + 0.5) / float(TAPS));
        float t = float(i) * 2.39996323;
        vec2 uv = clamp(ove_texcoord + vec2(cos(t), sin(t)) * r * px, 0.0, 1.0);
        sum += b ? SampleB(uv) : SampleA(uv);
    }
    return sum / float(TAPS);
}

void main(void) {
    float p = Curve(ove_tprog_all);
    float radius = amount_in * sin(PI * p);
    frag_color = mix(Blurred(false, radius), Blurred(true, radius), smoothstep(0.2, 0.8, p));
}

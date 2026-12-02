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

uniform int direction_in;
uniform int mode_in; // 0 Push, 1 Slide In, 2 Slide Out

void main(void) {
    float p = Curve(ove_tprog_all);
    vec2 dir = DirectionVector(direction_in);
    vec2 uv = ove_texcoord;

    if (mode_in == 1) {
        // B slides in over a still A
        vec2 b = uv - dir * (p - 1.0);
        frag_color = InFrame(b) ? SampleB(b) : SampleA(uv);
    } else if (mode_in == 2) {
        // A slides out, revealing a still B
        vec2 a = uv - dir * p;
        frag_color = InFrame(a) ? SampleA(a) : SampleB(uv);
    } else {
        // Push: both move together
        vec2 a = uv - dir * p;
        frag_color = InFrame(a) ? SampleA(a) : SampleB(uv - dir * (p - 1.0));
    }
}

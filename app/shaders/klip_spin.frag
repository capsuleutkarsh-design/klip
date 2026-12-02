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

uniform float turns_in;
uniform bool counterclockwise_in;

vec4 Spun(bool b, float angle, float zoom) {
    float asp = Aspect();
    vec2 q = (ove_texcoord - 0.5) * vec2(asp, 1.0);
    float c = cos(angle);
    float s = sin(angle);
    q = mat2(c, -s, s, c) * q / zoom;
    vec2 uv = Mirror(q / vec2(asp, 1.0) + 0.5);
    return b ? SampleB(uv) : SampleA(uv);
}

void main(void) {
    float t = Curve(ove_tprog_all);
    float e = t * t * (3.0 - 2.0 * t);
    float dir = counterclockwise_in ? -1.0 : 1.0;
    float total = dir * turns_in * 2.0 * PI;
    float zoom = 1.0 + 0.6 * sin(PI * t);    // zoom in mid-spin so corners stay filled
    vec4 a = Spun(false, total * e, zoom);
    vec4 b = Spun(true, total * (e - 1.0), zoom);
    frag_color = mix(a, b, smoothstep(0.4, 0.6, t));
}

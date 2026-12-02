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

uniform int mode_in; // 0 Zoom In, 1 Zoom Out
uniform float strength_in;

const int TAPS = 12;

vec4 Zoomed(bool b, float scale, float blur) {
    vec4 sum = vec4(0.0);
    for (int i = 0; i < TAPS; i++) {
        float k = scale * (1.0 + blur * (float(i) / float(TAPS - 1) - 0.5));
        vec2 uv = Mirror(0.5 + (ove_texcoord - 0.5) / k);
        sum += b ? SampleB(uv) : SampleA(uv);
    }
    return sum / float(TAPS);
}

void main(void) {
    float p = Curve(ove_tprog_all);
    float z = max(strength_in, 1.0);
    float speed = sin(PI * p);               // fastest in the middle
    float blur = 0.25 * speed * (z - 1.0) / z;
    float sa, sb;
    if (mode_in == 1) {
        sa = mix(1.0, 1.0 / z, p);           // A pulls away
        sb = mix(z, 1.0, p);                 // B settles from close
    } else {
        sa = mix(1.0, z, p);                 // A rushes toward camera
        sb = mix(1.0 / z, 1.0, p);           // B arrives from far
    }
    float m = smoothstep(0.35, 0.65, p);
    frag_color = mix(Zoomed(false, sa, blur), Zoomed(true, sb, blur), m);
}

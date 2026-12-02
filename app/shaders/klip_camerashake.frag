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

uniform float amplitude_in;
uniform float frequency_in;
uniform float rotation_in;
uniform float zoom_in;
uniform float seed_in;

// Smooth 1D noise in [-1, 1]
float Noise(float x, float s) {
    float i = floor(x);
    float f = fract(x);
    float u = f * f * (3.0 - 2.0 * f);
    return mix(Hash(vec2(i, s)), Hash(vec2(i + 1.0, s)), u) * 2.0 - 1.0;
}

// Two octaves so it doesn't feel mechanical
float Shake(float t, float s) { return Noise(t, s) * 0.7 + Noise(t * 2.3, s + 9.1) * 0.3; }

void main(void) {
    float t = time_in * frequency_in;
    vec2 offset = vec2(Shake(t, seed_in), Shake(t, seed_in + 17.0)) * amplitude_in * Px();
    float angle = radians(rotation_in) * Shake(t, seed_in + 41.0);

    vec2 a = vec2(Aspect(), 1.0);
    vec2 q = (ove_texcoord - 0.5) * a;
    float c = cos(angle);
    float s = sin(angle);
    q = mat2(c, -s, s, c) * q / max(zoom_in, 0.01);
    vec2 uv = q / a + 0.5 + offset;
    frag_color = texture(tex_in, Mirror(uv));
}

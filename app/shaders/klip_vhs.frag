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

uniform float amount_in;

void main(void) {
    vec2 uv = ove_texcoord;
    float t = time_in;

    // Line wobble, plus a tracking band rolling down the frame
    uv.x += sin(uv.y * 240.0 + t * 12.0) * 0.0012 * amount_in;
    float band = fract(t * 0.15);
    float in_band = smoothstep(0.03, 0.0, abs(uv.y - band));
    uv.x += in_band * (Hash(vec2(floor(uv.y * 200.0), floor(t * 30.0))) - 0.5) * 0.03 * amount_in;

    // Color bleed: red and blue drift sideways
    float s = 0.004 * amount_in;
    vec4 g = texture(tex_in, uv);
    vec3 c = vec3(texture(tex_in, uv + vec2(s, 0.0)).r, g.g, texture(tex_in, uv - vec2(s, 0.0)).b);

    // Slightly washed-out, warm tape color
    c = mix(c, vec3(Luma(c)), 0.25 * amount_in) * mix(vec3(1.0), vec3(1.05, 1.0, 0.92), amount_in);

    // Scanlines and noise
    c *= 1.0 - 0.18 * amount_in * step(0.5, fract(ove_texcoord.y * resolution_in.y * 0.5));
    c += (Hash(ove_texcoord * resolution_in + floor(t * 30.0)) - 0.5) * 0.08 * amount_in * g.a;
    frag_color = vec4(max(c, vec3(0.0)), g.a);
}

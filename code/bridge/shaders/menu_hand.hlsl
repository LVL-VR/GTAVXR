// The hand that touches the iFruit XR menu. Ray marched per eye, so it has real volume and parallax.
// Space: x along the pointing finger, y toward the thumb, z out of the back of the hand. The origin
// is the exact point used for contact.
cbuffer Hand : register(b0) {
    float4 eye;          // xyz eye, w hand opacity
    float4 center;       // xyz middle of the quad, w beam opacity
    float4 across;       // xyz half width
    float4 upward;       // xyz half height
    float4 plane;        // xyz panel normal toward the player, w distance of the panel from the origin
    float4 ring;         // xyz nearest point of the panel, w ring opacity
    float4 accent;       // rgb linear, w press 0..1
    float4 lamp;         // xyz light direction, w contrast 0..1
    float4 size;         // x ring radius, y beam length, z hover 0..1, w metres in one pixel
    float4 start;        // xyz origin of the beam, w 1 when the target stores display values
    float4 from[16];     // xyz + radius
    float4 to[16];
};
struct Vs { float4 p : SV_Position; float2 uv : TEXCOORD0; };
Vs VsHand(uint id : SV_VertexID) {
    Vs o; o.uv = float2((id << 1) & 2, id & 2);
    o.p = float4(o.uv * float2(2, -2) + float2(-1, 1), 0, 1);
    return o;
}
float join(float a, float b, float k) {
    float h = saturate(.5 + .5 * (b - a) / k);
    return lerp(b, a, h) - k * h * (1 - h);
}
float bone(float3 p, float4 a, float4 b) {
    float3 v = b.xyz - a.xyz, w = p - a.xyz;
    float t = saturate(dot(w, v) / max(dot(v, v), 1e-8));
    return length(w - v * t) - lerp(a.w, b.w, t);
}
float slab(float3 p, float3 c, float3 h, float r) {
    float3 q = abs(p - c) - h + r;
    return length(max(q, 0)) + min(max(q.x, max(q.y, q.z)), 0) - r;
}
float hand(float3 p) {
    // Fingers join inside themselves first; neighbours only blend a little, so they stay apart.
    float d = 1;
    [unroll] for (int f = 0; f < 5; ++f) {
        float g = bone(p, from[f * 3], to[f * 3]);
        g = join(g, bone(p, from[f * 3 + 1], to[f * 3 + 1]), .004);
        g = join(g, bone(p, from[f * 3 + 2], to[f * 3 + 2]), .004);
        d = join(d, g, .0035);
    }
    float palm = slab(p, float3(-.137, -.029, -.009), float3(.046, .037, .0145), .0135);
    palm = join(palm, bone(p, float4(-.170, .004, -.017, .0155), float4(-.120, -.004, -.014, .013)), .012);
    d = join(d, palm, .010);
    d = join(d, bone(p, float4(-.176, -.029, -.009, .0225), float4(-.268, -.029, -.009, .0245)), .018);
    return d;
}
float cuff(float3 p) {
    float2 q = float2(length((p.yz - float2(-.029, -.009)) * float2(.86, 1.06)) - .0275, abs(p.x + .203) - .0105);
    return length(max(q, 0)) + min(max(q.x, q.y), 0) - .0025;
}
float3 facing(float3 p) {
    const float2 e = float2(1, -1) * .0006;
    return normalize(e.xyy * hand(p + e.xyy) + e.yyx * hand(p + e.yyx) + e.yxy * hand(p + e.yxy) + e.xxx * hand(p + e.xxx));
}
float4 PsHand(Vs i) : SV_Target {
    float2 q = i.uv * 2 - 1;
    float3 target = center.xyz + across.xyz * q.x - upward.xyz * q.y;
    float3 ray = normalize(target - eye.xyz);
    float3 color = 0; float alpha = 0;          // premultiplied, front to back
    const float pixel = size.w;

    // Hand
    if (eye.w > .004) {
        float3 c = eye.xyz - float3(-.127, -.018, -.010);
        float b = dot(c, ray), g = dot(c, c) - .152 * .152, h = b * b - g;
        if (h > 0) {
            h = sqrt(h);
            float t = max(-b - h, 0), stop = -b + h, near = 1, best = t;
            float d = 1;
            [loop] for (int n = 0; n < 56; ++n) {
                float3 p = eye.xyz + ray * t;
                d = min(hand(p), cuff(p));
                if (d < near) { near = d; best = t; }
                if (d < .00025 || t > stop) break;
                t += d * .92;
            }
            float cover = saturate(1 - (near - .0003) / pixel);
            if (cover > 0) {
                float3 p = eye.xyz + ray * best;
                const float band = cuff(p) < hand(p) ? 1 : 0;
                float3 n = facing(p);
                if (band > 0) n = normalize(float3(clamp((p.x + .203) * 60, -.8, .8), normalize(p.yz - float2(-.029, -.009))));
                float light = saturate(dot(n, lamp.xyz)), fill = .5 + .5 * n.z;
                float rim = pow(saturate(1 + dot(n, ray)), 3.2);
                float gloss = pow(saturate(dot(reflect(ray, n), lamp.xyz)), 26);
                float near2 = saturate((hand(p + n * .009)) / .009);     // creases between fingers
                float3 glove = lerp(float3(.052, .064, .092), float3(.80, .84, .92), lamp.w);
                glove *= .92 + .08 * step(.5, frac((p.x + p.y) * 520)) * (1 - lamp.w);
                // Accent: knuckle line, cuff and the pad of the pointing finger
                float tip = saturate((p.x + .021) / .007) * step(-.013, p.y) * step(p.y, .013);
                float seam = exp(-pow((p.x + .099 + abs(p.y + .029) * .24) / .0021, 2)) * smoothstep(.001, .006, p.z) * step(p.y, .012);
                float3 lit = glove * (.20 + .95 * light + .34 * fill) * lerp(.45, 1, near2);
                lit += gloss * .16 + rim * lerp(accent.rgb * .62, accent.rgb, .5);
                lit = lerp(lit, accent.rgb * (.50 + .55 * light + .25 * fill + accent.w * .7), saturate(tip * (.72 + .28 * size.z) + seam * .8 + band * .9));
                float fade = smoothstep(-.268, -.217, p.x) * eye.w * cover;
                color = lit * fade; alpha = fade;
            }
        }
    }
    // Beam, additive over what lies behind it
    if (center.w > .004) {
        const float3 w = eye.xyz - start.xyz; float a = dot(ray, float3(1, 0, 0)), denom = max(1 - a * a, 1e-5);
        float s = clamp((dot(w, float3(1, 0, 0)) - a * dot(w, ray)) / denom, 0, size.y);
        float t = max(a * s - dot(w, ray), 0);
        float away = length(w + ray * t - float3(s, 0, 0));
        float width = lerp(.0016, .0007, s / size.y);
        float k = (saturate(1.3 - away / width) + .34 * exp(-away * away / (width * width * 7))) * center.w * pow(1 - s / size.y, 1.3) * smoothstep(0, .012, s);
        k = saturate(k) * (1 - alpha);
        color += lerp(accent.rgb, 1, .35 * saturate(1 - away / width)) * k; alpha += k;
    }
    // Contact: shadow and ring drawn on the glass itself
    if (ring.w > .004) {
        float down = dot(plane.xyz, ray);
        if (down < -.02) {
            float t = (plane.w - dot(plane.xyz, eye.xyz)) / down;
            float r = length(eye.xyz + ray * t - ring.xyz);
            float shade = .55 * exp(-r * r / (size.x * size.x * 1.7));
            float w2 = .0011 + accent.w * .0008;
            float edge = saturate(1.5 - abs(r - size.x) / w2);
            float dotted = saturate(1.5 - r / (.0016 + .0016 * accent.w)) * size.z;
            float wave = accent.w * saturate(1.5 - abs(r - size.x * (1.4 + accent.w)) / .0012) * .55;
            float k = max(max(edge, dotted), wave) * ring.w, s = shade * ring.w * (1 - k);
            float3 c = lerp(float3(.85, .90, 1), accent.rgb, size.z) * k;
            color += c * (1 - alpha); alpha += (k + s) * (1 - alpha);
        }
    }
    if (alpha < .002) return 0;
    color /= alpha;
    if (start.w > .5) color = pow(saturate(color), 1 / 2.2);
    return float4(color, saturate(alpha));
}
